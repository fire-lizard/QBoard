#include "TenjikuShogiBoard.h"

TenjikuShogiBoard::TenjikuShogiBoard()
{
	_width = 16;
	_height = 16;
	TenjikuShogiBoard::Initialize();
}

TenjikuShogiBoard::~TenjikuShogiBoard()
{
}

void TenjikuShogiBoard::Initialize()
{
	for (int i = 0; i < _width; i++)
	{
		for (int j = 0; j < _height; j++)
		{
			if (_initialSetup[j][i] != None)
			{
                SetData(i, j, Piece(_initialSetup[j][i], j < 7 ? Black : White));
			}
			else
			{
				SetData(i, j, std::nullopt);
			}
		}
	}
}

Board* TenjikuShogiBoard::Clone()
{
	TenjikuShogiBoard* cb = new TenjikuShogiBoard();
	for (int i = 0; i < GetWidth(); i++)
	{
		for (int j = 0; j < GetHeight(); j++)
		{
			const std::optional<Piece> p = GetData(i, j);
            cb->SetData(i, j, p != std::nullopt ? std::make_optional<Piece>(p->Type, p->Colour) : std::nullopt);
		}
	}
	cb->SetMoveCount(_moveCount);
	return cb;
}

void TenjikuShogiBoard::Promote(int x, int y, PieceType pt)
{
    if (GetData(x, y) != std::nullopt)
    {
		_data[x][y]->IsPromoted = true;
        PieceType pieceType = None;
        switch (_data[x][y]->Type)
        {
        case BishopGeneral:
            pieceType = ViceGeneral;
            break;
        case RookGeneral:
            pieceType = GreatGeneral;
            break;
        case Dog:
            pieceType = MultiGeneral;
            break;
        case SideSoldier:
            pieceType = WaterBuffalo;
            break;
        case VerticalSoldier:
            pieceType = ChariotSoldier;
            break;
        case ChariotSoldier:
            pieceType = HeavenlyTetrarch;
            break;
        case WaterBuffalo:
            pieceType = FireDemon;
            break;
        case Queen:
            pieceType = FreeEagle;
            break;
        case Iron:
            pieceType = VerticalSoldier;
            break;
        case Knight:
            pieceType = SideSoldier;
            break;
        case Lion:
            pieceType = LionHawk;
            break;
        case Falcon:
            pieceType = BishopGeneral;
            break;
        case Eagle:
            pieceType = RookGeneral;
            break;
        default:
            DaiShogiBoard::Promote(x, y, pt);
            break;
        }
        if (pieceType != None)
        {
			_data[x][y]->Type = pieceType;
        }
    }
}

int TenjikuShogiBoard::GeneralRank(PieceType pieceType)
{
	switch (pieceType)
	{
	case GreatGeneral:
		return 3;
	case ViceGeneral:
		return 2;
	case RookGeneral:
	case BishopGeneral:
		return 1;
	default:
		return 0;
	}
}

void TenjikuShogiBoard::CheckJump(const std::optional<Piece>& piece, int x, int y, Direction direction)
{
	bool beforeJump = true;
	while (InBounds(x, y, direction))
	{
		CheckDirectionInc(x, y, direction);
		const std::optional<Piece> target = GetData(x, y);
		if (target == std::nullopt)
		{
			// Empty squares are only reachable before anything has been jumped over.
			if (beforeJump) CheckMove(piece, x, y);
			continue;
		}
		beforeJump = false;
		if (target->Type == King || GeneralRank(target->Type) >= GeneralRank(piece->Type))
		{
			break;
		}
		CheckMove(piece, x, y);
	}
}

void TenjikuShogiBoard::CheckIgui(const std::optional<Piece>& piece, int x, int y)
{
	if (x >= 0 && y >= 0 && x <= _width - 1 && y <= _height - 1)
	{
        if (GetData(x, y) != std::nullopt && GetData(x, y)->Colour != piece->Colour)
		{
			_moves.emplace_back(x, y);
		}
	}
}

