//
// Created by Amin on 2026-12-17.
//

#include "TerminalHelpers.h"
#include <algorithm>
#include <format>
#include <map>
#include <vector>

std::string TerminalHelpers::DescribePeers(const VoiceChatSession &session) {
    std::string output = std::format("----------[Total Online: {}]----------\n", session.Peers().size());
    std::map<int64_t, std::vector<const Peer*>> channelsToPeers;
    for (const Peer& peer : session.Peers()) {
        channelsToPeers[peer.channel].push_back(&peer);
    }
    for (auto& [channel, peers] : channelsToPeers) {
        std::ranges::sort(peers, {},
                          [](const Peer* p){ return p->name; });
        if (session.Options().channel == channel) {
            output += std::format("\x1b[1m*** channel {} ***\x1b[0m\n", channel);
        } else {
            output += std::format("--- channel {} ---\n", channel);
        }
        for (const Peer* peer : peers) {
            output += std::format("{}{}\n", peer->name, peer->muted ? " 🔇 mute" : peer->talking ? " 🔊" : "");
        }
    }
    return output;
}

std::string TerminalHelpers::DescribePeer(const Peer &peer) {
    return std::format("{} {} (channel {}{})", peer.id, peer.name, peer.channel, peer.muted ? ", muted" : "");
}
