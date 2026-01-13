#pragma once

#include <memory>
#include <string>
#include <variant>
#include <vector>

namespace rntuple_reader {

enum class FieldKind {
    Int32,
    Int64,
    Float,
    Double,
    String,
    VecInt32,
    VecInt64,
    VecFloat,
    VecDouble
};

using BindingPtr =
    std::variant<std::shared_ptr<std::int32_t>, std::shared_ptr<std::int64_t>,
                 std::shared_ptr<float>, std::shared_ptr<double>, std::shared_ptr<std::string>,
                 std::shared_ptr<std::vector<std::int32_t>>,
                 std::shared_ptr<std::vector<std::int64_t>>, std::shared_ptr<std::vector<float>>,
                 std::shared_ptr<std::vector<double>>>;

struct FieldBinding {
    std::string name;
    FieldKind kind;
    BindingPtr ptr;
};

}  // namespace rntuple_reader