bool TenjikuShogiBoard::Move(int oldX, int oldY, int newX, int newY, bool cl)
{
	// Heavenly Tetrach moves
	auto piece = GetData(oldX, oldY);
	if (piece.has_value() && piece->Type == HeavenlyTetrarch && abs(oldX - newX) <= 1 && abs(oldY - newY) <= 1 && (oldX != newX || oldY != newY))
	{
		if (std::ranges::any_of(_moves, [=](std::pair<int, int> t) {return t.first == newX && t.second == newY;}))
		{
			SetData(newX, newY, std::nullopt);
			return true;
		}
	}
	else
	{
		if (piece.has_value() && (!cl || IsMovePossible(newX, newY)))
		{
            auto pieces = GetEnemyPiecesAround(newX, newY, piece->Colour);
            if (std::ranges::any_of(pieces, [this](std::pair<int, int> t)
            {
	            return GetData(t.first, t.second).has_value() && GetData(t.first, t.second)->Type == FireDemon;
            }))
			{
				SetData(oldX, oldY, std::nullopt);
				SetData(newX, newY, std::nullopt);
				return true;
			}
			// Fire Demon moves
            if (piece->Type == FireDemon)
			{
				std::ranges::for_each(pieces, [&](std::pair<int, int> p) {SetData(p.first, p.second, std::nullopt);});
			}
		}
	}
	return DaiShogiBoard::Move(oldX, oldY, newX, newY, cl);
}

// A piece that ends a two-step move next to an enemy Fire Demon is burnt like any other. Returning to its own square is not a move there.
bool TenjikuShogiBoard::DoubleMove(int x1, int y1, int x2, int y2, int x3, int y3)
{
	const std::optional<Piece> piece = GetData(x1, y1);
	if (!DaiShogiBoard::DoubleMove(x1, y1, x2, y2, x3, y3)) return false;
	if (x1 == x3 && y1 == y3) return true;
	const auto pieces = GetEnemyPiecesAround(x3, y3, piece->Colour);
	if (std::ranges::any_of(pieces, [this](std::pair<int, int> t) { return GetData(t.first, t.second)->Type == FireDemon; }))
	{
		SetData(x3, y3, std::nullopt);
	}
	return true;
}

