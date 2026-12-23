#include "UltimaChessBoard.h"

UltimaChessBoard::UltimaChessBoard()
{
	UltimaChessBoard::Initialize();
}

UltimaChessBoard::~UltimaChessBoard()
{
}

Board* UltimaChessBoard::Clone()
{
	return new UltimaChessBoard(*this);
}

// Black's back rank is White's turned round, not mirrored, so each King faces the other's Withdrawer.
void UltimaChessBoard::Initialize()
{
	ChessBoard::Initialize();
	SetCastling("-");
	_captured = false;
	for (int i = 0; i < _width; i++)
	{
		SetData(i, 0, Piece(_backRank[_width - 1 - i], Black));
		SetData(i, _height - 1, Piece(_backRank[i], White));
	}
}

// Whether an enemy of pieceColour stands there - of the given type, if there is one.
bool UltimaChessBoard::IsEnemy(int x, int y, PieceColour pieceColour, PieceType pieceType) const
{
	const std::optional<Piece> piece = GetData(x, y);
	return piece != std::nullopt && piece->Colour != pieceColour && (pieceType == None || piece->Type == pieceType);
}

// Nothing moves next to the enemy Immobilizer; the Immobilizer itself is held the same way by an
// enemy Chameleon. A frozen Immobilizer goes on freezing.
bool UltimaChessBoard::IsFrozen(const Piece& piece, int x, int y) const
{
	for (int dx = -1; dx <= 1; dx++)
	{
		for (int dy = -1; dy <= 1; dy++)
		{
			if (IsEnemy(x + dx, y + dy, piece.Colour, Immobilizer) ||
				(piece.Type == Immobilizer && IsEnemy(x + dx, y + dy, piece.Colour, Chameleon))) return true;
		}
	}
	return false;
}

// Slide along one line. A Long Leaper goes on past any enemy that has an empty square right behind
// it, as often as that happens on the line; a Chameleon does so only past enemy Long Leapers.
void UltimaChessBoard::CheckLine(const Piece& piece, int x, int y, int dx, int dy)
{
	for (x += dx, y += dy; CheckPosition(x, y); x += dx, y += dy)
	{
		if (GetData(x, y) == std::nullopt)
		{
			_moves.emplace_back(x, y);
			continue;
		}
		const bool leaps = (piece.Type == LongLeaper && IsEnemy(x, y, piece.Colour)) ||
			(piece.Type == Chameleon && IsEnemy(x, y, piece.Colour, LongLeaper));
		if (!leaps || GetData(x + dx, y + dy) != std::nullopt) break;
	}
}

void UltimaChessBoard::GetMoves(const std::optional<Piece>& piece, int x, int y)
{
	_moves.clear();
	// A frozen King is lost, as Nebiyu plays it: not even taking the Immobilizer saves it. The
	// published rules only hold the King in place.
	const auto [kx, ky] = GetPieceLocation(King, piece->Colour);
	if (kx >= 0 && IsFrozen(Piece(King, piece->Colour), kx, ky)) return;
	if (IsFrozen(*piece, x, y))
	{
		// All a frozen piece can still do is leave the board, which takes up its owner's move. That is
		// written as a move onto its own square.
		_moves.emplace_back(x, y);
		return;
	}
	for (int dx = -1; dx <= 1; dx++)
	{
		for (int dy = -1; dy <= 1; dy++)
		{
			if (dx == 0 && dy == 0) continue;
			if (piece->Type == King)
			{
				CheckMove(piece, x + dx, y + dy);
			}
			else if (piece->Type != Pawn || dx == 0 || dy == 0) // Pawns go like rooks, the rest like queens
			{
				CheckLine(*piece, x, y, dx, dy);
				// A Chameleon takes a King the way a King takes
				if (piece->Type == Chameleon && IsEnemy(x + dx, y + dy, piece->Colour, King)) _moves.emplace_back(x + dx, y + dy);
			}
		}
	}
}

