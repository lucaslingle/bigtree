#include <iostream>
#include <cstddef>
#include <string>
#include "chess.hpp"
#include "parallel_uct.hpp"

int main() {
    ChessState game;
    ParallelUCTTree<ChessState> tree(1.4, 10000, 1000);

    std::string action_string;
    std::size_t action;
    while (game.get_status() == InProgress) {
        std::cout << game;
        std::cout << "Your turn. Where will you go? Use syntax like e2->e4" << std::endl;
        if (std::cin >> action_string) {
            action = ChessState::string_to_action_id(action_string);
            tree.user_play(action);
            game = ChessState(game, action);
        } else {
            std::cerr << "Invalid input." << std::endl;
            return -1;
        }

        if (game.get_status() == InProgress) {
            action = tree.computer_play();
            game = ChessState(game, action);
        }
    }
    std::cout << game;
    std::cout << "Game status: " << game.get_status_string() << std::endl;
    return 0;
}
