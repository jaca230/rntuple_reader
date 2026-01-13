#include "rntuple_reader/RowPrinter.h"

#include "rntuple_reader/FieldBinder.h"

#include <iostream>

namespace rntuple_reader {

RowPrinter::RowPrinter(std::shared_ptr<ROOT::RNTupleReader> reader,
                       std::unique_ptr<ROOT::REntry> entry, Options opts,
                       std::vector<FieldBinding> bindings)
    : reader_(std::move(reader)),
      entry_(std::move(entry)),
      opts_(std::move(opts)),
      bindings_(std::move(bindings)) {}

bool RowPrinter::PrintEntry(std::size_t entry_index) const {
    if (entry_index >= reader_->GetNEntries()) {
        std::cerr << "Entry index " << entry_index << " is out of range (n_entries="
                  << reader_->GetNEntries() << ")\n";
        return false;
    }

    reader_->LoadEntry(entry_index, *entry_);
    std::cout << "Entry " << entry_index << " / " << reader_->GetNEntries() - 1 << "\n";

    for (const auto& binding : bindings_) {
        switch (binding.kind) {
        case FieldKind::Int32:
            std::cout << binding.name << " (int32): "
                      << *std::get<std::shared_ptr<std::int32_t>>(binding.ptr) << "\n";
            break;
        case FieldKind::Int64:
            std::cout << binding.name << " (int64): "
                      << *std::get<std::shared_ptr<std::int64_t>>(binding.ptr) << "\n";
            break;
        case FieldKind::Float:
            std::cout << binding.name << " (float): "
                      << *std::get<std::shared_ptr<float>>(binding.ptr) << "\n";
            break;
        case FieldKind::Double:
            std::cout << binding.name << " (double): "
                      << *std::get<std::shared_ptr<double>>(binding.ptr) << "\n";
            break;
        case FieldKind::String:
            std::cout << binding.name << " (string): "
                      << *std::get<std::shared_ptr<std::string>>(binding.ptr) << "\n";
            break;
        case FieldKind::VecInt32:
            PrintVectorSample(binding.name,
                              *std::get<std::shared_ptr<std::vector<std::int32_t>>>(binding.ptr));
            break;
        case FieldKind::VecInt64:
            PrintVectorSample(binding.name,
                              *std::get<std::shared_ptr<std::vector<std::int64_t>>>(binding.ptr));
            break;
        case FieldKind::VecFloat:
            PrintVectorSample(binding.name,
                              *std::get<std::shared_ptr<std::vector<float>>>(binding.ptr));
            break;
        case FieldKind::VecDouble:
            PrintVectorSample(binding.name,
                              *std::get<std::shared_ptr<std::vector<double>>>(binding.ptr));
            break;
        }
    }

    return true;
}

std::size_t RowPrinter::EntryCount() const { return reader_->GetNEntries(); }

}  // namespace rntuple_reader
