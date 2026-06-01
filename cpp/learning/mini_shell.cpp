#include <iostream>
#include <sstream>
#include <string>
#include <sys/wait.h>
#include <unistd.h>
#include <vector>

static std::vector<std::string> Split(const std::string &line) {
    std::vector<std::string> args;
    std::stringstream ss(line);
    std::string word;
    while (ss >> word) {
        args.push_back(word);
    }
    return args;
}

static void RunCommand(const std::vector<std::string> &args) {
    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        return;
    }

    if (pid == 0) {
        std::vector<char *> argv;
        for (const std::string &arg : args) {
            argv.push_back(const_cast<char *>(arg.c_str()));
        }
        argv.push_back(nullptr);

        execvp(argv[0], argv.data());
        perror("execvp");
        _exit(1);
    }

    waitpid(pid, nullptr, 0);
}

int main() {
    std::string line;

    while (true) {
        std::cout << "mini-shell$ ";
        std::cout.flush();

        if (!std::getline(std::cin, line)) {
            std::cout << "\n";
            break;
        }

        std::vector<std::string> args = Split(line);
        if (args.empty()) {
            continue;
        }

        if (args[0] == "exit") {
            break;
        }

        if (args[0] == "cd") {
            const char *path = args.size() > 1 ? args[1].c_str() : ".";
            if (chdir(path) != 0) {
                perror("cd");
            }
            continue;
        }

        RunCommand(args);
    }

    return 0;
}
