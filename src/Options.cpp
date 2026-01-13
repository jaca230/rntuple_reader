#include "rntuple_reader/Options.h"

#include <cstdlib>
#include <iostream>
#include <string>

namespace rntuple_reader {

namespace {
void ShowHelp(const std::string& exe) {
    std::cout << "Usage: " << exe
              << " [--input <file.root>] [--ntuple <name>] [--entry <index>] "
                 "[--max-values <n>]\n";
}
}  // namespace

Options OptionParser::FromArgs(int argc, char** argv) {
    Options opts;
    for (int i = 1; i < argc; ++i) {
        std::string arg(argv[i]);
        auto consume_value = [&](std::string& target) {
            if (arg.find('=') != std::string::npos) {
                target = arg.substr(arg.find('=') + 1);
            } else if (i + 1 < argc) {
                target = argv[++i];
            } else {
                std::cerr << "Missing value after " << arg << "\n";
                std::exit(EXIT_FAILURE);
            }
        };
        if (arg == "--input" || arg.rfind("--input=", 0) == 0) {
            consume_value(opts.input_path);
        } else if (arg == "--ntuple" || arg.rfind("--ntuple=", 0) == 0) {
            consume_value(opts.ntuple_name);
        } else if (arg == "--entry" || arg.rfind("--entry=", 0) == 0) {
            std::string value;
            consume_value(value);
            opts.entry_index = static_cast<std::size_t>(std::stoull(value));
        } else if (arg == "--max-values" || arg.rfind("--max-values=", 0) == 0) {
            std::string value;
            consume_value(value);
            opts.max_values = static_cast<std::size_t>(std::stoull(value));
        } else if (arg == "--help" || arg == "-h") {
            ShowHelp(argv[0]);
            std::exit(EXIT_SUCCESS);
        } else {
            std::cerr << "Unknown argument: " << arg << "\n";
            ShowHelp(argv[0]);
            std::exit(EXIT_FAILURE);
        }
    }
    return opts;
}

}  // namespace rntuple_reader
