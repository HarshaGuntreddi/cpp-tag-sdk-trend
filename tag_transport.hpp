#pragma once

#include <string>
#include <functional>
#include "tag_types.hpp"

namespace tag {

class ITagTransport {
public:
    virtual ~ITagTransport() = default;

    virtual TagValue read(const std::string& name) = 0;
    virtual void write(const std::string& name, const TagValue& value) = 0;

    // subscribe is fire-and-forget here; real impl would expose handle to cancel
    virtual void subscribe(const std::string& name,
                           std::function<void(const Sample&)> cb) = 0;
};

} // namespace tag
