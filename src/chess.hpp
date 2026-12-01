#pragma once
#include <iostream>
#include <array>
#include <string>
#include <cstddef>
#include <stdexcept>
#include "state.hpp"

class ChessState : public AbstractState<int, 64, 64 * 64> {
public:
    ChessState();
    ChessState(const ChessState &state, std::size_t action);
    std::ostream& print(std::ostream& os) const override;
    bool is_valid(std::size_t action) const override;
    void is_valid_thrower(std::size_t action) const override;
    Status compute_status() const override;
    static std::size_t string_to_action_id(const std::string &s);
private:
    void apply_move(std::size_t action);
    bool is_pseudo_valid(std::size_t action) const;
    bool in_check(bool white) const;
    std::size_t movecount{0};
};

inline std::size_t square_string_to_board_offset(const std::string &s) {
    std::size_t col;
    if (s[0] < 'a' || s[0] > 'h')
        throw std::invalid_argument("Bad square string: " + s);
    else
        col = s[0] - 'a';

    std::size_t row;
    if (s[1] < '1' || s[1] > '8')
        throw std::invalid_argument("Bad square string: " + s);
    else
        row = '8' - s[1];

    return (8 * row + col);
}

inline std::size_t ChessState::string_to_action_id(const std::string &s) {
    auto src = square_string_to_board_offset(s.substr(0, 2));
    auto dest = square_string_to_board_offset(s.substr(4, 2));
    return (src * 64 + dest);
}