void TenjikuShogiBoard::GetMoves(const std::optional<Piece>& piece, int x, int y)
{
	_moves.clear();
    switch (piece->Type)
	{
	case ViceGeneral:
		CheckJump(piece, x, y, SouthWest);
		CheckJump(piece, x, y, SouthEast);
		CheckJump(piece, x, y, NorthWest);
		CheckJump(piece, x, y, NorthEast);

		GetPossibleMoves(x, y);
		break;
	case FireDemon:
		CheckDirection(piece, x, y, East);
		CheckDirection(piece, x, y, West);
		CheckDirection(piece, x, y, NorthEast);
		CheckDirection(piece, x, y, NorthWest);
		CheckDirection(piece, x, y, SouthEast);
		CheckDirection(piece, x, y, SouthWest);

		GetPossibleMoves(x, y);
		break;
	case HeavenlyTetrarch:
		CheckIgui(piece, x + 1, y + 1);
		CheckIgui(piece, x + 1, y);
		CheckIgui(piece, x + 1, y - 1);
		CheckIgui(piece, x, y + 1);
		CheckIgui(piece, x, y - 1);
		CheckIgui(piece, x - 1, y + 1);
		CheckIgui(piece, x - 1, y);
		CheckIgui(piece, x - 1, y - 1);

		CheckDirection(piece, x + 1, y + 1, NorthEast);
		CheckDirection(piece, x + 1, y - 1, SouthEast);
		CheckDirection(piece, x - 1, y + 1, NorthWest);
		CheckDirection(piece, x - 1, y - 1, SouthWest);

		CheckMove(piece, x + 2, y);
		if (GetData(x + 2, y) == std::nullopt)
		{
			CheckMove(piece, x + 3, y);
		}
		CheckMove(piece, x - 2, y);
		if (GetData(x - 2, y) == std::nullopt)
		{
			CheckMove(piece, x - 3, y);
		}
		break;
	case GreatGeneral:
		CheckJump(piece, x, y, SouthWest);
		CheckJump(piece, x, y, SouthEast);
		CheckJump(piece, x, y, NorthWest);
		CheckJump(piece, x, y, NorthEast);
		CheckJump(piece, x, y, West);
		CheckJump(piece, x, y, East);
		CheckJump(piece, x, y, North);
		CheckJump(piece, x, y, South);
		break;
	case BishopGeneral:
		CheckJump(piece, x, y, SouthWest);
		CheckJump(piece, x, y, SouthEast);
		CheckJump(piece, x, y, NorthWest);
		CheckJump(piece, x, y, NorthEast);
		break;
	case RookGeneral:
		CheckJump(piece, x, y, West);
		CheckJump(piece, x, y, East);
		CheckJump(piece, x, y, North);
		CheckJump(piece, x, y, South);
		break;
	case MultiGeneral:
        if (piece->Colour == Black)
		{
			CheckDirection(piece, x, y, North);
			CheckDirection(piece, x, y, SouthWest);
			CheckDirection(piece, x, y, SouthEast);
		}
		else
		{
			CheckDirection(piece, x, y, South);
			CheckDirection(piece, x, y, NorthWest);
			CheckDirection(piece, x, y, NorthEast);
		}
		break;
	case Dog:
        if (piece->Colour == Black)
		{
			CheckMove(piece, x, y + 1);
			CheckMove(piece, x - 1, y - 1);
			CheckMove(piece, x + 1, y - 1);
		}
		else
		{
			CheckMove(piece, x, y - 1);
			CheckMove(piece, x - 1, y + 1);
			CheckMove(piece, x + 1, y + 1);
		}
		break;
	case SideSoldier:
		CheckDirection(piece, x, y, West);
		CheckDirection(piece, x, y, East);
        if (piece->Colour == Black)
		{
			CheckMove(piece, x, y - 1);
			CheckDirection(piece, x, y, North, 2);
		}
		else
		{
			CheckMove(piece, x, y + 1);
			CheckDirection(piece, x, y, South, 2);
		}
		break;
	case VerticalSoldier:
		CheckDirection(piece, x, y, East, 2);
		CheckDirection(piece, x, y, West, 2);
        if (piece->Colour == Black)
		{
			CheckDirection(piece, x, y, North);
			CheckMove(piece, x, y - 1);
		}
		else
		{
			CheckDirection(piece, x, y, South);
			CheckMove(piece, x, y + 1);
		}
		break;
	case ChariotSoldier:
		CheckDirection(piece, x, y, SouthWest);
		CheckDirection(piece, x, y, SouthEast);
		CheckDirection(piece, x, y, NorthWest);
		CheckDirection(piece, x, y, NorthEast);
		CheckDirection(piece, x, y, South);
		CheckDirection(piece, x, y, North);
		CheckDirection(piece, x, y, East, 2);
		CheckDirection(piece, x, y, West, 2);
		break;
	case LionHawk:
		CheckMove(piece, x + 1, y + 1);
		CheckMove(piece, x + 1, y);
		CheckMove(piece, x + 1, y - 1);
		CheckMove(piece, x, y + 1);
		CheckMove(piece, x, y - 1);
		CheckMove(piece, x - 1, y + 1);
		CheckMove(piece, x - 1, y);
		CheckMove(piece, x - 1, y - 1);

		CheckNullMove(x, y);

		CheckMove(piece, x + 2, y + 2);
		CheckMove(piece, x + 2, y + 1);
		CheckMove(piece, x + 2, y);
		CheckMove(piece, x + 2, y - 1);
		CheckMove(piece, x + 2, y - 2);
		CheckMove(piece, x + 1, y + 2);
		CheckMove(piece, x, y + 2);
		CheckMove(piece, x - 1, y + 2);

		CheckMove(piece, x - 1, y - 2);
		CheckMove(piece, x, y - 2);
		CheckMove(piece, x + 1, y - 2);
		CheckMove(piece, x - 2, y + 2);
		CheckMove(piece, x - 2, y + 1);
		CheckMove(piece, x - 2, y);
		CheckMove(piece, x - 2, y - 1);
		CheckMove(piece, x - 2, y - 2);

		CheckDirection(piece, x, y, SouthWest);
		CheckDirection(piece, x, y, SouthEast);
		CheckDirection(piece, x, y, NorthWest);
		CheckDirection(piece, x, y, NorthEast);
		break;
	case FreeEagle:
		CheckMove(piece, x + 1, y + 1);
		CheckMove(piece, x + 1, y - 1);
		CheckMove(piece, x - 1, y + 1);
		CheckMove(piece, x - 1, y - 1);

		CheckMove(piece, x + 2, y);
		CheckMove(piece, x, y + 2);
		CheckMove(piece, x, y - 2);
		CheckMove(piece, x - 2, y);

		CheckDirection(piece, x, y, West);
		CheckDirection(piece, x, y, East);
		CheckDirection(piece, x, y, North);
		CheckDirection(piece, x, y, South);

		CheckDirection(piece, x, y, SouthWest);
		CheckDirection(piece, x, y, SouthEast);
		CheckDirection(piece, x, y, NorthWest);
		CheckDirection(piece, x, y, NorthEast);
		break;
	default:
		DaiShogiBoard::GetMoves(piece, x, y);
		break;
	}
}

