#include "GreatChessBoard.h"

GreatChessBoard::GreatChessBoard()
{
	_height = 10;
	GreatChessBoard::Initialize();
}

GreatChessBoard::~GreatChessBoard()
{
}

Board* GreatChessBoard::Clone()
{
	return new GreatChessBoard(*this);
}

void GreatChessBoard::Initialize()
{
	_moveCount = 0;
	_halfMoveCount = 0;
	_pgn = "";
	SetCastling("-");
	_ep = "-";
	for (int i = 0; i < _width; i++)
	{
		for (int j = 0; j < _height; j++)
		{
			if (_initialSetup[j][i] != None)
			{
				SetData(i, j, Piece(_initialSetup[j][i], j < 5 ? Black : White));
			}
			else
			{
				SetData(i, j, std::nullopt);
			}
		}
	}
}

void GreatChessBoard::GetMoves(const std::optional<Piece>& piece, int x, int y)
{
	switch (piece->Type)
	{
	case King:
	case Pawn:
		// No castling, and no double step
		ShatranjBoard::GetMoves(piece, x, y);
		break;
	case Amazon:
		GetAmazonMoves(piece, x, y);
		break;
	default:
		CapablancaChessBoard::GetMoves(piece, x, y);
		break;
	}
}

std::string GreatChessBoard::GetStringCode(int x, int y) const
{
	if (GetData(x, y) == std::nullopt) return "";
	const PieceType pieceType = GetData(x, y)->Type;
	switch (pieceType)
	{
	case Archbishop:
	case Chancellor:
	case Amazon:
		return std::string(1, PgnLetter(pieceType));
	default:
		return CapablancaChessBoard::GetStringCode(x, y);
	}
}

char GreatChessBoard::PgnLetter(PieceType pieceType) const
{
	switch (pieceType)
	{
	case Archbishop:
		return 'V';
	case Chancellor:
		return 'W';
	default:
		return CapablancaChessBoard::PgnLetter(pieceType);
	}
}
