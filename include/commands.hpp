#include <string>
#include <vector>
#include <state.hpp>
#include <iostream>

namespace commands {
    void printHelp();
    void print(const std::vector<std::string>& tokens, const state::State& state);
    void input(const std::vector<std::string>& tokens, state::State& state);
    void apply(const std::vector<std::string>& tokens, state::State& state);
    void regression(const std::vector<std::string>& tokens, state::State& state);
    void unit(const std::vector<std::string>& tokens, state::State& state);
    void figure(const std::vector<std::string>& tokens, state::State& state);
}