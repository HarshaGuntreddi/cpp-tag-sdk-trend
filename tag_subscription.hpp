#pragma once

#include <deque>
#include <mutex>
#include <atomic>
#include <functional>
#include "tag_types.hpp"
#include "tag_transport.hpp"

namespace tag {

class Subscription {
public:
    using Callback = std::function<void(const Sample&)>;

    Subscription(ITagTransport& transport,
                 std::string tagName,
                 std::size_t capacity,
                 Callback cb)
        : name_(std::move(tagName)),
          capacity_(capacity),
          cb_(std::move(cb)),
          closed_(false)
    {
        transport.subscribe(name_, [this](const Sample& s) {
            onSample(s);
        });
    }

    Subscription(const Subscription&) = delete;
    Subscription& operator=(const Subscription&) = delete;

    ~Subscription() {
        close();
    }

    void close() {
        bool expected = false;
        if (closed_.compare_exchange_strong(expected, true)) {
            std::lock_guard<std::mutex> lock(mu_);
            buffer_.clear();
        }
    }

    bool pop(Sample& out) {
        std::lock_guard<std::mutex> lock(mu_);
        if (buffer_.empty()) return false;
        out = buffer_.front();
        buffer_.pop_front();
        return true;
    }

private:
    void onSample(const Sample& s) {
        if (closed_.load()) return;

        {
            std::lock_guard<std::mutex> lock(mu_);
            if (buffer_.size() >= capacity_) {
                buffer_.pop_front(); // drop oldest
            }
            buffer_.push_back(s);
        }

        if (cb_) cb_(s);
    }

    std::string name_;
    std::size_t capacity_;
    Callback cb_;
    std::deque<Sample> buffer_;
    std::mutex mu_;
    std::atomic<bool> closed_;
};

} // namespace tag
