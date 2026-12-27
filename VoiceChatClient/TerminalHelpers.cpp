//
// Created by Amin on 2026-12-17.
//

#include "TerminalHelpers.h"
#include <algorithm>
#include <format>
#include <map>
#include <vector>

std::string TerminalHelpers::DescribePeers(const std::vector<Peer> &peers, const int64_t currentUserChannel) {
    std::string output = std::format("----------[Total Online: {}]----------\n", peers.size());
    std::map<int64_t, std::vector<const Peer*>> channelsToPeers;
    for (const Peer& peer : peers) {
        channelsToPeers[peer.channel].push_back(&peer);
    }
    for (auto& [channel, channelPeers] : channelsToPeers) {
        std::ranges::sort(channelPeers, {},
                          [](const Peer* p){ return p->name; });
        if (currentUserChannel == channel) {
            output += std::format("\x1b[1m*** channel {} ***\x1b[0m\n", channel);
        } else {
            output += std::format("--- channel {} ---\n", channel);
        }
        for (const Peer* peer : channelPeers) {
            output += std::format("{}{}\n", peer->name, peer->muted ? " 🔇 mute" : peer->talking ? " 🔊" : "");
        }
    }
    return output;
}

std::string TerminalHelpers::DescribePeer(const Peer &peer) {
    return std::format("{} {} (channel {}{})", peer.id, peer.name, peer.channel, peer.muted ? ", muted" : "");
}
