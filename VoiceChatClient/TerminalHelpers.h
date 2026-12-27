//
// Created by Amin on 2026-12-17.
//

#ifndef SIMPLEVOICECHAT_TERMINALHELPERS_H
#define SIMPLEVOICECHAT_TERMINALHELPERS_H
#include <cstdint>
#include <string>
#include <vector>
#include "VoiceChatSession.h"


class TerminalHelpers {
public:
    static std::string DescribePeers(const std::vector<Peer> &peers, int64_t currentUserChannel);
    static std::string DescribePeer(const Peer& peer);
};


#endif //SIMPLEVOICECHAT_TERMINALHELPERS_H
