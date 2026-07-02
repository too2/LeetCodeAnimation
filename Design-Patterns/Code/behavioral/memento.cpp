#include "demo_utils.h"
#include <iostream>
#include <stack>
#include <string>

namespace behavioral::memento {

class EditorMemento {
public:
    explicit EditorMemento(std::string content) : content_(std::move(content)) {}
    const std::string& content() const { return content_; }

private:
    std::string content_;
};

class TextEditor {
public:
    void write(const std::string& text) { content_ += text; }

    EditorMemento save() const { return EditorMemento(content_); }

    void restore(const EditorMemento& m) {
        content_ = m.content();
    }

    const std::string& content() const { return content_; }

private:
    std::string content_;
};

class History {
public:
    void push(const EditorMemento& m) { stack_.push(m); }

    EditorMemento pop() {
        auto m = stack_.top();
        stack_.pop();
        return m;
    }

    bool empty() const { return stack_.empty(); }

private:
    std::stack<EditorMemento> stack_;
};

void run() {
    demo::section("Memento");
    TextEditor editor;
    History history;
    editor.write("Hello");
    history.push(editor.save());
    editor.write(" World");
    std::cout << "Before undo: " << editor.content() << '\n';
    editor.restore(history.pop());
    std::cout << "After undo: " << editor.content() << '\n';
}

}  // namespace behavioral::memento
