#include <iostream>
#include <cstddef>
#include <string>
#include "chess.hpp"
#include "uct.hpp"

int main() {
    ChessState game;
    // UCTTree<ChessState> tree(1.4, 10000);

    std::string action_string;
    while (game.get_status() == InProgress) {
        std::cout << game;
        // std::cout << "TODO: implement/uncomment everything..." << std::endl;

        std::cout << "Your turn. Where will you go? Use syntax like e2->e4" << std::endl;
        if (std::cin >> action_string) {
            auto action = ChessState::string_to_action_id(action_string);
            // tree.user_play(action);
            game = ChessState(game, action);
        } else {
            std::cerr << "Invalid input." << std::endl;
            return -1;
        }

        // if (game.get_status() == InProgress) {
        //     action = tree.computer_play();
        //     game = ChessState(game, action);
        // }
    }
    std::cout << game;
    std::cout << "Game status: " << game.get_status_string() << std::endl;
    return 0;
}
