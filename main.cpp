#include <iostream>
#include "tag_client.hpp"
#include "tag_subscription.hpp"
#include "trend_engine.hpp"
#include "dummy_transport.hpp"

using namespace tag;

int main() {
    auto transport = std::make_unique<DummyTransport>();
    TagClient client(std::move(transport));
    TrendEngine trend;

    Subscription sub(client.transport(), "temp", 1024,
        [&](const Sample& s) {
            trend.addSample(s);
        });

    for (int i = 0; i < 10; ++i) {
        client.write("temp", 20.0 + i);
    }

    auto now = Clock::now();
    auto buckets = trend.downsample("temp", now - std::chrono::seconds(5),
                                    now + std::chrono::seconds(5),
                                    std::chrono::seconds(5));

    std::cout << "cpp-tag-sdk-trend example, buckets=" << buckets.size() << "\n";
    return 0;
}
