// Read-only Clang inventory. A parse error invalidates the entire unit.
#include <clang/ASTMatchers/ASTMatchFinder.h>
#include <clang/Tooling/Tooling.h>
#include <fstream>
#include <iostream>
using namespace clang;
using namespace clang::ast_matchers;
static void inspect(const std::string &path, bool deck) {
  std::ifstream input(path);
  std::string text((std::istreambuf_iterator<char>(input)), {});
  std::vector<std::string> flags{"-xc", "-std=c11", "-I../include",
                                  "-I../libs/nitro/include"};
  if (deck)
    flags.insert(flags.end(), {"-DGX_DIRECT", "-iquote", "pc/deck", "-I.", "-Ipc",
                               "-include", "pc/deck/game/ov006_core.h",
                               "-include", "pc/display_regs.h"});
  else
    flags.insert(flags.end() - 1, "-I../libs/runtime/include");
  auto ast = tooling::buildASTFromCodeWithArgs(text, flags, path);
  if (!ast || ast->getDiagnostics().hasErrorOccurred()) {
    std::cout << path << "\terror\n";
    return;
  }
  auto &ctx = ast->getASTContext();
  std::cout << path << "\tok\n";
  for (auto &m : match(functionDecl(isExpansionInMainFile()).bind("fn"), ctx)) {
    auto f = m.getNodeAs<FunctionDecl>("fn");
    if (f->getStorageClass() == SC_Static)
      continue;
    std::cout << path
              << (f->isThisDeclarationADefinition() ? "\tdef\t" : "\tdecl\t")
              << f->getNameAsString() << "\t"
              << f->getType().getCanonicalType().getAsString() << "\n";
  }
  for (auto &m : match(castExpr(isExpansionInMainFile()).bind("cast"), ctx)) {
    auto c = m.getNodeAs<CastExpr>("cast");
    auto src = c->getSubExpr()->getType(), dst = c->getType();
    auto k = c->getCastKind();
    if (k != CK_PointerToIntegral && k != CK_IntegralToPointer &&
        !(k == CK_BitCast &&
          (src->isFunctionPointerType() || dst->isFunctionPointerType())))
      continue;
    auto loc = ctx.getSourceManager().getPresumedLoc(c->getBeginLoc());
    std::cout << path << "\t" << c->getCastKindName() << "\t" << loc.getLine()
              << "\t" << src.getCanonicalType().getAsString() << "\t"
              << dst.getCanonicalType().getAsString() << "\n";
  }
  for (auto &m :
       match(fieldDecl(isExpansionInMainFile(), hasType(pointerType()))
                 .bind("field"),
             ctx)) {
    auto f = m.getNodeAs<FieldDecl>("field");
    std::cout << path
              << (f->getType()->isFunctionPointerType() ? "\tcallback\t"
                                                        : "\tpointer\t")
              << f->getParent()->getNameAsString() << "."
              << f->getNameAsString() << "\t"
              << f->getType().getCanonicalType().getAsString() << "\n";
  }
  for (auto &m : match(callExpr(isExpansionInMainFile()).bind("call"), ctx)) {
    auto c = m.getNodeAs<CallExpr>("call");
    auto f = c->getDirectCallee();
    std::cout << path << "\tcall\t" << (f ? f->getNameAsString() : "*") << "\t"
              << c->getNumArgs();
    if (deck && f)
      std::cout << "\t" << f->getType().getCanonicalType().getAsString();
    std::cout << "\n";
  }
}
int main(int argc, char **argv) {
  bool deck = argc == 2 && std::string(argv[1]) == "--deck";
  if (argc != 1 && !deck) return 2;
  std::string p;
  while (std::getline(std::cin, p))
    inspect(p, deck);
}
