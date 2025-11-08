#pragma once

#include <string>
#include <variant>
#include <chrono>

namespace tag {

using Clock = std::chrono::system_clock;
using TimePoint = std::chrono::time_point<Clock>;

using TagValue = std::variant<int64_t, double, bool, std::string>;

struct Sample {
    std::string name;
    TagValue value;
    TimePoint ts;
};

} // namespace tag
