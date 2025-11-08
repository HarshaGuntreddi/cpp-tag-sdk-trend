#include <cassert>
#include <iostream>
#include "tag_client.hpp"
#include "tag_subscription.hpp"
#include "trend_engine.hpp"
#include "dummy_transport.hpp"

using namespace tag;

static void test_read_write() {
    auto t = std::make_unique<DummyTransport>();
    TagClient c(std::move(t));
    c.write("x", int64_t{42});
    auto v = c.read("x");
    assert(std::get<int64_t>(v) == 42);
}

static void test_subscription_and_trend() {
    DummyTransport t;
    TrendEngine trend;
    Subscription sub(t, "temp", 4, [&](const Sample& s) {
        trend.addSample(s);
    });

    auto base = Clock::now();
    for (int i = 0; i < 4; ++i) {
        Sample s{"temp", 10.0 + i, base + std::chrono::seconds(i)};
        t.write("temp", s.value);
    }

    auto buckets = trend.downsample("temp",
                                    base,
                                    base + std::chrono::seconds(5),
                                    std::chrono::seconds(5));
    assert(!buckets.empty());
}

int main() {
    test_read_write();
    test_subscription_and_trend();
    std::cout << "all tests ok\n";
    return 0;
}
