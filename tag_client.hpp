#pragma once

#include <memory>
#include <mutex>
#include "tag_transport.hpp"

namespace tag {

class TagClient {
public:
    explicit TagClient(std::unique_ptr<ITagTransport> transport)
        : transport_(std::move(transport)) {}

    TagClient(const TagClient&) = delete;
    TagClient& operator=(const TagClient&) = delete;

    TagClient(TagClient&&) noexcept = default;
    TagClient& operator=(TagClient&&) noexcept = default;

    TagValue read(const std::string& name) {
        std::lock_guard<std::mutex> lock(mu_);
        return transport_->read(name);
    }

    void write(const std::string& name, const TagValue& value) {
        std::lock_guard<std::mutex> lock(mu_);
        transport_->write(name, value);
    }

    ITagTransport& transport() { return *transport_; }

private:
    std::unique_ptr<ITagTransport> transport_;
    std::mutex mu_;
};

} // namespace tag
