#include <cstdint>
#include <iostream>


class Board {
    public:
        // player 1 always starts. (so turn bit is 0)
        Board(): bitboard(0){}
        Board(const Board& otherBoard): bitboard(otherBoard.bitboard) {}
        Board(const std::uint32_t boardValue): bitboard(boardValue) {}
        
        void printBoard() const {
            std::cout << bitboard << '\n';
        }

    private:
        /*
        bitboard format:
        player 1 board [0-8]
        player 2 board [9-17]
        next turn player (0/1) [18]
        state [19-20]:
            00: ongoing
            01: p1 win
            10: p2 win
            11: draw
        unused [21-31]
        */
        // make immutable
        const std::uint32_t bitboard;
};


int main() {
    const Board board;
    board.printBoard();
}
