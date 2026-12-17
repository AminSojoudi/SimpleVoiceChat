find_package(cxxopts CONFIG REQUIRED)

add_executable(VoiceChatClient main.cpp Config.cpp Config.h "../Common/Print.h" "../Common/Serialization/AudioStats.h"
        TerminalHelpers.cpp
        TerminalHelpers.h)

target_link_libraries(VoiceChatClient VoiceChatCore cxxopts::cxxopts)
