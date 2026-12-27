#include <cstdint>
#include <thread>

#include <gtest/gtest.h>

#include "SampleRing.h"

TEST(SampleRingTest, RoundTrip) {
    SampleRing ring;
    ring.Resize(4);
    uint16_t in[6] = {1, 2, 3, 4, 5, 6};
    uint16_t out[6] = {};

    EXPECT_EQ(ring.Push(in, 3), 3u);
    EXPECT_EQ(ring.Pop(out, 6), 3u);
    EXPECT_EQ(out[0], 1);
    EXPECT_EQ(out[1], 2);
    EXPECT_EQ(out[2], 3);
    EXPECT_EQ(ring.Pop(out, 1), 0u);
}

TEST(SampleRingTest, WrapsPastTheEnd) {
    SampleRing ring;
    ring.Resize(4);
    uint16_t in[6] = {1, 2, 3, 4, 5, 6};
    uint16_t out[6] = {};

    // Move head to 3 so the next writes land at indexes 3, 0, 1.
    ring.Push(in, 3);
    ring.Pop(out, 3);

    EXPECT_EQ(ring.Push(in + 3, 3), 3u);
    EXPECT_EQ(ring.Pop(out, 3), 3u);
    EXPECT_EQ(out[0], 4);
    EXPECT_EQ(out[1], 5);
    EXPECT_EQ(out[2], 6);
}

TEST(SampleRingTest, FullRingDropsTheRest) {
    SampleRing ring;
    ring.Resize(4);
    uint16_t in[6] = {1, 2, 3, 4, 5, 6};

    EXPECT_EQ(ring.Push(in, 6), 4u);
    EXPECT_EQ(ring.Push(in, 1), 0u);
}

TEST(SampleRingTest, ClearDropsEverything) {
    SampleRing ring;
    ring.Resize(4);
    uint16_t in[3] = {1, 2, 3};
    uint16_t out[1] = {};

    ring.Push(in, 3);
    ring.Clear();

    EXPECT_EQ(ring.Pop(out, 1), 0u);
}

TEST(SampleRingTest, ProducerAndConsumerKeepOrder) {
    SampleRing ring;
    ring.Resize(64);
    const uint32_t total = 1000000;

    std::thread producer([&] {
        uint32_t next = 0;
        while (next < total) {
            uint16_t chunk[16];
            size_t n = 0;
            while (n < 16 && next + n < total) { chunk[n] = (uint16_t)(next + n); ++n; }
            next += (uint32_t)ring.Push(chunk, n);
        }
    });

    uint32_t expected = 0;
    while (expected < total) {
        uint16_t chunk[16];
        size_t n = ring.Pop(chunk, 16);
        for (size_t i = 0; i < n; ++i, ++expected)
            ASSERT_EQ(chunk[i], (uint16_t)expected);
    }
    producer.join();
}
