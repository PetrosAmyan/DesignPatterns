
#include <iostream>
#include <memory>
#include <stack>
#include <string>

// The thing that actually does the work. It knows nothing about commands.
class TextEditor {
		public:
    void append(const std::string& s) { text_ += s; }

    void removeLast(std::size_t n) { text_.erase(text_.size() - n); }

    const std::string& text() const { return text_; }

		private:
    std::string text_;

};

class Command {
		public:
    virtual ~Command() = default;

    virtual void execute() = 0;

    virtual void undo() = 0;

};

// Remembers what it added so it knows exactly how much to remove on undo.
class AppendCommand : public Command {
		public:
    AppendCommand(TextEditor& editor, std::string text)
        : editor_(editor), text_(std::move(text)) {}

    void execute() override { editor_.append(text_); }

    void undo() override { editor_.removeLast(text_.size()); }

		private:
    TextEditor& editor_;
    std::string text_;

};

// Runs commands and keeps the history.
class CommandManager {
		public:
    void run(std::unique_ptr<Command> cmd) {
        cmd->execute();
        history_.push(std::move(cmd));
    }

    void undo() {
        if (history_.empty()) {
            return;  // nothing to undo
        }
        history_.top()->undo();

        history_.pop();
    }

		private:
    std::stack<std::unique_ptr<Command>> history_;
};

int main() {

    TextEditor editor;

    CommandManager manager;

    manager.run(std::make_unique<AppendCommand>(editor, "Hello"));

    manager.run(std::make_unique<AppendCommand>(editor, ", World"));

    std::cout << editor.text() << '\n';  // Hello, World

    manager.undo();  // takes back the last append

    std::cout << editor.text() << '\n';  // Hello

}