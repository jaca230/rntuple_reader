#include "rntuple_reader/FieldBinder.h"

#include <ROOT/REntry.hxx>

#include <iostream>
#include <string>

namespace rntuple_reader {

FieldBinder::FieldBinder(ROOT::RNTupleReader& reader, ROOT::REntry& entry)
    : reader_(reader), entry_(entry) {}

const std::vector<FieldBinding>& FieldBinder::BindSupported() {
    bindings_.clear();
    for (const auto& field_desc : reader_.GetDescriptor().GetTopLevelFields()) {
        const auto type_name = std::string(field_desc.GetTypeName());
        auto kind = DeduceKind(type_name);
        if (!kind.has_value()) {
            std::cerr << "Skipping unsupported field '" << field_desc.GetFieldName() << "' of type "
                      << type_name << "\n";
            continue;
        }
        FieldBinding binding{std::string(field_desc.GetFieldName()), *kind, {}};
        switch (binding.kind) {
        case FieldKind::Int32:
            binding.ptr = entry_.GetPtr<std::int32_t>(binding.name);
            break;
        case FieldKind::Int64:
            binding.ptr = entry_.GetPtr<std::int64_t>(binding.name);
            break;
        case FieldKind::Float:
            binding.ptr = entry_.GetPtr<float>(binding.name);
            break;
        case FieldKind::Double:
            binding.ptr = entry_.GetPtr<double>(binding.name);
            break;
        case FieldKind::String:
            binding.ptr = entry_.GetPtr<std::string>(binding.name);
            break;
        case FieldKind::VecInt32:
            binding.ptr = entry_.GetPtr<std::vector<std::int32_t>>(binding.name);
            break;
        case FieldKind::VecInt64:
            binding.ptr = entry_.GetPtr<std::vector<std::int64_t>>(binding.name);
            break;
        case FieldKind::VecFloat:
            binding.ptr = entry_.GetPtr<std::vector<float>>(binding.name);
            break;
        case FieldKind::VecDouble:
            binding.ptr = entry_.GetPtr<std::vector<double>>(binding.name);
            break;
        }
        bindings_.push_back(std::move(binding));
    }
    return bindings_;
}

std::optional<FieldKind> FieldBinder::DeduceKind(const std::string& type_name) const {
    if (type_name == "std::int32_t") return FieldKind::Int32;
    if (type_name == "std::int64_t") return FieldKind::Int64;
    if (type_name == "float") return FieldKind::Float;
    if (type_name == "double") return FieldKind::Double;
    if (type_name == "std::string") return FieldKind::String;
    if (type_name == "std::vector<std::int32_t>") return FieldKind::VecInt32;
    if (type_name == "std::vector<std::int64_t>") return FieldKind::VecInt64;
    if (type_name == "std::vector<float>") return FieldKind::VecFloat;
    if (type_name == "std::vector<double>") return FieldKind::VecDouble;
    return std::nullopt;
}

}  // namespace rntuple_reader
