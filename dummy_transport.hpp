#pragma once

#include <unordered_map>
#include <vector>
#include <mutex>
#include "tag_transport.hpp"

namespace tag {

class DummyTransport : public ITagTransport {
public:
    TagValue read(const std::string& name) override {
        std::lock_guard<std::mutex> lock(mu_);
        auto it = store_.find(name);
        if (it == store_.end()) return int64_t{0};
        return it->second;
    }

    void write(const std::string& name, const TagValue& value) override {
        std::lock_guard<std::mutex> lock(mu_);
        store_[name] = value;
        Sample s{name, value, Clock::now()};
        auto subIt = subs_.find(name);
        if (subIt != subs_.end()) {
            for (auto& cb : subIt->second) {
                cb(s);
            }
        }
    }

    void subscribe(const std::string& name,
                   std::function<void(const Sample&)> cb) override {
        std::lock_guard<std::mutex> lock(mu_);
        subs_[name].push_back(std::move(cb));
    }

private:
    std::unordered_map<std::string, TagValue> store_;
    std::unordered_map<std::string, std::vector<std::function<void(const Sample&)>>> subs_;
    std::mutex mu_;
};

} // namespace tag
