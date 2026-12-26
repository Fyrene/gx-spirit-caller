// Offline review only. Mark intentional chapter-delay fallthroughs.
// Read a single C unit from stdin. Never open the source tree for writing.
#include <clang/ASTMatchers/ASTMatchFinder.h>
#include <clang/Tooling/Tooling.h>
#include <iostream>
#include <set>
using namespace clang;
using namespace clang::ast_matchers;

static const VarDecl *delay(const Expr *expr) {
    auto deref = dyn_cast<UnaryOperator>(expr->IgnoreParenImpCasts());
    if (!deref || deref->getOpcode() != UO_Deref || deref->getType()->getAs<BuiltinType>() == nullptr ||
        !deref->getType()->isSpecificBuiltinType(BuiltinType::Int))
        return nullptr;
    auto cast = dyn_cast<CStyleCastExpr>(deref->getSubExpr()->IgnoreParens());
    if (!cast) return nullptr;
    auto add = dyn_cast<BinaryOperator>(cast->getSubExpr()->IgnoreParenImpCasts());
    if (!add || add->getOpcode() != BO_Add) return nullptr;
    auto offset = dyn_cast<IntegerLiteral>(add->getRHS()->IgnoreParenImpCasts());
    auto ref = dyn_cast<DeclRefExpr>(add->getLHS()->IgnoreParenImpCasts());
    if (!ref || !offset || offset->getValue() != 0x924) return nullptr;
    auto var = dyn_cast<VarDecl>(ref->getDecl());
    if (!var || !var->hasInit() || var->getType().getAsString() != "char *") return nullptr;
    auto init = dyn_cast<CallExpr>(var->getInit()->IgnoreParenImpCasts());
    if (!init || init->getNumArgs() || !init->getDirectCallee() ||
        init->getDirectCallee()->getName() != "GetSystemWork")
        return nullptr;
    return var;
}

int main(int argc, char **argv) {
    if (argc != 2) return 2;
    std::string text((std::istreambuf_iterator<char>(std::cin)), {});
    auto ast = tooling::buildASTFromCodeWithArgs(text, {"-xc", "-std=c11"}, "chapter.c");
    if (!ast || ast->getDiagnostics().hasErrorOccurred()) return 3;
    auto &context = ast->getASTContext();
    auto &sm = context.getSourceManager();
    std::set<unsigned, std::greater<unsigned>> positions;
    for (auto &m : match(switchStmt().bind("sw"), context)) {
        auto sw = m.getNodeAs<SwitchStmt>("sw");
        auto field = delay(sw->getCond());
        auto block = dyn_cast<CompoundStmt>(sw->getBody());
        if (!field || !block) continue;
        for (auto it = block->body_begin(); it != block->body_end(); ++it) {
            auto a = dyn_cast<CaseStmt>(*it);
            if (!a || it + 1 == block->body_end()) continue;
            auto b = dyn_cast<CaseStmt>(*(it + 1));
            auto assign = dyn_cast<BinaryOperator>(a->getSubStmt());
            if (!b || !assign || assign->getOpcode() != BO_Assign || delay(assign->getLHS()) != field)
                continue;
            auto from = dyn_cast<IntegerLiteral>(a->getLHS()->IgnoreParenImpCasts());
            auto to = dyn_cast<IntegerLiteral>(b->getLHS()->IgnoreParenImpCasts());
            auto value = dyn_cast<IntegerLiteral>(assign->getRHS()->IgnoreParenImpCasts());
            if (!from || !to || !value || from->getValue() != 1 || to->getValue() != value->getValue()
                || value->getValue().getLimitedValue() < 3 || value->getValue().getLimitedValue() > 6)
                continue;
            if (!b->getBeginLoc().isFileID() || !assign->getEndLoc().isFileID()) return 4;
            auto pos = sm.getFileOffset(b->getBeginLoc());
            auto end = sm.getFileOffset(assign->getEndLoc());
            if (text.find_first_not_of(" \t\r\n", end + 2) != pos || text.at(end + 1) != ';')
                return 5;
            positions.insert(end + 2);
        }
    }
    if (positions.empty() || std::to_string(positions.size()) != argv[1]) return 6;
    for (unsigned pos : positions) text.insert(pos, " /* fallthrough */");
    std::cout << text;
}
