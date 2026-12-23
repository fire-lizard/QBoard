#pragma once
#include "CapablancaChessBoard.h"

// Indian Great Chess, 10x10: the Vizir (bishop + knight) is an Archbishop here, the War machine
// (rook + knight) a Chancellor and the Giraffe (queen + knight) an Amazon.
class GreatChessBoard : public CapablancaChessBoard
{
public:
	GreatChessBoard();
	~GreatChessBoard() override;
	void Initialize() override;
	Board* Clone() override;
	void GetMoves(const std::optional<Piece>& piece, int x, int y) override;
	std::string GetStringCode(int x, int y) const override;

protected:
	char PgnLetter(PieceType pieceType) const override;

private:

	PieceType _initialSetup[10][10] = {
		{ Rook, Knight, Bishop, Queen, King, Amazon, Archbishop, Bishop, Knight, Rook },
		{ Pawn, Pawn, Pawn, Pawn, Chancellor, Chancellor, Pawn, Pawn, Pawn, Pawn },
		{ None, None, None, None, Pawn, Pawn, None, None, None, None },
		{ None, None, None, None, None, None, None, None, None, None },
		{ None, None, None, None, None, None, None, None, None, None },
		{ None, None, None, None, None, None, None, None, None, None },
		{ None, None, None, None, None, None, None, None, None, None },
		{ None, None, None, None, Pawn, Pawn, None, None, None, None },
		{ Pawn, Pawn, Pawn, Pawn, Chancellor, Chancellor, Pawn, Pawn, Pawn, Pawn },
		{ Rook, Knight, Bishop, Archbishop, Amazon, King, Queen, Bishop, Knight, Rook }
	};
};
