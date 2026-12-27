find_package(cxxopts CONFIG REQUIRED)

# All client code except main(), so the tests can use it. It compiles once.
add_library(VoiceChatClientLib STATIC Config.cpp Config.h TerminalHelpers.cpp TerminalHelpers.h
        "../Common/Print.h" "../Common/Serialization/AudioStats.h")
target_link_libraries(VoiceChatClientLib PUBLIC VoiceChatCore PRIVATE cxxopts::cxxopts)

add_executable(VoiceChatClient main.cpp)
target_link_libraries(VoiceChatClient PRIVATE VoiceChatClientLib)

if(VOICECHAT_BUILD_TESTS)
    add_executable(TerminalHelperTests Tests/TerminalHelperTests.cpp)
    target_link_libraries(TerminalHelperTests PRIVATE VoiceChatClientLib GTest::gtest_main)
    add_test(NAME TerminalHelperTests COMMAND TerminalHelperTests)
endif()
