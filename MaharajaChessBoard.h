#pragma once
#include "ChessBoard.h"

// The Maharaja and the Sepoys. White has a single piece, the Maharaja: a queen that also leaps like
// a knight, and that loses the game when it is mated. It is kept as White's King, so everything that
// looks for the royal piece - check, mate, game over - finds it without knowing this variant exists.
class MaharajaChessBoard : public ChessBoard
{
public:
	MaharajaChessBoard();
	~MaharajaChessBoard() override;
	void Initialize() override;
	Board* Clone() override;
	void GetMoves(const std::optional<Piece>& piece, int x, int y) override;
	std::string GetStringCode(int x, int y) const override;

protected:
	char PgnLetter(PieceType pieceType) const override;
};
