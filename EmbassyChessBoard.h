#pragma once
#include "CapablancaChessBoard.h"

class EmbassyChessBoard : public CapablancaChessBoard
{
public:
	EmbassyChessBoard();
	~EmbassyChessBoard() override;
	void Initialize() override;
	Board* Clone() override;

private:

	PieceType _backRank[10] = { Rook, Knight, Bishop, Queen, King, Chancellor, Archbishop, Bishop, Knight, Rook };
};
