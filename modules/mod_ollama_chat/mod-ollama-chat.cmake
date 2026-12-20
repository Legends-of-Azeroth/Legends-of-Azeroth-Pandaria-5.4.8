# mod-ollama-chat for the Legends of Azeroth Pandaria 5.4.8 core.
#
# The core's modules/CMakeLists.txt globs every source under modules/* into
# the "modules" static library and adds all module subdirectories to the
# include path automatically, so NO CMake changes are needed to build the
# module itself. This file only adds what the core cannot know about:
# OpenSSL for https:// endpoints (cpp-httplib) and the Windows socket libs.
#
# Enable it by appending this ONE line to the end of modules/CMakeLists.txt:
#
#   include(${CMAKE_CURRENT_SOURCE_DIR}/mod_ollama_chat/mod-ollama-chat.cmake)
#
# Without it the module still builds and works for plain http:// endpoints
# (local Ollama on http://localhost:11434), it just reports https:// URLs
# as unavailable at startup.

if(TARGET modules)
    # Local endpoints first: OpenSSL support is compiled in when available,
    # because the same build is used for cloud providers (OpenAI/Claude).
    find_package(OpenSSL QUIET)
    if(OpenSSL_FOUND OR OPENSSL_FOUND)
        target_compile_definitions(modules PRIVATE CPPHTTPLIB_OPENSSL_SUPPORT)
        target_link_libraries(modules PRIVATE OpenSSL::SSL OpenSSL::Crypto)
        message(STATUS "[mod-ollama-chat] OpenSSL found - HTTPS support enabled")
    else()
        message(STATUS "[mod-ollama-chat] OpenSSL not found - only http:// endpoints supported")
    endif()

    if(WIN32)
        # cpp-httplib needs winsock; OpenSSL may need crypt32.
        target_link_libraries(modules PRIVATE ws2_32 crypt32)
    else()
        target_link_libraries(modules PRIVATE pthread)
    endif()
endif()
