#include <atomic>
#include <chrono>
#include <csignal>
#include <cstdio>
#include <deque>
#include <iostream>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include "Config.h"
#include "../Common/Print.h"
#include "../Common/Serialization/AudioStats.h"
#include "TerminalHelpers.h"

// Set by Ctrl+C so the main loop can exit and clean up.
static std::atomic<bool> g_quit{false};

static void OnSignal(int) {
    g_quit = true;
}

// Lines typed on stdin. The input thread adds them, the main loop takes them.
static std::mutex g_inputMutex;
static std::deque<std::string> g_input;

static void ReadInput() {
    std::string line;
    while (std::getline(std::cin, line)) {
        std::lock_guard<std::mutex> lock(g_inputMutex);
        g_input.push_back(line);
    }
}

int main(int argc, const char *argv[]) {
    VoiceChatConfig config;
    if (auto exitCode = ConfigParser::Parse(argc, argv, config)) {
        return *exitCode;
    }

    bool dropped = false;
    std::unique_ptr<VoiceChatSession> session;  // a pointer, so the callback below can use it
    session = std::make_unique<VoiceChatSession>([&](const Event& event) {
        switch (event.type) {
        case EventType::CONNECTED: Print("connected as {}\n", session->SelfId()); break;
        case EventType::DISCONNECTED: Print("disconnected: {}\n", event.text); dropped = true; break;
        case EventType::PEER_LIST: {
            std::string list;
            for (const Peer& peer : session->Peers()) list += " " + TerminalHelpers::DescribePeer(peer);
            Print("peers:{}\n", list);
            break;
        }
        case EventType::PEER_JOINED: Print("joined {}\n", TerminalHelpers::DescribePeer(event.peer)); break;
        case EventType::PEER_LEFT: Print("left {}\n", TerminalHelpers::DescribePeer(event.peer)); break;
        case EventType::PEER_CHANGED: Print("changed {}\n", TerminalHelpers::DescribePeer(event.peer)); break;
        case EventType::TALKING_CHANGED:
            Print("{} {} talking\n", TerminalHelpers::DescribePeer(event.peer), event.peer.talking ? "started" : "stopped");
            break;
        case EventType::LOG: Print("{}\n", event.text); break;
        }
        fflush(stdout);  // stdout may be a pipe or a file
    });

    if (!session->Connect(config)) {
        return 1;
    }
    std::signal(SIGINT, OnSignal);
    std::thread(ReadInput).detach();

    bool quit = false;
    while (!quit && !g_quit && session->State() != SessionState::DISCONNECTED) {
        std::deque<std::string> lines;
        {
            std::lock_guard<std::mutex> lock(g_inputMutex);
            lines.swap(g_input);
        }
        VoiceChatOptions options = session->Options();
        long long channel;
        for (const std::string& line : lines) {
            if (line == "m") options.muted = !options.muted;
            else if (line == "l") options.loopback = !options.loopback;
            else if (sscanf(line.c_str(), "c %lld", &channel) == 1) options.channel = channel;
            else if (line == "q") quit = true;
            else if (line == "p") {
                Print("{}", TerminalHelpers::DescribePeers(session->Peers(), session->Options().channel));
                fflush(stdout);
            }
        }
        // Skip the resend when only q or unknown lines came in.
        const VoiceChatOptions& old = session->Options();
        if (options.muted != old.muted || options.loopback != old.loopback || options.channel != old.channel)
            session->UpdateOptions(options);

        session->Update();
        std::this_thread::sleep_for(std::chrono::milliseconds(config.syncIntervalMs));
    }

    session->Disconnect();
    VOICECHAT_AUDIO_STATS_PRINT();
    return dropped ? 1 : 0;
}
