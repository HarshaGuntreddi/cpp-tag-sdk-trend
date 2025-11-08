#pragma once

#include <unordered_map>
#include <vector>
#include <mutex>
#include <limits>
#include "tag_types.hpp"

namespace tag {

class TrendEngine {
public:
    void addSample(const Sample& s) {
        std::lock_guard<std::mutex> lock(mu_);
        series_[s.name].push_back(s);
    }

    struct WindowAgg {
        TimePoint start;
        TimePoint end;
        double min;
        double max;
        double avg;
        std::size_t count;
    };

    std::vector<WindowAgg> downsample(
        const std::string& name,
        TimePoint from,
        TimePoint to,
        std::chrono::seconds step) const
    {
        std::vector<WindowAgg> out;
        if (from >= to) return out;

        std::lock_guard<std::mutex> lock(mu_);
        auto it = series_.find(name);
        if (it == series_.end()) return out;

        auto currentStart = from;
        while (currentStart < to) {
            auto currentEnd = currentStart + step;

            double minV = std::numeric_limits<double>::infinity();
            double maxV = -std::numeric_limits<double>::infinity();
            double sum = 0.0;
            std::size_t cnt = 0;

            for (const auto& s : it->second) {
                if (s.ts >= currentStart && s.ts < currentEnd) {
                    if (auto p = std::get_if<double>(&s.value)) {
                        const double v = *p;
                        if (v < minV) minV = v;
                        if (v > maxV) maxV = v;
                        sum += v;
                        ++cnt;
                    }
                }
            }

            if (cnt > 0) {
                out.push_back(WindowAgg{
                    currentStart,
                    currentEnd,
                    minV,
                    maxV,
                    sum / static_cast<double>(cnt),
                    cnt
                });
            }

            currentStart = currentEnd;
        }

        return out;
    }

private:
    mutable std::mutex mu_;
    std::unordered_map<std::string, std::vector<Sample>> series_;
};

} // namespace tag
