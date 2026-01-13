#pragma once

#include "rntuple_reader/FieldBinding.h"
#include "rntuple_reader/Options.h"

#include <ROOT/RNTupleReader.hxx>

#include <memory>
#include <vector>

namespace rntuple_reader {

class RowPrinter {
public:
    RowPrinter(std::shared_ptr<ROOT::RNTupleReader> reader, std::unique_ptr<ROOT::REntry> entry,
               Options opts, std::vector<FieldBinding> bindings);

    bool PrintEntry(std::size_t entry_index) const;
    std::size_t EntryCount() const;

private:
    template <typename T>
    void PrintVectorSample(const std::string& name, const std::vector<T>& values) const {
        std::cout << name << " (size=" << values.size() << "): [";
        for (std::size_t i = 0; i < values.size() && i < opts_.max_values; ++i) {
            std::cout << values[i] << (i + 1 < values.size() && i + 1 < opts_.max_values ? ", " : "");
        }
        if (values.size() > opts_.max_values) std::cout << ", ...";
        std::cout << "]\n";
    }

    std::shared_ptr<ROOT::RNTupleReader> reader_;
    std::unique_ptr<ROOT::REntry> entry_;
    Options opts_;
    std::vector<FieldBinding> bindings_;
};

}  // namespace rntuple_reader
