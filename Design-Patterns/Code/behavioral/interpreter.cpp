#include "demo_utils.h"
#include <iostream>
#include <memory>
#include <string>

namespace behavioral::interpreter {

struct Context {
    std::string text;
    bool result = false;
};

class Expression {
public:
    virtual ~Expression() = default;
    virtual void interpret(Context& ctx) = 0;
};

class ContainsExpression : public Expression {
public:
    explicit ContainsExpression(std::string keyword) : keyword_(std::move(keyword)) {}

    void interpret(Context& ctx) override {
        ctx.result = ctx.text.find(keyword_) != std::string::npos;
    }

private:
    std::string keyword_;
};

class AndExpression : public Expression {
public:
    AndExpression(std::unique_ptr<Expression> left, std::unique_ptr<Expression> right)
        : left_(std::move(left)), right_(std::move(right)) {}

    void interpret(Context& ctx) override {
        left_->interpret(ctx);
        if (!ctx.result) return;
        right_->interpret(ctx);
    }

private:
    std::unique_ptr<Expression> left_, right_;
};

void run() {
    demo::section("Interpreter");
    auto expr = std::make_unique<AndExpression>(
        std::make_unique<ContainsExpression>("design"),
        std::make_unique<ContainsExpression>("pattern"));
    Context ctx{"learning design pattern in cpp"};
    expr->interpret(ctx);
    std::cout << "Match: " << (ctx.result ? "yes" : "no") << '\n';
}

}  // namespace behavioral::interpreter
