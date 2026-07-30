#include <tomatoc/server.hpp>

bool tomatoC::Part::running() {
    return process.wait(rp::milliseconds(0)).second == std::errc::timed_out;
}
void tomatoC::Part::input(const std::vector<std::byte>& buffer) {
    if (!running())
        throw PartNotRunningException(
            "tomatoC::Part::input: cannot send input to part if it isn't running");
    // Send input to program
    auto raw_data = buffer.data();
    process.write(reinterpret_cast<const uint8_t*>(raw_data), buffer.size());
    // I'll fix this if... no, when it explodes
    // Reinterpret cast is the only way as far as I'm aware
}
void tomatoC::Part::input(const std::string& text) {
    std::vector<std::byte> buffer;
    std::memcpy(buffer.data(), text.c_str(), text.length());
    input(buffer);
}
void tomatoC::Part::start() {
    auto options = rp::options{.redirect = {.out = {rp::redirect::pipe}}};
    process.start(args, options);
}
tomatoC::Part& tomatoC::Server::getPart(const std::string& name) {
    return parts.at(name);
}
void tomatoC::Part::stop() {
    if (!running())
        return;
    if (!stop_input.has_value()) {
        kill();
        return;
    }
    input(stop_input.value());
}
void tomatoC::Part::kill() {
    if (!running())
        return;
    process.kill();
}
void tomatoC::Server::stopAllParts() {
    for (auto& [name, part] : parts) {
        part.stop();
    }
}
void tomatoC::Server::startAllParts() {
    for (auto& [name, part] : parts) {
        part.start();
    }
}
