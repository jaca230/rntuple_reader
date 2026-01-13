#pragma once

#include "rntuple_reader/FieldBinding.h"

#include <ROOT/RNTupleReader.hxx>

#include <optional>
#include <vector>

namespace rntuple_reader {

class FieldBinder {
public:
    FieldBinder(ROOT::RNTupleReader& reader, ROOT::REntry& entry);

    // Bind supported top-level fields and return references to the binding list.
    const std::vector<FieldBinding>& BindSupported();

private:
    std::optional<FieldKind> DeduceKind(const std::string& type_name) const;

    ROOT::RNTupleReader& reader_;
    ROOT::REntry& entry_;
    std::vector<FieldBinding> bindings_;
};

}  // namespace rntuple_reader
