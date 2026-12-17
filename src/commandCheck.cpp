#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include "Command.h"

class DemoCommand : public Command {
public:
    std::string name() const override { return "demo"; }

    void execute(const std::vector<std::string>& args, Context& ctx) override {
        std::string options;
        std::vector<std::string> paths;
        parseArgs(args, "la", options, paths);

        ctx.out() << "options=" << options << " paths=" << paths.size() << "\n";

        if (paths.size() > 1) {
            throw ShellError(name(), "too many arguments");
        }
    }
};

void run(Command& cmd, Context& ctx, std::ostringstream& out,
         const std::vector<std::string>& args) {
    out.str("");
    try {
        cmd.execute(args, ctx);
        std::cout << out.str();
    } catch (const ShellError& e) {
        std::cout << e.getCommand() << ": " << e.what() << "\n";
    }
}

int main() {
    FileSystem fs;
    std::istringstream in("");
    std::ostringstream out;
    Context ctx(fs, in, out);
    DemoCommand cmd;

    std::vector<std::string> a1;
    a1.push_back("-la");
    a1.push_back("Documents");
    run(cmd, ctx, out, a1);

    std::vector<std::string> a2;
    a2.push_back("-x");
    run(cmd, ctx, out, a2);

    std::vector<std::string> a3;
    a3.push_back("a");
    a3.push_back("b");
    run(cmd, ctx, out, a3);
}