#include <cstdint>
#include <iostream>
#include <cassert>
#include <vector>

// The Board class provides methods to return board state,
// manipulate the board, and to generate possible moves for a player.
// However, it is not responsible for checking the consistency
// or validity of the board state, which is delegated to the
// game engine.
class Board {
    // bit position offset for player two board bits
    static const int playerBoardLen = 9;
    static const int row_len = 3;
    static const int col_len = 3;
    static const int playerTurnBitOffset = 18;
    static const int endStateBitOffset = 19;
    // for a single player board
    static constexpr std::uint32_t winstateMasks[8] = {
        0b000000111,
        0b000111000,
        0b111000000,
        0b001001001,
        0b010010010,
        0b100100100,
        0b100010001,
        0b001010100
    };
    static const std::uint32_t playerBoardBitmask = 0b111111111;

    public:
        // player 1 always starts. (so turn bit is 0)
        Board(): bitboard(0){}
        Board(const Board& otherBoard): bitboard(otherBoard.bitboard) {}
        Board(const std::uint32_t boardValue): bitboard(boardValue) {}

        enum EndState : std::uint32_t {
            ONGOING = 0b00,
            PLAYER1_WIN = 0b01,
            PLAYER2_WIN = 0b10,
            DRAW = 0b11
        };

        enum NextTurnPlayer : std::uint32_t {
            PLAYER_1_NEXT = 0,
            PLAYER_2_NEXT = 1
        };

        void printBoard(bool verbose = false) const {
            for (int i=0; i < row_len; i++) {
                for (int j=0; j < col_len; j++) {
                    if (j == 0) {
                        std::cout << "| ";
                    }
                    const int total_offset = i * col_len + j;
                    assert(total_offset < playerBoardLen);
                    std::uint32_t bitmask = 1 << total_offset;
                    char piece;
                    if ((bitboard & bitmask) > 0) {
                        piece = '1';
                    } else if ((bitboard & (bitmask << playerBoardLen)) > 0) {
                        piece = '2';
                    } else {
                        piece = '0';
                    }
                    std::cout << piece << " | ";
                }
                std::cout << '\n';
            }
            std::cout << '\n';
            if (verbose) {
                std::cout << "next player val: " << getNextTurnPlayer() << "\n";
                std::cout << "end state val: " << getFlaggedEndState() << "\n";
            }
        }

        // this function is NOT responsible for checking legality of move.
        Board setPiece(const unsigned int position, const bool isPlayerTwo) const {
            assert(position < 9);

            std::uint32_t bitMask = 1;
            bitMask = bitMask << position;

            if (isPlayerTwo) {
                bitMask = bitMask << playerBoardLen;
            }

            return(Board(bitboard | bitMask));
        }

        NextTurnPlayer getNextTurnPlayer() const {
            const std::uint32_t bitmask = 0b1;
            std::uint32_t playerTurnBits = (bitboard >> playerTurnBitOffset) & bitmask;
            return(static_cast<NextTurnPlayer>(playerTurnBits));
        }

        Board toggleNextTurnPlayer() const {
            Board new_board = Board(bitboard ^ (0b1 << playerTurnBitOffset));
            return(new_board);
        }

        // get the end state based on the value of the end state bits.
        EndState getFlaggedEndState() const {
            const std::uint32_t bitmask = 0b11;
            std::uint32_t endStateBits = (bitboard >> endStateBitOffset) & bitmask;
            return(static_cast<EndState>(endStateBits));
        }

        Board setEndState(const EndState state) const {
            EndState cur_state = getFlaggedEndState();
            // can only set an end state if was ongoing.
            assert(cur_state == EndState::ONGOING);
            Board new_board = Board(bitboard | (state << endStateBitOffset));
            return(new_board);
        }

        // get the end state based on the state of the board.
        // does not consider invalid states.
        EndState getBoardEndState() const {
            const std::uint32_t p1Board = getPlayerBitboard(false);
            const std::uint32_t p2Board = getPlayerBitboard(true);
            if ((p1Board | p2Board) == playerBoardBitmask) {
                return(EndState::DRAW);
            } else if (checkPlayerBoardWin(p1Board)) {
                return(EndState::PLAYER1_WIN);
            } else if (checkPlayerBoardWin(p2Board)) {
                return(EndState::PLAYER2_WIN);
            } else {
                return(EndState::ONGOING);
            }
        }

        std::vector<unsigned int> getPossibleMoves(bool isPlayerTwo) {
            std::uint32_t playerBoard = getPlayerBitboard(isPlayerTwo);
            std::vector<unsigned int> possibleNextMoves;

            for (unsigned int i=0; i < playerBoardLen; i++) {
                std::uint32_t bitmask = 0b1 << i;
                if ((playerBoard & bitmask) == 0) {
                    possibleNextMoves.push_back(i);
                }
            }

            return(possibleNextMoves);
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

        std::uint32_t getPlayerBitboard(const bool isPlayerTwo) const {
            std::uint32_t bitboardToCheck = bitboard;
            if (isPlayerTwo) {
                bitboardToCheck = bitboardToCheck >> playerBoardLen; 
            }
            return(bitboardToCheck & playerBoardBitmask);
        }

        static bool checkPlayerBoardWin(std::uint32_t playerBoard) {
            for(std::uint32_t bitmask: winstateMasks) {
                if ((playerBoard & bitmask) == bitmask) return(true);
            }
            return(false);
        }
};


int main() {
    Board board(0b001111111000110100);
    std::vector<unsigned int> moves = board.getPossibleMoves(false);
    for (unsigned int i: moves)
        std::cout << i << ' ';
    std::cout << '\n';
}
