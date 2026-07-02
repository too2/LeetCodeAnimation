#include "demo_utils.h"
#include <functional>
#include <iostream>
#include <stack>
#include <string>

namespace behavioral::command {

class Editor {
public:
    void write(const std::string& text) {
        content_ += text;
        std::cout << "Content: " << content_ << '\n';
    }

    void deleteLast(size_t n) {
        if (n >= content_.size()) content_.clear();
        else content_.erase(content_.size() - n);
        std::cout << "Content: " << content_ << '\n';
    }

    const std::string& content() const { return content_; }

private:
    std::string content_;
};

class Command {
public:
    virtual ~Command() = default;
    virtual void execute() = 0;
    virtual void undo() = 0;
};

class WriteCommand : public Command {
public:
    WriteCommand(Editor& editor, std::string text) : editor_(editor), text_(std::move(text)) {}

    void execute() override { editor_.write(text_); }
    void undo() override { editor_.deleteLast(text_.size()); }

private:
    Editor& editor_;
    std::string text_;
};

class CommandHistory {
public:
    void execute(Command& cmd) {
        cmd.execute();
        undoStack_.push(&cmd);
    }

    void undo() {
        if (undoStack_.empty()) return;
        undoStack_.top()->undo();
        undoStack_.pop();
    }

private:
    std::stack<Command*> undoStack_;
};

void run() {
    demo::section("Command");
    Editor editor;
    CommandHistory history;
    WriteCommand cmd1(editor, "Hello");
    WriteCommand cmd2(editor, " World");
    history.execute(cmd1);
    history.execute(cmd2);
    history.undo();
}

}  // namespace behavioral::command
