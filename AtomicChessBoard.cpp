#include "AtomicChessBoard.h"

AtomicChessBoard::AtomicChessBoard()
{
	_width = 8;
	_height = 8;
	AtomicChessBoard::Initialize();
}

AtomicChessBoard::~AtomicChessBoard()
{
}

Board* AtomicChessBoard::Clone()
{
	AtomicChessBoard* cb = new AtomicChessBoard();
	for (int i = 0; i < GetWidth(); i++)
	{
		for (int j = 0; j < GetHeight(); j++)
		{
			const std::optional<Piece> p = GetData(i, j);
			cb->SetData(i, j, p != std::nullopt ? std::make_optional<Piece>(p->Type, p->Colour) : std::nullopt);
		}
	}
	cb->SetMoveCount(_moveCount);
	cb->SetHalfMoveCount(_halfMoveCount);
	cb->SetCastling(GetCastling());
	cb->SetEnPassant(_ep);
	return cb;
}

void AtomicChessBoard::Initialize()
{
	_moveCount = 0;
	_halfMoveCount = 0;
	_pgn = "";
	_wkc = true;
	_wqc = true;
	_bkc = true;
	_bqc = true;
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

// Nobody may blow up their own king, so a king never captures and nothing is captured beside it.
// That is also why two kings standing side by side cannot be in check.
void AtomicChessBoard::GetMoves(const std::optional<Piece>& piece, int x, int y)
{
	ChessBoard::GetMoves(piece, x, y);
	if (piece == std::nullopt) return;
	const auto [kx, ky] = GetPieceLocation(King, piece->Colour);
	if (kx < 0) return;
	std::erase_if(_moves, [&](const std::pair<int, int>& to)
	{
		const std::optional<Piece> target = GetData(to.first, to.second);
		const bool captures = target != std::nullopt ? target->Colour != piece->Colour : piece->Type == Pawn && to.first != x;
		return captures && abs(to.first - kx) < 2 && abs(to.second - ky) < 2;
	});
}

bool AtomicChessBoard::Move(int oldX, int oldY, int newX, int newY, bool cl)
{
	const PieceType destPieceType = GetData(newX, newY) != std::nullopt ? GetData(newX, newY)->Type : None;
	// An en passant capture lands on an empty square, so the destination alone does not say whether
	// anything was taken. A pawn only ever changes file to capture.
	const std::optional<Piece> mover = GetData(oldX, oldY);
	const bool enPassant = destPieceType == None && mover != std::nullopt && mover->Type == Pawn && oldX != newX;
	const bool result = ChessBoard::Move(oldX, oldY, newX, newY, cl);
	if (result && GetData(newX, newY) != std::nullopt)
	{
		_data[newX][newY]->HasMoved = true;
		if (destPieceType != None || enPassant)
		{
			Explode(newX, newY);
		}
	}
	return result;
}

// A capture takes the capturing piece with it, and every non-pawn on the eight neighbouring
// squares. Pawns only die when they are the piece that was captured - the blast goes over them.
// Both halves of that were wrong: the capturer was left standing and adjacent pawns were swept
// away, so QBoard's board disagreed with the engine's from the first capture of the game.
void AtomicChessBoard::Explode(int x, int y)
{
    constexpr int directions[8][2] =
    {
        {0, 1}, {1, 0}, {0, -1}, {-1, 0}, // Right, Down, Left, Up
        {-1, -1}, {-1, 1}, {1, -1}, {1, 1} // NW, NE, SW, SE
    };
    SetData(x, y, std::nullopt);
    for (const auto direction : directions)
    {
        const int i = x + direction[0];
        const int j = y + direction[1];
        const std::optional<Piece> p = GetData(i, j);
        if (p != std::nullopt && p->Type != Pawn)
        {
            SetData(i, j, std::nullopt);
        }
    }
}
