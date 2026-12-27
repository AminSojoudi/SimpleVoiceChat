//
// Created by Amin on 2026-12-26.
//
#include <gtest/gtest.h>
#include "../TerminalHelpers.h"

TEST(TerminalHelperTests, DescribePeerShowsIdNameAndChannel) {
    const Peer peer{.id = 10, .name = "Amin", .channel = 10, .talking = true};
    EXPECT_EQ(TerminalHelpers::DescribePeer(peer), "10 Amin (channel 10)");
}

TEST(TerminalHelperTests, DescribePeersGroupsByChannelAndSortsByName) {
    // Dan comes before Amy on purpose, so a missing sort fails this test.
    const std::vector<Peer> peers{
        {.id = 1, .name = "Dan", .channel = 12},
        {.id = 2, .name = "Zoe", .channel = 3, .muted = true},
        {.id = 3, .name = "Amy", .channel = 12, .talking = true},
    };

    const std::string expected =
        "----------[Total Online: 3]----------\n"
        "--- channel 3 ---\n"
        "Zoe 🔇 mute\n"
        "\x1b[1m*** channel 12 ***\x1b[0m\n"
        "Amy 🔊\n"
        "Dan\n";
    EXPECT_EQ(TerminalHelpers::DescribePeers(peers, 12), expected);
}
