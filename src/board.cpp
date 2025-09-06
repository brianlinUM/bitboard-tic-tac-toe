#include <cstdint>
#include <iostream>
#include <cassert>

class Board {
    // bit position offset for player two board bits
    static const int playerTwoOffset = 9;

    public:
        // player 1 always starts. (so turn bit is 0)
        Board(): bitboard(0){}
        Board(const Board& otherBoard): bitboard(otherBoard.bitboard) {}
        Board(const std::uint32_t boardValue): bitboard(boardValue) {}
        
        void printBoard() const {
            std::cout << bitboard << '\n';
        }

        Board makeMove(const unsigned int position, const bool isPlayerTwo) const {
            assert(position < 9);

            std::uint32_t bitMask = 1;
            bitMask = bitMask << position;

            if (isPlayerTwo) {
                bitMask = bitMask << playerTwoOffset;
            }

            return(Board(bitboard | bitMask));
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
    Board board;
    board.printBoard();
    Board board2 = board.makeMove(0, true);
    board2.printBoard();
}
