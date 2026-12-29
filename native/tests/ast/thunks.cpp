// Offline review only. Validate one direct return under the verified
// one-player table contract. Never emit replacement text for a partial match.
#include <clang/ASTMatchers/ASTMatchFinder.h>
#include <clang/Tooling/Tooling.h>
#include <fstream>
#include <iostream>
#include <map>
using namespace clang;
using namespace clang::ast_matchers;

static const std::map<std::string, unsigned> arity = {
    {"Ov002_ScanBothMonsterEffects", 2}, {"Ov002_ScanPlayerMonsterEffects", 2},
    {"Ov002_ScanBothBackRowEffects", 1}, {"Ov002_DestroyEndPhaseMonsters", 2},
    {"Ov002_TriggerEndPhaseGraveEffect", 2},          {"Ov002_UpdateEndPhaseTurnCounter", 3},
    {"Ov002_TriggerEndPhaseNeosFusions", 2},          {"Ov002_ReturnEndPhaseMonsters", 2}};

static int convert(const std::string &name) {
  std::string path = "../src/overlay002/" + name + ".c";
  std::ifstream input(path);
  std::string text((std::istreambuf_iterator<char>(input)), {});
  auto ast = tooling::buildASTFromCodeWithArgs(
      text, {"-xc", "-std=c11", "-I../include", "-I../libs/nitro/include"},
      path);
  if (!ast || ast->getDiagnostics().hasErrorOccurred())
    return 1;
  auto &ctx = ast->getASTContext();
  auto functions = match(
      functionDecl(isExpansionInMainFile(), isDefinition()).bind("f"), ctx);
  if (functions.size() != 1)
    return 2;
  auto f = functions[0].getNodeAs<FunctionDecl>("f");
  if (f->getNameAsString() != name || f->getNumParams() != 4 ||
      f->isVariadic() || f->getStorageClass() == SC_Static ||
      !ctx.hasSameType(f->getReturnType(), ctx.IntTy))
    return 3;
  for (auto p : f->parameters())
    if (!ctx.hasSameType(p->getType(), ctx.IntTy))
      return 4;
  auto body = dyn_cast<CompoundStmt>(f->getBody());
  if (!body || body->size() != 1)
    return 5;
  auto ret = dyn_cast<ReturnStmt>(*body->body_begin());
  if (!ret || !ret->getRetValue())
    return 6;
  auto call = dyn_cast<CallExpr>(ret->getRetValue());
  if (!call || !call->getDirectCallee() || !call->getBeginLoc().isFileID())
    return 7;
  auto callee = call->getDirectCallee();
  auto dest = callee->getNameAsString();
  auto it = arity.find(dest);
  if (it == arity.end() || it->second != call->getNumArgs() ||
      it->second != callee->getNumParams() || callee->isVariadic() ||
      !ctx.hasSameType(callee->getReturnType(), ctx.IntTy))
    return 8;
  for (auto p : callee->parameters())
    if (!ctx.hasSameType(p->getType(), ctx.IntTy))
      return 9;
  bool usesPlayer = it->second != 1;
  std::string args = usesPlayer ? "player" : "";
  for (unsigned i = 0; i < call->getNumArgs(); ++i) {
    auto arg = call->getArg(i)->IgnoreParenImpCasts();
    if (!arg->getBeginLoc().isFileID())
      return 10;
    if (!i && usesPlayer) {
      auto ref = dyn_cast<DeclRefExpr>(arg);
      if (!ref || ref->getDecl() != f->getParamDecl(0))
        return 11;
    } else {
      auto num = dyn_cast<IntegerLiteral>(arg);
      if (!num || num->getValue().getActiveBits() > 16)
        return 12;
      auto n = num->getValue().getZExtValue();
      if (!args.empty())
        args += ", ";
      args += n < 10 ? std::to_string(n) : "0x" + llvm::utohexstr(n, true);
    }
  }
  std::cout << "int " << name << "(int player) { "
            << (usesPlayer ? "" : "(void)player; ") << "return " << dest << "("
            << args << "); }\n";
  return 0;
}
int main() {
  std::string name;
  int failures = 0;
  while (std::getline(std::cin, name)) {
    if (name.size() != 19 || name.substr(0, 11) != "func_ov002_" ||
        name.find_first_not_of("0123456789abcdef", 11) != std::string::npos)
      return 99;
    int code = convert(name);
    if (code) {
      std::cerr << name << " refused " << code << "\n";
      ++failures;
    }
  }
  return failures ? 1 : 0;
}
