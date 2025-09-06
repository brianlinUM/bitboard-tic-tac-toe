default: game

game:
	g++ src/board.cpp -o game.bin

clean:
	rm game.bin
