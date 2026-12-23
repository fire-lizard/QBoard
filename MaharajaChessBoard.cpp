#include "MaharajaChessBoard.h"

MaharajaChessBoard::MaharajaChessBoard()
{
	MaharajaChessBoard::Initialize();
}

MaharajaChessBoard::~MaharajaChessBoard()
{
}

Board* MaharajaChessBoard::Clone()
{
	return new MaharajaChessBoard(*this);
}

void MaharajaChessBoard::Initialize()
{
	ChessBoard::Initialize();
	for (int i = 0; i < _width; i++)
	{
		SetData(i, _height - 2, std::nullopt);
		SetData(i, _height - 1, i == 4 ? std::make_optional<Piece>(King, White) : std::nullopt);
	}
	_wkc = false;
	_wqc = false;
}

void MaharajaChessBoard::GetMoves(const std::optional<Piece>& piece, int x, int y)
{
	if (piece->Type == King && piece->Colour == White)
	{
		GetAmazonMoves(piece, x, y);
	}
	else
	{
		ChessBoard::GetMoves(piece, x, y);
	}
}

std::string MaharajaChessBoard::GetStringCode(int x, int y) const
{
	const std::optional<Piece> piece = GetData(x, y);
	return piece != std::nullopt && piece->Type == King && piece->Colour == White ? "M" : ChessBoard::GetStringCode(x, y);
}

char MaharajaChessBoard::PgnLetter(PieceType pieceType) const
{
	return pieceType == King && _moveCount % 2 == 0 ? 'M' : ChessBoard::PgnLetter(pieceType);
}
