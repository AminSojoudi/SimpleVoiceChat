//
// Created by Amin on 2026-12-17.
//

#ifndef SIMPLEVOICECHAT_TERMINALHELPERS_H
#define SIMPLEVOICECHAT_TERMINALHELPERS_H
#include <string>
#include "VoiceChatSession.h"


class TerminalHelpers {
public:
    static std::string DescribePeers(const VoiceChatSession& session);
    static std::string DescribePeer(const Peer& peer);
};


#endif //SIMPLEVOICECHAT_TERMINALHELPERS_H
