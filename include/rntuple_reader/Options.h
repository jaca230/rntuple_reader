#pragma once

#include <cstddef>
#include <string>

namespace rntuple_reader {

struct Options {
    std::string input_path{"../../../data/ml_output.root"};
    std::string ntuple_name{"ml"};
    std::size_t entry_index{0};
    std::size_t max_values{8};
};

class OptionParser {
public:
    static Options FromArgs(int argc, char** argv);
};

}  // namespace rntuple_reader
