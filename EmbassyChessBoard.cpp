#include "EmbassyChessBoard.h"

EmbassyChessBoard::EmbassyChessBoard()
{
	EmbassyChessBoard::Initialize();
}

EmbassyChessBoard::~EmbassyChessBoard()
{
}

Board* EmbassyChessBoard::Clone()
{
	return new EmbassyChessBoard(*this);
}

// Capablanca Chess played from Grand Chess's line-up, so only the back ranks are different.
void EmbassyChessBoard::Initialize()
{
	CapablancaChessBoard::Initialize();
	for (int i = 0; i < _width; i++)
	{
		SetData(i, 0, Piece(_backRank[i], Black));
		SetData(i, _height - 1, Piece(_backRank[i], White));
	}
}
