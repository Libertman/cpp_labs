#include <iostream>
#include <string>
#include <filesystem>
#include <iomanip>
#include "Calculator.h"

namespace {

std::filesystem::path getExecutableDir(const char* argv0) {
    std::error_code ec;
    auto p = std::filesystem::absolute(argv0, ec);
    if (!ec && p.has_parent_path()) {
        return p.parent_path();
    }
    return std::filesystem::current_path();
}

void printBanner(const calc::Calculator& calculator) {
    std::cout << "========================================" << std::endl;
    std::cout << "       Dynamic Plugin Calculator        " << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "Standard operations: + - * / ( )" << std::endl;

    const auto& plugins = calculator.getPluginManager().getPlugins();
    if (plugins.empty()) {
        std::cout << "Loaded plugins: none (directory ./plugins is empty or missing)" << std::endl;
    } else {
        std::cout << "Loaded dynamic plugins (" << plugins.size() << "):" << std::endl;
        for (const auto& [name, plugin] : plugins) {
            std::cout << "  - " << name;
            if (plugin->getType() == PLUGIN_TYPE_BINARY_OP) {
                std::cout << " (binary operator, precedence: " << plugin->getPrecedence() << ")";
            } else {
                std::cout << " (function, arity: " << plugin->getArity() << ")";
            }
            if (!plugin->getDescription().empty()) {
                std::cout << " : " << plugin->getDescription();
            }
            std::cout << std::endl;
        }
    }
    std::cout << "----------------------------------------" << std::endl;
    std::cout << "Type an expression to calculate (e.g. 16 + 4 * (3 - 1) or 2^4 + sin(90))." << std::endl;
    std::cout << "Type 'exit' or 'quit' to quit." << std::endl;
    std::cout << "========================================" << std::endl;
}

struct CommandLineOptions {
    std::filesystem::path pluginsDir{"./plugins"};
    std::string expr;
};

CommandLineOptions parseCommandLine(int argc, char* argv[]) {
    CommandLineOptions options;
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if ((arg == "--plugins" || arg == "-p") && i + 1 < argc) {
            options.pluginsDir = argv[++i];
        } else {
            if (!options.expr.empty()) {
                options.expr += ' ';
            }
            options.expr += arg;
        }
    }

    if (!std::filesystem::exists(options.pluginsDir) && options.pluginsDir == "./plugins") {
        auto exeDir = getExecutableDir(argv[0]);
        if (std::filesystem::exists(exeDir / "plugins")) {
            options.pluginsDir = exeDir / "plugins";
        }
    }

    return options;
}

int evaluateBatchExpression(calc::Calculator& calculator, const std::string& expr) {
    try {
        double result = calculator.evaluate(expr);
        std::cout << result << std::endl;
        return 0;
    } catch (const calc::CalculatorException& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "Unexpected error: " << e.what() << std::endl;
        return 1;
    }
}

void processInteractiveLine(calc::Calculator& calculator, const std::string& line) {
    try {
        double result = calculator.evaluate(line);
        std::cout << "Вывод: " << result << std::endl;
    } catch (const calc::CalculatorException& e) {
        std::cerr << "Ошибка: " << e.what() << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Непредвиденная ошибка: " << e.what() << std::endl;
    }
}

void runInteractiveRepl(calc::Calculator& calculator) {
    printBanner(calculator);

    std::string line;
    while (true) {
        std::cout << "\nВвод: ";
        if (!std::getline(std::cin, line)) {
            break;
        }

        if (line.empty()) {
            continue;
        }
        if (line == "exit" || line == "quit" || line == "q") {
            std::cout << "Exiting calculator. Goodbye!" << std::endl;
            break;
        }

        processInteractiveLine(calculator, line);
    }
}

int runCalculator(int argc, char* argv[]) {
    CommandLineOptions options = parseCommandLine(argc, argv);

    calc::Calculator calculator;
    calculator.loadPlugins(options.pluginsDir);

    if (!options.expr.empty()) {
        return evaluateBatchExpression(calculator, options.expr);
    }

    runInteractiveRepl(calculator);
    return 0;
}

} // namespace

int main(int argc, char* argv[]) noexcept {
    try {
        return runCalculator(argc, argv);
    } catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << std::endl;
        return 1;
    } catch (...) {
        std::cerr << "Unknown fatal error occurred." << std::endl;
        return 1;
    }
}
