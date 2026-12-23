#include "ChessBoard.h"

ChessBoard::ChessBoard()
{
	_width = 8;
	_height = 8;
	ChessBoard::Initialize();
}

ChessBoard::~ChessBoard()
{
}

Board* ChessBoard::Clone()
{
	ChessBoard *cb = new ChessBoard();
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

void ChessBoard::Initialize()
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

void ChessBoard::Promote(int x, int y, PieceType pt)
{
    if (GetData(x, y) != std::nullopt)
    {
		_data[x][y]->Type = pt;
    }
}

std::string ChessBoard::GetCastling() const
{
	std::string str;
	if (_wkc) str += "K";
	if (_wqc) str += "Q";
	if (_bkc) str += "k";
	if (_bqc) str += "q";
	if (str.empty()) str += "-";
	return str;
}

std::string ChessBoard::GetEnPassant()
{
	return _ep;
}

void ChessBoard::SetCastling(const std::string& val)
{
	_wkc = false;
	_wqc = false;
	_bkc = false;
	_bqc = false;
	for (const char index : val)
	{
		if (index == 'K') _wkc = true;
		if (index == 'Q') _wqc = true;
		if (index == 'k') _bkc = true;
		if (index == 'q') _bqc = true;
	}
}

void ChessBoard::SetEnPassant(std::string val)
{
	_ep = std::move(val);
}

void ChessBoard::GetEnPassantMoves(Piece piece, int x, int y)
{
	if (_height == 12)
	{
		if (piece.Colour == Black)
		{
			const int letter = _ep[0] - 97;
			const int number = _ep[1] - 48;
			if (abs(x - letter) == 1 && y == (y == 7 ? number + 2 : number))
			{
				CheckMove(piece, letter, y == 7 ? number + 3 : number + 1);
			}
		}
		else
		{
			const int letter = _ep[0] - 97;
			const int number = _ep[1] - 48;
			if (abs(x - letter) == 1 && y == _height - number)
			{
				CheckMove(piece, letter, _height - number - 1);
			}
		}
	}
	else
	{
		if (piece.Colour == Black)
		{
			const int letter = _ep[0] - 97;
			const int number = _ep[1] - 48;
			if (abs(x - letter) == 1 && y == number + 1)
			{
				CheckMove(piece, letter, number + 2);
			}
		}
		else
		{
			const int letter = _ep[0] - 97;
			const int number = _ep[1] - 48;
			if (abs(x - letter) == 1 && y == _height - number + 1)
			{
				CheckMove(piece, letter, _height - number);
			}
		}
	}
}

bool ChessBoard::EnemyPawnsAround(int x, int y) const
{
	const std::optional<Piece> fp = x > 0 ? GetData(x - 1, y) : std::nullopt;
	const std::optional<Piece> sp = x < _width - 1 ? GetData(x + 1, y) : std::nullopt;
	const PieceColour pieceColour = y == 3 ? White : Black;
    const bool fpa = (fp != std::nullopt) && (fp->Type == Pawn) && (fp->Colour == pieceColour);
    const bool spa = (sp != std::nullopt) && (sp->Type == Pawn) && (sp->Colour == pieceColour);
	return fpa || spa;
}

void ChessBoard::GetAmazonMoves(const std::optional<Piece>& piece, int x, int y)
{
	ChessBoard::GetMoves(Piece(Queen, piece->Colour), x, y);
	CheckMove(piece, x + 1, y + 2);
	CheckMove(piece, x - 1, y + 2);
	CheckMove(piece, x + 2, y + 1);
	CheckMove(piece, x + 2, y - 1);
	CheckMove(piece, x - 2, y + 1);
	CheckMove(piece, x - 2, y - 1);
	CheckMove(piece, x + 1, y - 2);
	CheckMove(piece, x - 1, y - 2);
}

void ChessBoard::GetMoves(const std::optional<Piece>& piece, int x, int y)
{
	_moves.clear();
    switch (piece->Type)
	{
	case King:
		CheckMove(piece, x + 1, y + 1);
		CheckMove(piece, x + 1, y);
		CheckMove(piece, x + 1, y - 1);
		CheckMove(piece, x, y + 1);
		CheckMove(piece, x, y - 1);
		CheckMove(piece, x - 1, y + 1);
		CheckMove(piece, x - 1, y);
		CheckMove(piece, x - 1, y - 1);
		// Check castling
        if (!piece->HasMoved)
		{
			if (GetData(0, y) != std::nullopt)
			{
                const std::optional<Piece> cp = GetData(0, y);
                if (!cp->HasMoved && cp->Type == Rook && GetData(1, y) == std::nullopt && GetData(2, y) == std::nullopt && GetData(3, y) == std::nullopt)
				{
                    if ((piece->Colour == White && _wqc == true) || (piece->Colour == Black && _bqc == true))
					{
						_moves.emplace_back(0, y);
					}
				}
			}
            if (GetData(_width - 1, y) != std::nullopt)
			{
                const std::optional<Piece> cp = GetData(_width - 1, y);
                if (!cp->HasMoved && cp->Type == Rook && GetData(5, y) == std::nullopt && GetData(6, y) == std::nullopt)
				{
                    if ((piece->Colour == White && _wkc == true) || (piece->Colour == Black && _bkc == true))
					{
                        _moves.emplace_back(_width - 1, y);
					}
				}
			}
		}
		break;
	case Queen:
		CheckDirection(piece, x, y, North);
		CheckDirection(piece, x, y, NorthEast);
		CheckDirection(piece, x, y, East);
		CheckDirection(piece, x, y, SouthEast);
		CheckDirection(piece, x, y, South);
		CheckDirection(piece, x, y, SouthWest);
		CheckDirection(piece, x, y, West);
		CheckDirection(piece, x, y, NorthWest);
		break;
	case Bishop:
		CheckDirection(piece, x, y, NorthEast);
		CheckDirection(piece, x, y, SouthEast);
		CheckDirection(piece, x, y, SouthWest);
		CheckDirection(piece, x, y, NorthWest);
		break;
	case Pawn:
        if (piece->Colour == Black)
		{
			if (y == 1 && GetData(x, y + 1) == std::nullopt && GetData(x, y + 2) == std::nullopt)
			{
				CheckMove(piece, x, y + 2);
			}
			if (y + 1 < _height && GetData(x, y + 1) == std::nullopt)
			{
				CheckMove(piece, x, y + 1);
			}
			if (y + 1 < _height && x + 1 < _width && GetData(x + 1, y + 1) != std::nullopt)
			{
				CheckMove(piece, x + 1, y + 1);
			}
			if (y + 1 < _height && x - 1 >= 0 && GetData(x - 1, y + 1) != std::nullopt)
			{
				CheckMove(piece, x - 1, y + 1);
			}
			// En passant
			if (_ep != "-")
			{
				GetEnPassantMoves(piece.value(), x, y);
			}
		}
		else
		{
            if (y == _height - 2 && GetData(x, y - 1) == std::nullopt && GetData(x, y - 2) == std::nullopt)
			{
				CheckMove(piece, x, y - 2);
			}
			if (y - 1 >= 0 && GetData(x, y - 1) == std::nullopt)
			{
				CheckMove(piece, x, y - 1);
			}
			if (y - 1 >= 0 && x + 1 < _width && GetData(x + 1, y - 1) != std::nullopt)
			{
				CheckMove(piece, x + 1, y - 1);
			}
			if (y - 1 >= 0 && x - 1 >= 0 && GetData(x - 1, y - 1) != std::nullopt)
			{
				CheckMove(piece, x - 1, y - 1);
			}
			// En passant
			if (_ep != "-")
			{
				GetEnPassantMoves(piece.value(), x, y);
			}
		}
		break;
	default:
		ShatranjBoard::GetMoves(piece, x, y);
		break;
	}
}

bool ChessBoard::Move(int oldX, int oldY, int newX, int newY, bool cl)
{
    const PieceType pieceType = GetData(oldX, oldY)->Type;
    const PieceColour pieceColour = GetData(oldX, oldY)->Colour;
    const PieceType destPieceType = GetData(newX, newY) != std::nullopt ? GetData(newX, newY)->Type : None;
	const bool result = Board::Move(oldX, oldY, newX, newY, cl);
    if (result && GetData(newX, newY) != std::nullopt)
	{
		_data[newX][newY]->HasMoved = true;
		// Castling
		if (pieceType == Rook)
		{
			if (oldX == 0 && oldY == _height - 1)
			{
				_wqc = false;
			}
			else if (oldX == _width - 1 && oldY == _height - 1)
			{
				_wkc = false;
			}
			else if (oldX == 0 && oldY == 0)
			{
				_bqc = false;
			}
			else if (oldX == _width - 1 && oldY == 0)
			{
				_bkc = false;
			}
		}
		else if (pieceType == King)
		{
			if (pieceColour == White)
			{
				_wqc = false;
				_wkc = false;
			}
			else
			{
				_bqc = false;
				_bkc = false;
			}
		}
		if (destPieceType == Rook)
		{
			if (newX == 0 && newY == _height - 1)
			{
				_wqc = false;
			}
			else if (newX == _width - 1 && newY == _height - 1)
			{
				_wkc = false;
			}
			else if (newX == 0 && newY == 0)
			{
				_bqc = false;
			}
			else if (newX == _width - 1 && newY == 0)
			{
				_bkc = false;
			}
		}
		// En passant
		if (pieceType == Pawn && abs(oldY - newY) == 2 && EnemyPawnsAround(newX, newY))
		{
			_ep = "";
			const char letter = newX + 97;
			_ep.push_back(letter);
            _ep.append(oldY == 1 ? "6" : "3");
		}
		else if (pieceType == Pawn && _ep != "-")
		{
			const char letter = newX + 97;
			if (_height == 12)
			{
				const int number = _ep[1] - 48;
				if (letter == _ep[0] && ((pieceColour == White && newY == _height - number - 1) || (pieceColour == Black && newY == (newY == 7 ? number + 1 : number + 3))))
				{
					const std::optional<Piece> p = pieceColour == White ? GetData(newX, _height - number) : GetData(newX, newY == 7 ? number : number + 2);
					if (p != std::nullopt && p->Type == Pawn && p->Colour != pieceColour)
					{
						if (pieceColour == White)
						{
							SetData(newX, _height - number, std::nullopt);
						}
						else
						{
							SetData(newX, newY == 7 ? number : number + 2, std::nullopt);
						}
					}
				}
			}
			else
			{
				const int number = pieceColour == Black && _height == 9 ? _ep[1] - 47 : _ep[1] - 48;
				if (letter == _ep[0] && ((pieceColour == White && newY == _height - number) || (pieceColour == Black && newY == number + 2)))
				{
					const std::optional<Piece> p = pieceColour == White ? GetData(newX, _height - number + 1) : GetData(newX, number + 1);
					if (p != std::nullopt && p->Type == Pawn && p->Colour != pieceColour)
					{
						if (pieceColour == White)
						{
							SetData(newX, _height - number + 1, std::nullopt);
						}
						else
						{
							SetData(newX, number + 1, std::nullopt);
						}
					}
				}
			}
			_ep = "-";
		}
		else
		{
			_ep = "-";
		}
		if (pieceType == Pawn || destPieceType != None)
		{
			_halfMoveCount = 0;
		}
		else
		{
			_halfMoveCount++;
		}
	}
	return result;
}

int ChessBoard::HalfMoveCount() const
{
	return _halfMoveCount;
}

void ChessBoard::SetHalfMoveCount(int halfMoveCount)
{
	_halfMoveCount = halfMoveCount;
}

void ChessBoard::WriteCastling(const std::string& moveStr, PieceColour pieceColour)
{
	if (pieceColour == White)
	{
		_wkc = false;
		_wqc = false;
	}
	else
	{
		_bkc = false;
		_bqc = false;
	}
	if (_moveCount % 2 == 0)
	{
		 _pgn += std::to_string((_moveCount / 2) + 1) + ". "; // Add move number for white
	}
	_pgn += moveStr;
	_pgn += " ";
	_moveCount++;
}