// What the piece on (x1,y1) captures by going to (x2,y2), other than whatever it lands on:
//  Pawn        - an enemy orthogonally next to where it stops, with a friend right behind that enemy
//  Withdrawer  - the enemy it steps directly away from
//  Long Leaper - the enemies it jumps over
//  Coordinator - enemies where its rank and file cross those of its own King
//  Chameleon   - each enemy the way that enemy captures, so it takes no Chameleon and no Immobilizer
std::vector<std::pair<int, int>> UltimaChessBoard::Victims(int x1, int y1, int x2, int y2) const
{
	std::vector<std::pair<int, int>> victims;
	const std::optional<Piece> piece = GetData(x1, y1);
	if (piece == std::nullopt || (x1 == x2 && y1 == y2)) return victims;
	const PieceColour colour = piece->Colour;
	const bool chameleon = piece->Type == Chameleon;
	const int dx = (x2 > x1) - (x2 < x1);
	const int dy = (y2 > y1) - (y2 < y1);

	if (piece->Type == LongLeaper || chameleon)
	{
		for (int x = x1 + dx, y = y1 + dy; CheckPosition(x, y) && (x != x2 || y != y2); x += dx, y += dy)
		{
			if (IsEnemy(x, y, colour)) victims.emplace_back(x, y);
		}
	}
	if (piece->Type == Pawn || (chameleon && (dx == 0 || dy == 0)))
	{
		for (const auto& [sx, sy] : { std::pair(1, 0), std::pair(-1, 0), std::pair(0, 1), std::pair(0, -1) })
		{
			const std::optional<Piece> partner = GetData(x2 + 2 * sx, y2 + 2 * sy);
			if (IsEnemy(x2 + sx, y2 + sy, colour, chameleon ? Pawn : None) && partner != std::nullopt && partner->Colour == colour)
			{
				victims.emplace_back(x2 + sx, y2 + sy);
			}
		}
	}
	if ((piece->Type == Withdrawer && IsEnemy(x1 - dx, y1 - dy, colour)) ||
		(chameleon && IsEnemy(x1 - dx, y1 - dy, colour, Withdrawer)))
	{
		victims.emplace_back(x1 - dx, y1 - dy);
	}
	if (piece->Type == Coordinator || chameleon)
	{
		const auto [kx, ky] = GetPieceLocation(King, colour);
		for (const auto& [x, y] : { std::pair(x2, ky), std::pair(kx, y2) })
		{
			if (kx >= 0 && IsEnemy(x, y, colour, chameleon ? Coordinator : None)) victims.emplace_back(x, y);
		}
	}
	return victims;
}

// Straight to Board::Move: there is no castling and no en passant for ChessBoard::Move to look after.
bool UltimaChessBoard::Move(int oldX, int oldY, int newX, int newY, bool cl)
{
	auto victims = Victims(oldX, oldY, newX, newY);
	const bool captured = !victims.empty() || GetData(newX, newY) != std::nullopt;
	const bool pawn = GetData(oldX, oldY)->Type == Pawn;
	if (!Board::Move(oldX, oldY, newX, newY, cl)) return false;
	if (oldX == newX && oldY == newY) victims.emplace_back(newX, newY); // a frozen piece leaving the board
	for (const auto& [x, y] : victims)
	{
		SetData(x, y, std::nullopt);
	}
	_captured = captured;
	_halfMoveCount = captured || pawn ? 0 : _halfMoveCount + 1;
	return true;
}

// Hardly anything here captures by displacement, so reaching the square proves nothing: what counts
// is whether some enemy move would take what stands on it. Freezing a King is as good as taking it.
bool UltimaChessBoard::IsSquareUnderAttack(int x, int y, PieceColour pieceColour)
{
	const std::optional<Piece> piece = GetData(x, y);
	if (piece != std::nullopt && piece->Type == King && IsFrozen(*piece, x, y)) return true;
	const auto opponentMoves = GetAllMoves(pieceColour == White ? Black : White);
	return std::ranges::any_of(opponentMoves, [&](const std::tuple<int, int, int, int>& t)
	{
		const auto& [x1, y1, x2, y2] = t;
		if (x2 == x && y2 == y) return true;
		const auto victims = Victims(x1, y1, x2, y2);
		return std::ranges::find(victims, std::pair(x, y)) != victims.end();
	});
}

std::string UltimaChessBoard::GetStringCode(int x, int y) const
{
	if (GetData(x, y) == std::nullopt) return "";
	const PieceType pieceType = GetData(x, y)->Type;
	switch (pieceType)
	{
	case Withdrawer:
	case LongLeaper:
	case Coordinator:
	case Immobilizer:
	case Chameleon:
		return std::string(1, PgnLetter(pieceType));
	default:
		return ChessBoard::GetStringCode(x, y);
	}
}

// The caller judges a capture by what stood on the destination, which says nothing here.
void UltimaChessBoard::WriteMove(PieceType pieceType, int x1, int y1, int x2, int y2, char promotion, bool)
{
	ChessBoard::WriteMove(pieceType, x1, y1, x2, y2, promotion, _captured);
}
