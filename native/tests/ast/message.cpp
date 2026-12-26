// Offline migration aid. Only the five reviewed integer-only state
// machines may be proposed. No edits to inputs or normal build targets.
#include <clang/ASTMatchers/ASTMatchFinder.h>
#include <clang/Tooling/Tooling.h>
#include <clang/Rewrite/Core/Rewriter.h>
#include <fstream>
#include <iostream>
#include <map>
using namespace clang;
using namespace clang::ast_matchers;
static const std::map<std::string, unsigned> handlers = {
    {"1fc", 16}, {"428", 18}, {"5a4", 21}, {"804", 15}, {"940", 10}};
static const std::map<unsigned, std::string> fields = {
    {0xc48, "enabled"}, {0xc54, "mode"},     {0xc58, "value"}, {0xc60, "step"},
    {0xc64, "timer"},   {0xcc8, "cooldown"}, {0xcdc, "pulse"}, {0xce0, "pulseTarget"}};
static bool candidate(const std::string &code, const std::string &name, unsigned expected,
                      std::string &out) {
    auto ast = tooling::buildASTFromCodeWithArgs(code, {"-xc", "-std=c11"}, "review.c");
    if (!ast || ast->getDiagnostics().hasErrorOccurred())
        return false;
    auto &ctx = ast->getASTContext();
    auto defs = match(functionDecl(hasName(name), isDefinition()).bind("f"), ctx);
    if (defs.size() != 1)
        return false;
    auto *f = defs.front().getNodeAs<FunctionDecl>("f");
    if (f->isVariadic() || f->getNumParams() != 1 || f->getStorageClass() == SC_Static ||
        !ctx.hasSameType(f->getReturnType(), ctx.IntTy))
        return false;
    auto *self = f->getParamDecl(0);
    if (self->getName() != "self" || !ctx.hasSameType(self->getType(), ctx.getPointerType(ctx.CharTy)))
        return false;
    auto base = declRefExpr(to(parmVarDecl(equalsNode(self))));
    auto refs = match(findAll(base.bind("ref")), *f->getBody(), ctx);
    auto add = binaryOperator(hasOperatorName("+"), hasLHS(ignoringParenImpCasts(base)),
                              hasRHS(integerLiteral().bind("offset")));
    auto access =
        unaryOperator(hasOperatorName("*"),
                      hasUnaryOperand(cStyleCastExpr(hasSourceExpression(ignoringParenImpCasts(add)))))
            .bind("cell");
    auto hits = match(findAll(access), *f->getBody(), ctx);
    if (refs.size() != expected || hits.size() != expected)
        return false;
    Rewriter edit(ctx.getSourceManager(), ctx.getLangOpts());
    if (edit.ReplaceText(self->getSourceRange(), "BoardMessage *self"))
        return false;
    for (auto &h : hits) {
        auto *cell = h.getNodeAs<UnaryOperator>("cell");
        auto *offset = h.getNodeAs<IntegerLiteral>("offset");
        if (cell->getBeginLoc().isMacroID() || cell->getEndLoc().isMacroID() ||
            offset->getBeginLoc().isMacroID() || offset->getValue().getActiveBits() > 16)
            return false;
        unsigned n = offset->getValue().getZExtValue();
        auto it = fields.find(n);
        if (it == fields.end())
            return false;
        std::string replacement = "self->" + it->second;
        if (n == 0xc58 && ctx.hasSameType(cell->getType(), ctx.UnsignedIntTy))
            replacement = "(unsigned)" + replacement;
        else if (!ctx.hasSameType(cell->getType(), ctx.IntTy))
            return false;
        if (edit.ReplaceText(cell->getSourceRange(), replacement))
            return false;
    }
    out = edit.getRewrittenText(f->getSourceRange());
    return !out.empty();
}
int main(int argc, char **argv) {
    std::string result;
    if (argc == 1) {
        std::string prefix = "int probe(char *self){return ", suffix = ";}";
        for (auto bad : {"*(short *)(self+0xc60)", "*(int *)(self+0xc61)", "*(int *)(self+0xd50)",
                         "*(int *)(self+0xc60)+self[0]", "*(int *)(self+0xc60+4)"})
            if (candidate(prefix + bad + suffix, "probe", 1, result))
                return 2;
        return !candidate(prefix + "*(int *)(self+0xc60)" + suffix, "probe", 1, result);
    }
    if (argc != 2 || !handlers.count(argv[1]))
        return 3;
    std::string name = "func_ov002_022bd" + std::string(argv[1]);
    std::ifstream file("../src/overlay002/" + name + ".c");
    std::string text((std::istreambuf_iterator<char>(file)), {});
    if (!candidate(text, name, handlers.at(argv[1]), result))
        return 4;
    std::cout << result << "\n";
}