void TenjikuShogiBoard::GetPossibleMoves(int x, int y)
{
	constexpr int BOARD_SIZE = 7;
	constexpr int MAX_MOVES = 3;
	char board[BOARD_SIZE][BOARD_SIZE];
	for (int i = -MAX_MOVES; i <= MAX_MOVES; i++)
	{
		for (int j = -MAX_MOVES; j <= MAX_MOVES; j++)
		{
			if (x + i < 0 || x + i > _width - 1 || y + j < 0 || y + j > _height - 1)
			{
				board[i + MAX_MOVES][j + MAX_MOVES] = 'W';
			}
            else if (GetData(x + i, y + j) != std::nullopt && GetData(x + i, y + j)->Colour != GetData(x, y)->Colour)
			{
				board[i + MAX_MOVES][j + MAX_MOVES] = 'W';
			}
            else if (GetData(x + i, y + j) != std::nullopt && GetData(x + i, y + j)->Colour == GetData(x, y)->Colour)
			{
				board[i + MAX_MOVES][j + MAX_MOVES] = 'B';
			}
			else
			{
				board[i + MAX_MOVES][j + MAX_MOVES] = '.';
			}
		}
	}

	// Initial position.
	constexpr int startR = MAX_MOVES;
	constexpr int startC = MAX_MOVES;

	// Directions: 8 neighbors (vertical, horizontal, diagonal).
	static const std::vector<std::pair<int, int>> directions =
	{
		{-1,  0}, {1,  0},  // up, down
		{0, -1},  {0,  1},  // left, right
		{-1, -1}, {-1,  1}, // diag up-left, up-right
		{ 1, -1}, { 1,  1}  // diag down-left, down-right
	};

	// We will do a BFS.
	// visited[r][c][stepsUsed] = true if that state has been visited.
	bool visited[BOARD_SIZE][BOARD_SIZE][4];
	for (auto& r : visited)
	{
		for (auto& c : r)
		{
			for (bool& s : c)
			{
				s = false;
			}
		}
	}

	// A queue for BFS states (r, c, stepsUsed so far).
	std::queue<State> q;
	// Start from the initial position with 0 steps used.
	q.push({.r = startR, .c = startC, .steps = 0 });
	visited[startR][startC][0] = true;

	// We'll keep track of all reachable squares in a set to avoid duplicates.
	std::set<std::pair<int, int>> reachablePositions;
	reachablePositions.insert({ startR, startC });

	while (!q.empty())
	{
		const State st = q.front();
		q.pop();

		const int r = st.r;
		const int c = st.c;
		const int s = st.steps; // steps used so far

		// If we've already used all steps, we can't move further.
		if (s == MAX_MOVES)
		{
			continue;
		}

		// Try all 8 directions for the next step.
		for (auto& dir : directions)
		{
			int rr = r + dir.first;
			int cc = c + dir.second;

			// Check boundaries
			if (rr < 0 || rr >= BOARD_SIZE || cc < 0 || cc >= BOARD_SIZE)
			{
				continue;
			}

			// Check if black flag => cannot pass at all.
			if (board[rr][cc] == 'B')
			{
				continue;
			}

			// We can move onto white or empty squares if not visited with steps+1
			if (!visited[rr][cc][s + 1])
			{
				visited[rr][cc][s + 1] = true;
				reachablePositions.insert({ rr, cc });

				// If it's a white flag, we can land but not continue from there.
				if (board[rr][cc] == 'W')
				{
					// Do not add it back to queue for further steps.
					// Because we cannot pass through a white flag.
				}
				else
				{
					// It's empty: we can continue from there if we haven't used up all the steps.
					q.push({.r = rr, .c = cc, .steps = s + 1 });
				}
			}
		}
	}

	for (const auto& reachablePosition : reachablePositions)
	{
		_moves.emplace_back(x + reachablePosition.first - MAX_MOVES, y + reachablePosition.second - MAX_MOVES);
	}
}
