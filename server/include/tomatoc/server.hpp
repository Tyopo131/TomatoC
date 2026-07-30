#pragma once
#include <cstring>
#include <reproc++/reproc.hpp>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

namespace rp = reproc;

namespace tomatoC {
    class PartNotFoundException : public std::out_of_range {
        using std::out_of_range::out_of_range;
    };
    class PartNotRunningException : public std::logic_error {
        using std::logic_error::logic_error;
    };
    class Part {
        rp::process process;

    public:
        std::string program;
        std::vector<std::string> args;
        std::optional<std::string> stop_input;
        bool running();
        void input(const std::string& text);
        void input(const std::vector<std::byte>& buffer);
        void start();
        void stop();
        void kill();
    };
    class Server {
        std::unordered_map<std::string, Part> parts;

    public:
        Part& getPart(const std::string& name);
        void stopAllParts();
        void startAllParts();
    };

};
