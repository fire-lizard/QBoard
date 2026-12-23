#include "vboard.h"
#include <map>

VBoard::VBoard(QWidget *parent) : QWidget(parent)
{
	setAttribute(Qt::WA_Hover, true);
	if (parent != nullptr)
	{
		_hands[0] = new HandPanel(this, Black, parent);
		_hands[1] = new HandPanel(this, White, parent);
		_hands[0]->hide();
		_hands[1]->hide();
	}
    SetGameVariant(_gameVariant);
}

VBoard::~VBoard()
{
	delete _hands[0];
	delete _hands[1];
	delete _board;
}

void VBoard::paintEvent(QPaintEvent *)
{
	QPainter painter(this);
	painter.setRenderHint(QPainter::SmoothPixmapTransform);
	painter.setPen(_editorMode ? Qt::magenta : Qt::black);
	painter.setBrush(Qt::NoBrush);

	const QSize s = this->size();
	const int w = s.width() / _board->GetWidth();
	const int h = s.height() / _board->GetHeight();
	if (!_editorMode) UpdateKingStatus();
	const QBrush* kingBrush = _editorMode ? nullptr : _kingBrush;
	for (int i = 0; i < _board->GetWidth(); i++)
	{
		for (int j = 0; j < _board->GetHeight(); j++)
		{
			QRect rect(i * w, j * h, w, h);
			if (std::ranges::find(_tcMoves, std::pair(i, j)) != std::end(_tcMoves) ||
				_lionFirstMove.first == i && _lionFirstMove.second == j || _lionSecondMove.first == i && _lionSecondMove.second == j ||
				_firstShoot.first == i && _firstShoot.second == j)
			{
				painter.setBrush(_thunderclapMoveColor);
                painter.setPen(Qt::NoPen);
                painter.drawEllipse(rect);
                painter.setPen(_editorMode ? Qt::magenta : Qt::black);
				painter.setBrush(Qt::NoBrush);
			}
            else if (_gameVariant == OmegaChess &&
                    (j == 0 && i >= 1 && i <= _board->GetWidth() - 2 ||
                     j == _board->GetHeight() - 1 && i >= 1 && i <= _board->GetWidth() - 2 ||
                     i == 0 && j >= 1 && j <= _board->GetHeight() - 2 ||
                     i == _board->GetWidth() - 1 && j >= 1 && j <= _board->GetHeight() - 2))
            {
                painter.setBrush(Qt::black);
                painter.drawRect(rect);
                painter.setBrush(Qt::NoBrush);
            }
            else if (PossibleMove(i, j) && _highlightMoves)
			{
                if (_currentPiece != std::nullopt && std::ranges::find(lionPieces, _currentPiece->Type) != std::end(lionPieces))
				{
					// Lion move highlighting
					if (_gameVariant == KoShogi && !_lionMovedOnce && EngineOutputHandler::IsLionMove(_currentPiece, _oldX, _oldY, i, j))
					{
						const bool lcond1 = (abs(_oldX - i) == 2 || abs(_oldY - j) == 2) &&
                            (_currentPiece->Type == Lion || _currentPiece->Type == WingedTiger ||
                                _currentPiece->Type == FlyingHawk || _currentPiece->Type == RisingDragon);
                        const bool lcond2 = abs(_oldX - i) == 1 && abs(_oldY - j) == 1 && _currentPiece->Type == FlyingHawk;
						const bool lcond3 = (abs(_oldX - i) == 4 || abs(_oldY - j) == 4) &&
                            (_currentPiece->Type == KnightCaptain || _currentPiece->Type == ExtensiveFog || _currentPiece->Type == HolyLight);
                        const bool lcond4 = abs(_oldX - i) + abs(_oldY - j) > 2 && _currentPiece->Type == DoubleKylin;
						const bool lcond5 = (abs(_oldX - i) > 2 || abs(_oldY - j) > 2 ||
							abs(_oldX - i) + abs(_oldY - j) > 1 && abs(_oldX - i) != abs(_oldY - j) ||
                            abs(_oldX - i) == 1 && abs(_oldY - j) == 1) && _currentPiece->Type == DoublePhoenix;
						const bool lcond6 = !(abs(_oldX - i) == 2 && abs(_oldY - j) == 1 || abs(_oldX - i) == 1 && abs(_oldY - j) == 2) &&
                            _currentPiece->Type == WingedHorse;
						const bool lcond7 = _tcMoves.empty() && (abs(_oldX - i) > 1 || abs(_oldY - j) > 1) &&
                            _currentPiece->Type == Thunderclap;
						const bool lcond8 = !_tcMoves.empty() && 
							(abs(_tcMoves[_tcMoves.size() - 1].first - i) > 1 || abs(_tcMoves[_tcMoves.size() - 1].second - j) > 1) &&
                            _currentPiece->Type == Thunderclap;
						if (lcond1 || lcond2 || lcond3 || lcond4 || lcond5 || lcond6 || lcond7 || lcond8)
						{
							painter.setBrush(Qt::NoBrush);
                            painter.setPen(Qt::NoPen);
                            painter.drawEllipse(rect);
                            painter.setPen(_editorMode ? Qt::magenta : Qt::black);
                            painter.setBrush(Qt::NoBrush);
						}
						else if (_board->GetData(i, j) != std::nullopt)
						{
							painter.setBrush(_shogiRelayCaptureColor);
                            painter.setPen(Qt::NoPen);
                            painter.drawEllipse(rect);
                            painter.setPen(_editorMode ? Qt::magenta : Qt::black);
                            painter.setBrush(Qt::NoBrush);
						}
						else if (_board->GetData(i, j) == std::nullopt)
						{
							painter.setBrush(_shogiRelayMoveColor);
                            painter.setPen(Qt::NoPen);
                            painter.drawEllipse(rect);
                            painter.setPen(_editorMode ? Qt::magenta : Qt::black);
                            painter.setBrush(Qt::NoBrush);
						}
					}
                    else if (_gameVariant != ToriShogi && _gameVariant != GrandeAcedrex && _gameVariant != MusketeerChess &&
                             EngineOutputHandler::IsLionMove(_currentPiece, _oldX, _oldY, i, j))
					{
						if (_board->GetData(i, j) != std::nullopt)
						{
							if (i == _oldX && j == _oldY)
							{
								painter.setBrush(_nullMoveColor);
							}
							else
							{
								painter.setBrush(_shogiRelayCaptureColor);
							}
                            if (_gameVariant != KoShogi)
                            {
                                painter.drawRect(rect);
                            }
                            else
                            {
                                painter.setPen(Qt::NoPen);
                                painter.drawEllipse(rect);
                                painter.setPen(_editorMode ? Qt::magenta : Qt::black);
                            }
                            painter.setBrush(Qt::NoBrush);
						}
						else if (_board->GetData(i, j) == std::nullopt)
						{
							painter.setBrush(_shogiRelayMoveColor);
                            if (_gameVariant != KoShogi)
                            {
                                painter.drawRect(rect);
                            }
                            else
                            {
                                painter.setPen(Qt::NoPen);
                                painter.drawEllipse(rect);
                                painter.setPen(_editorMode ? Qt::magenta : Qt::black);
                            }
                            painter.setBrush(Qt::NoBrush);
						}
					}
					else if (i == _oldX && j == _oldY)
					{
						if (_board->GetData(i, j) != std::nullopt)
						{
							painter.setBrush(_nullMoveColor);
                            if (_gameVariant != KoShogi)
                            {
                                painter.drawRect(rect);
                            }
                            else
                            {
                                painter.setPen(Qt::NoPen);
                                painter.drawEllipse(rect);
                                painter.setPen(_editorMode ? Qt::magenta : Qt::black);
                            }
                            painter.setBrush(Qt::NoBrush);
						}
						else if (_board->GetData(i, j) == std::nullopt)
						{
							painter.setBrush(_moveColor);
                            if (_gameVariant != KoShogi)
                            {
                                painter.drawRect(rect);
                            }
                            else
                            {
                                painter.setPen(Qt::NoPen);
                                painter.drawEllipse(rect);
                                painter.setPen(_editorMode ? Qt::magenta : Qt::black);
                            }
                            painter.setBrush(Qt::NoBrush);
						}
					}
					else
					{
						if (_board->GetData(i, j) != std::nullopt)
						{
							painter.setBrush(_captureColor);
                            if (_gameVariant != KoShogi)
                            {
                                painter.drawRect(rect);
                            }
                            else
                            {
                                painter.setPen(Qt::NoPen);
                                painter.drawEllipse(rect);
                                painter.setPen(_editorMode ? Qt::magenta : Qt::black);
                            }
                            painter.setBrush(Qt::NoBrush);
						}
						else if (_board->GetData(i, j) == std::nullopt)
						{
							painter.setBrush(_moveColor);
                            if (_gameVariant != KoShogi)
                            {
                                painter.drawRect(rect);
                            }
                            else
                            {
                                painter.setPen(Qt::NoPen);
                                painter.drawEllipse(rect);
                                painter.setPen(_editorMode ? Qt::magenta : Qt::black);
                            }
                            painter.setBrush(Qt::NoBrush);
						}
					}
				}
                else if (_currentPiece != std::nullopt && _currentPiece->Type == HeavenlyTetrarch &&
					abs(_oldX - i) + abs(_oldY - j) >= 1 && abs(_oldX - i) + abs(_oldY - j) <= 2)
				{
					if (_board->GetData(i, j) != std::nullopt)
					{
						painter.setBrush(_heavenlyTetrarchMoveColor);
						painter.drawRect(rect);
						painter.setBrush(Qt::NoBrush);
					}
				}
				else if (_board->GetData(i, j) != std::nullopt)
				{
                    if (_board->GetData(i, j)->Colour != _currentPlayer)
					{
						painter.setBrush(_captureColor);
					}
					else
					{
						painter.setBrush(_castlingColor);
					}
                    if (_gameVariant != KoShogi && _gameVariant != Xiangqi && _gameVariant != Janggi)
                    {
                        painter.drawRect(rect);
                    }
                    else
                    {
                        painter.setPen(Qt::NoPen);
                        painter.drawEllipse(rect);
                        painter.setPen(_editorMode ? Qt::magenta : Qt::black);
                    }
                    painter.setBrush(Qt::NoBrush);
				}
				else if (_board->GetData(i, j) == std::nullopt)
				{
					// Ultima captures from a distance, so its empty squares can be captures too
					const bool captures = _gameVariant == UltimaChess &&
						!dynamic_cast<UltimaChessBoard*>(_board)->Victims(_oldX, _oldY, i, j).empty();
					painter.setBrush(captures ? _captureColor : _moveColor);
                    if (_gameVariant != KoShogi && _gameVariant != Xiangqi && _gameVariant != Janggi)
                    {
                        painter.drawRect(rect);
                    }
                    else
                    {
                        painter.setPen(Qt::NoPen);
                        painter.drawEllipse(rect);
                        painter.setPen(_editorMode ? Qt::magenta : Qt::black);
                    }
                    painter.setBrush(Qt::NoBrush);
				}
			}
			else if (std::ranges::any_of(_shoots, [=](std::pair<int, int> t) {return t.first == i && t.second == j;}) && _highlightShoots)
			{
				painter.setBrush(_shootingColor);
                painter.setPen(Qt::NoPen);
                painter.drawEllipse(rect);
                painter.setPen(_editorMode ? Qt::magenta : Qt::black);
                painter.setBrush(Qt::NoBrush);
			}
			else if (std::ranges::any_of(_attackers, [=](std::pair<int, int> t) {return t.first == i && t.second == j;}) && _highlightAttackers)
			{
				painter.setBrush(_attackerColor);
                if (_gameVariant != KoShogi)
                {
                    painter.drawRect(rect);
                }
                else
                {
                    painter.setPen(Qt::NoPen);
                    painter.drawEllipse(rect);
                    painter.setPen(_editorMode ? Qt::magenta : Qt::black);
                }
                painter.setBrush(Qt::NoBrush);
			}
			else if (std::ranges::any_of(_defenders, [=](std::pair<int, int> t) {return t.first == i && t.second == j;}) && _highlightDefenders)
			{
				painter.setBrush(_defenderColor);
                if (_gameVariant != KoShogi)
                {
                    painter.drawRect(rect);
                }
                else
                {
                    painter.setPen(Qt::NoPen);
                    painter.drawEllipse(rect);
                    painter.setPen(_editorMode ? Qt::magenta : Qt::black);
                }
                painter.setBrush(Qt::NoBrush);
			}
			// En Passant square highlighting
            else if (std::ranges::find(chessVariants, _gameVariant) != std::end(chessVariants) &&
					 dynamic_cast<ChessBoard*>(_board)->GetEnPassant() != "-" && dynamic_cast<ChessBoard*>(_board)->GetEnPassant()[0] - 97 == i &&
					 EngineOutputHandler::GetEnPassantRank(_gameVariant, _currentPlayer, dynamic_cast<ChessBoard*>(_board)->GetEnPassant()[1]) == j)
			{
				painter.setBrush(_enPasantColor);
				painter.drawRect(rect);
				painter.setBrush(Qt::NoBrush);
			}
			// Frozen pieces highlighting
			else if (_gameVariant == KoShogi && _board->GetData(i, j) != std::nullopt && !_board->GetData(i, j)->CanMove)
			{
				painter.setBrush(_frozenColor);
				painter.drawEllipse(rect);
				painter.setBrush(Qt::NoBrush);
			}
			// King in check, checkmate or stalemate
			else if (kingBrush != nullptr && i == _kingSquare.first && j == _kingSquare.second)
			{
				painter.setBrush(*kingBrush);
				if (_gameVariant != Xiangqi && _gameVariant != Janggi)
				{
					painter.drawRect(rect);
				}
				else
				{
					painter.setPen(Qt::NoPen);
					painter.drawEllipse(rect);
					painter.setPen(Qt::black);
				}
				painter.setBrush(Qt::NoBrush);
			}
			else
			{
                if (std::ranges::find(chessVariants, _gameVariant) != std::end(chessVariants) || _gameVariant == CourierChess ||
					_gameVariant == GrandeAcedrex || _gameVariant == Shatranj || _gameVariant == Makruk || _gameVariant == Shatar ||
					_gameVariant == Sittuyin)
				{
					if ((i + j) % 2 != 0)
						painter.setBrush(_darkSquareColor);
					else
						painter.setBrush(_lightSquareColor);
				}
				if (_gameVariant == MusketeerChess)
				{
					if (j == 0 || j == _board->GetHeight() - 1)
						painter.setBrush(_musketeerBackRankColor);
				}
				if (_gameVariant != KoShogi && _gameVariant != Xiangqi && _gameVariant != Janggi)
                {
                    painter.drawRect(rect);
                }
				painter.setBrush(Qt::NoBrush);
			}
		}
	}
    if (_gameVariant == KoShogi || _gameVariant == Xiangqi || _gameVariant == Janggi)
    {
        for (int i = 0; i < _board->GetWidth() - 1; i++)
        {
            for (int j = 0; j < _board->GetHeight() - 1; j++)
            {
                if (_gameVariant == KoShogi || _gameVariant == Janggi || j != 4)
                {
					painter.drawRect(i * w + w / 2, j * h + h / 2, w, h);
                }
                if (_gameVariant == KoShogi && (i == 3 || i == 9 || i == 15) && (j == 3 || j == 9 || j == 15))
                {
                    painter.setBrush(Qt::black);
                    painter.drawEllipse(i * w + w / 2 - 5, j * h + h / 2 - 5, 10, 10);
                    painter.setBrush(Qt::NoBrush);
                }
                else if (_gameVariant == Xiangqi && (i == 3 && j == 0 || i == 4 && j == 1 || i == 3 && j == 7 || i == 4 && j == 8))
                {
                    painter.setBrush(Qt::black);
                    painter.drawLine(i * w + w / 2, j * h + h / 2, (i + 1) * w + w / 2, (j + 1) * h + h / 2);
                    painter.setBrush(Qt::NoBrush);
                }
                else if (_gameVariant == Xiangqi && (i == 4 && j == 0 || i == 3 && j == 1 || i == 4 && j == 7 || i == 3 && j == 8))
                {
                    painter.setBrush(Qt::black);
                    painter.drawLine((i + 1) * w + w / 2, j * h + h / 2, i * w + w / 2, (j + 1) * h + h / 2);
                    painter.setBrush(Qt::NoBrush);
                }
            }
        }
    }
    for (int i = 0; i < _board->GetWidth(); i++)
	{
		for (int j = 0; j < _board->GetHeight(); j++)
		{
			std::optional<Piece> p = _board->GetData(i, j);
			if (p != std::nullopt)
			{
                GraphicsManager::DrawPiece(painter, p.value(), _gameVariant, _pieceStyle, w, h, i, j);
			}
		}
	}
	if (_highlightLastMoves)
	{
		DrawLastMove(painter, w, h);
	}
	for (HandPanel* hand : _hands)
	{
		if (hand != nullptr) hand->update();
	}
}

void HandPanel::paintEvent(QPaintEvent*)
{
	_vboard->PaintHand(this, _colour);
}

void HandPanel::mousePressEvent(QMouseEvent* event)
{
	_vboard->HandClick(this, _colour, event);
}

// The variants whose captured pieces come back as drops (Sittuyin's are its set-up pieces).
bool VBoard::HasHandPanel() const
{
	static constexpr GameVariant variants[] = { MicroShogi, KyotoShogi, Shogi, MiniShogi, JudkinShogi, WhaleShogi, ToriShogi,
		EuroShogi, YariShogi, CrazyWa, Sittuyin, CrazyHouse };
	return std::ranges::find(variants, _gameVariant) != std::end(variants);
}

bool VBoard::CanUseHand() const
{
	return HasHandPanel() && !_editorMode && !_previewing && !(_comm != nullptr && _comm->is_connected_remotely() && _waitForOtherPlayer) &&
		!(_blackEngine != nullptr && _blackEngine->IsActive() && _currentPlayer == Black) &&
		!(_whiteEngine != nullptr && _whiteEngine->IsActive() && _currentPlayer == White);
}

// Whether the picked-up piece can still be dropped; a stale one (a rollback, a new variant) is let go.
bool VBoard::CheckHandPiece()
{
	if (_handPiece == std::nullopt) return false;
	if (_handPiece->Colour == _currentPlayer && CanUseHand())
	{
		const auto tiles = HandTiles(_currentPlayer);
		if (std::ranges::any_of(tiles, [this](const auto& t) { return t.first == _handPiece->Type; })) return true;
	}
	_handPiece.reset();
	repaint();
	return false;
}

// Whether `colour`'s king is attacked on `board` - a scratch copy, since GetAllMoves
// overwrites the board's own move list. Same test CalculateCheck uses to filter moves.
bool VBoard::KingAttacked(Board* board, PieceColour colour) const
{
	const auto [kx, ky] = board->GetPieceLocation(King, colour);
	if (kx < 0) return false;
	if (_gameVariant == Xiangqi && dynamic_cast<XiangqiBoard*>(board)->AreTwoKingsLookingOnEachOther()) return true;
	if (_gameVariant == AtomicChess && !board->HasPiece(King, colour == White ? Black : White)) return false; // it blew up: won
	return board->IsSquareUnderAttack(kx, ky, colour);
}

// Whether some move on the board, drops aside, leaves `colour` out of check.
bool VBoard::HasLegalMove(Board* position, PieceColour colour) const
{
	const std::unique_ptr<Board> scratch(position->Clone());
	for (const auto& [x, y, nx, ny] : scratch->GetAllMoves(colour))
	{
		// No need to look at castling: where that is legal, so is the king's first step of it
		if (EngineOutputHandler::TakesOwnRook(position, x, y, nx, ny)) continue;
		const std::unique_ptr<Board> trial(position->Clone());
		trial->GetMoves(trial->GetData(x, y), x, y);
		trial->Move(x, y, nx, ny);
		if (!KingAttacked(trial.get(), colour)) return true;
	}
	return false;
}

// Why the side to move may not drop `type` on the empty square (x, y), or nullptr when it may, by the rules
// the engines play. Sittuyin and Musketeer Chess only place their set-up pieces, and DropPiece checks those.
const char* VBoard::DropError(PieceType type, int x, int y) const
{
	const int height = _board->GetHeight();
	if (_gameVariant == CrazyHouse)
	{
		return type == Pawn && (y == 0 || y == height - 1) ? "You cannot place a pawn on the first or the last row" : nullptr;
	}
	if (_gameVariant == MicroShogi || _gameVariant == KyotoShogi || // any piece on any empty square
		std::ranges::find(shogiVariants, _gameVariant) == std::end(shogiVariants)) return nullptr;
	const int ahead = _currentPlayer == White ? y : height - 1 - y; // ranks left in front of the piece
	if (type == Knight && ahead < 2 && _gameVariant != EuroShogi) // the Euro Shogi one also steps sideways
	{
		return "You cannot place knight on the last two rows";
	}
	if (type == Lance && ahead == 0) return "You cannot place lance on the last row";
	if ((type == YariKnight || type == YariBishop) && ahead == 0) return "This piece cannot be placed on the last row";
	if (type != Pawn) return nullptr;
	if (ahead == 0) return "You cannot place pawn on the last row";
	int pawns = 0;
	for (int j = 0; j < height; j++)
	{
		const std::optional<Piece> p = _board->GetData(x, j);
		if (p != std::nullopt && p->Type == Pawn && p->Colour == _currentPlayer) pawns++;
	}
	if (_gameVariant == ToriShogi || _gameVariant == WhaleShogi)
	{
		if (pawns > 1) return "You cannot place third pawn on the same column";
	}
	else if (pawns > 0) return "You cannot place second pawn on the same column";
	// A pawn may give check when dropped, but not mate - except in Yari Shogi
	const std::optional<Piece> king = _board->GetData(x, _currentPlayer == White ? y - 1 : y + 1);
	if (_gameVariant == YariShogi || king == std::nullopt || king->Type != King || king->Colour == _currentPlayer) return nullptr;
	const std::unique_ptr<Board> trial(_board->Clone());
	trial->SetData(x, y, Piece(Pawn, _currentPlayer));
	return HasLegalMove(trial.get(), king->Colour) ? nullptr : "You cannot checkmate the king by the pawn drop";
}

void VBoard::UpdateKingStatus()
{
	std::string key = _board->GetFEN() + '|' + std::to_string(_gameVariant) + '|' + std::to_string(_currentPlayer);
	for (const auto& [type, count] : HandTiles(_currentPlayer))
		key += '|' + std::to_string(type) + 'x' + std::to_string(count);
	if (key == _kingStatusKey) return;
	_kingStatusKey = key;
	_kingBrush = nullptr;

	// The large shogi variants let the king be captured and may hold more than one royal.
	static constexpr GameVariant noCheck[] = { ShoShogi, ChuShogi, DaiShogi, TenjikuShogi, DaiDaiShogi, MakaDaiDaiShogi, KoShogi, TaiShogi };
	if (std::ranges::find(noCheck, _gameVariant) != std::end(noCheck)) return;
	_kingSquare = _board->GetPieceLocation(King, _currentPlayer);
	if (_kingSquare.first < 0) return;

	const std::unique_ptr<Board> scratch(_board->Clone());
	const bool inCheck = KingAttacked(scratch.get(), _currentPlayer);
	bool canMove = HasLegalMove(_board, _currentPlayer);
	// Elsewhere the pieces beside the board are only captured, or gated in: they block no check
	const auto tiles = HasHandPanel() ? HandTiles(_currentPlayer) : std::vector<std::pair<PieceType, int>>();
	for (const auto& [type, count] : tiles)
	{
		for (int x = 0; x < _board->GetWidth() && !canMove; x++)
		{
			for (int y = 0; y < _board->GetHeight() && !canMove; y++)
			{
				if (scratch->GetData(x, y) != std::nullopt || DropError(type, x, y) != nullptr) continue;
				scratch->SetData(x, y, Piece(type, _currentPlayer));
				canMove = !KingAttacked(scratch.get(), _currentPlayer);
				scratch->SetData(x, y, std::nullopt);
			}
		}
	}

	if (inCheck)
		_kingBrush = canMove ? &_checkColor : &_checkmateColor;
	else if (!canMove && _gameVariant != Janggi) // Janggi may pass instead
		_kingBrush = &_stalemateColor;
}

// One tile per piece type, in type order, with how many of it the side holds.
std::vector<std::pair<PieceType, int>> VBoard::HandTiles(PieceColour colour) const
{
	const auto* store = dynamic_cast<const PieceStorage*>(_board);
	if (store == nullptr) return {};
	std::map<PieceType, int> counts;
	for (const auto& [c, type] : store->CapturedPieces())
	{
		if (c == colour) counts[type]++;
	}
	return { counts.begin(), counts.end() };
}

// ponytail: tiles past the panel's length are clipped; a hand with more types than ranks needs two columns.
void VBoard::PaintHand(QWidget* panel, PieceColour colour)
{
	QPainter painter(panel);
	painter.setRenderHint(QPainter::SmoothPixmapTransform);
	const int cell = panel->width();
	const auto tiles = HandTiles(colour);
	for (int k = 0; k < static_cast<int>(tiles.size()); k++)
	{
		const auto [type, count] = tiles[k];
		painter.save();
		painter.translate(0, colour == Black ? k * cell : panel->height() - (k + 1) * cell);
		painter.setPen(Qt::black);
		const bool held = _handPiece != std::nullopt && _handPiece->Colour == colour && _handPiece->Type == type;
		painter.setBrush(held ? _moveColor : _lightSquareColor);
		painter.drawRect(0, 0, cell - 1, cell - 1);
		GraphicsManager::DrawPiece(painter, Piece(type, colour), _gameVariant, _pieceStyle, cell, cell, 0, 0);
		if (count > 1)
		{
			painter.drawText(QRect(0, 0, cell - 4, cell - 2), Qt::AlignRight | Qt::AlignBottom, QString::number(count));
		}
		painter.restore();
	}
}

void VBoard::HandClick(QWidget* panel, PieceColour colour, QMouseEvent* event)
{
	if (event->button() == Qt::MouseButton::RightButton)
	{
		if (_handPiece != std::nullopt)
		{
			_handPiece.reset();
			repaint();
		}
		return;
	}
	if (event->button() != Qt::MouseButton::LeftButton || colour != _currentPlayer || !CanUseHand()) return;
	const int cell = panel->width();
	const int y = static_cast<int>(event->position().y());
	const int k = colour == Black ? y / cell : (panel->height() - 1 - y) / cell;
	const auto tiles = HandTiles(colour);
	if (k < 0 || k >= static_cast<int>(tiles.size())) return;
	const PieceType type = tiles[k].first;
	if (_handPiece != std::nullopt && _handPiece->Colour == colour && _handPiece->Type == type)
	{
		_handPiece.reset(); // a second click puts it back
	}
	else
	{
		_handPiece = Piece(type, colour);
		_currentPiece = std::nullopt; // a board piece half-selected is let go
		_moves.clear();
		_shoots.clear();
		CancelLionMove();
	}
	repaint();
}

// One shaft per leg with a single head on the last one, all in the one colour.
void VBoard::DrawArrow(QPainter& painter, std::vector<QLineF> legs, const QColor& colour, int w, int h)
{
	if (legs.empty()) return;
	const double head = std::min(w, h) * 0.4;
	const QPointF tip = legs.back().p2();
	legs.back().setLength(std::max(legs.back().length() - head, 0.1)); // stop where the head begins
	QLineF wing(legs.back().p2(), tip);
	wing = wing.normalVector();
	wing.setLength(head * 0.45);
	const QPointF off = wing.p2() - legs.back().p2();

	painter.setPen(QPen(colour, std::min(w, h) * 0.14, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
	for (const QLineF& leg : legs)
	{
		painter.drawLine(leg);
	}
	painter.setPen(Qt::NoPen);
	painter.setBrush(colour);
	painter.drawPolygon(QPolygonF({ tip, legs.back().p2() + off, legs.back().p2() - off }));
	painter.setBrush(Qt::NoBrush);
}

// Semitransparent arrow over the pieces along the path of the last move: one shaft per leg, so a
// lion's double or triple move shows every square it passed through, and one head on the last leg.
// A drop has no origin to point from, so its square is ringed instead. Null moves go nowhere.
// A Ko Shogi shot is not a step of that path: it gets its own arrow, in the shooting colour, from
// wherever the shooter came to rest to each victim - a Frankish cannon firing twice draws two.
void VBoard::DrawLastMove(QPainter& painter, int w, int h) const
{
	if (_lastMovePath.empty()) return;
	const auto centre = [w, h](const std::pair<int, int>& s)
		{ return QPointF(s.first * w + w / 2.0, s.second * h + h / 2.0); };
	QColor colour = _lastMoveColor.color();
	colour.setAlpha(150);
	QColor shootColour = _shootingColor.color();
	shootColour.setAlpha(150);
	painter.setRenderHint(QPainter::Antialiasing);

	for (const std::pair<int, int>& victim : _lastShoots)
	{
		const QLineF ray(centre(_lastMovePath.back()), centre(victim));
		if (ray.length() > 1) DrawArrow(painter, { ray }, shootColour, w, h);
	}

	if (_lastMovePath.size() == 1)
	{
		if (_lastShoots.empty()) // a shooter that never left its square already has its rays
		{
			painter.setPen(QPen(colour, std::min(w, h) * 0.1));
			painter.drawEllipse(centre(_lastMovePath.front()), w * 0.42, h * 0.42);
			painter.setPen(Qt::NoPen);
		}
		painter.setRenderHint(QPainter::Antialiasing, false);
		return;
	}

	// Legs that went nowhere - a null move, or a lion re-clicked onto the square it stood on - have
	// no direction to draw, so they are dropped before the head is placed on whatever is left.
	std::vector<QLineF> legs;
	for (size_t i = 1; i < _lastMovePath.size(); i++)
	{
		const QLineF leg(centre(_lastMovePath[i - 1]), centre(_lastMovePath[i]));
		if (leg.length() > 1) legs.push_back(leg);
	}
	DrawArrow(painter, legs, colour, w, h);
	painter.setRenderHint(QPainter::Antialiasing, false);
}

// The last-move squares were only ever recorded for moves made with the mouse; an engine's own
// move left the highlight (and now the arrow) showing the previous ply, or nothing at all.
// A multi-leg reply arrives as one array of 4-byte legs (the layout RelayMove reads), so every
// square it stopped on goes on the path.
void VBoard::RecordEngineMove(const QByteArray& moveArray, const Move& castling, const std::shared_ptr<Engine>& engine, PieceColour colour)
{
	if (moveArray.isEmpty()) return; // thinking output, not a move - leave the previous one showing
	_lastMovePath.clear();
	_lastShoots.clear();
	if (moveArray == "@@@@") return; // a null move goes nowhere
	// A KoShogi shoot is not a from/to move: the shooter stays put on the leading square and each
	// following "xFR" token names a victim it removed (the layout ApplyMove reads).
	if (_gameVariant == KoShogi && moveArray.contains('x'))
	{
		_lastMovePath = { { moveArray[0] - 'a', _board->GetHeight() - moveArray[1] } };
		for (qsizetype i = 2; i + 2 < moveArray.size() && moveArray[i] == 'x'; i += 3)
		{
			_lastShoots.emplace_back(moveArray[i + 1] - 'a', _board->GetHeight() - moveArray[i + 2]);
		}
		return;
	}
	if (castling.x1 >= 0)
	{
		_lastMovePath = { { castling.x1, castling.y1 }, { castling.x2, castling.y2 } };
		return;
	}
	const int width = _board->GetWidth();
	const int height = _board->GetHeight();
	const int shift = height - EngineOutputHandler::EngineRank(_gameVariant, height, 0); // engines that count ranks from 0
	const Move m = EngineOutputHandler::ByteArrayToMove(moveArray, engine->GetType(), width, height);
	if (moveArray.contains('*') || moveArray.contains('@'))
	{
		_lastMovePath = { { m.x2, m.y2 } }; // a drop has no origin square, only a square it landed on
		return;
	}
	_lastMovePath = { { m.x1, m.y1 - shift }, { m.x2, m.y2 - shift } };
	for (qsizetype i = 4; i + 3 < moveArray.size(); i += 4) // the further legs of a lion's move
	{
		const Move leg = EngineOutputHandler::ByteArrayToMove(moveArray.mid(i, 4), engine->GetType(), width, height);
		_lastMovePath.emplace_back(leg.x2, leg.y2);
	}
}

// svengine passes instead of resigning when it sees no way out in Micro Shogi, which has no passing
bool VBoard::EngineResigns(const QByteArray& buf, const std::shared_ptr<Engine>& engine) const
{
	return buf.contains("bestmove resign") || _gameVariant == MicroShogi && engine->GetType() == XBoard &&
		std::dynamic_pointer_cast<WbEngine>(engine)->GetOption("shogivar") && buf.contains("move @@@@");
}

bool VBoard::AskForPromotion()
{
	return QMessageBox(QMessageBox::Question, "Promotion", "Would you like to promote this piece?",
		QMessageBox::Yes | QMessageBox::No, this).exec() == QMessageBox::Yes;
}

// Record the position an illegal move may have to be rolled back to. The hand is snapshotted
// alongside the FEN because the FEN does not carry it (see EngineOutputHandler::RollbackIllegalMove).
// The game analysis walks the same list, so each entry also keeps the position as an engine is
// handed it and the move that led to it.
void VBoard::PushHistory(PieceColour sideToMove)
{
	const PieceStorage* ps = dynamic_cast<const PieceStorage*>(_board);
	BoardSnapshot bs;
	bs.fen = _board->GetFEN();
	if (ps != nullptr)
	{
		bs.pieces = ps->CapturedPieces();
	}
	else
	{
		bs.pieces = std::vector<std::pair<PieceColour, PieceType>>();
	}
	bs.engineFen = EngineOutputHandler::GetFenFromBoard(_board, _gameVariant, sideToMove).toStdString();
	bs.move = LastMoveText();
	bs.path = _lastMovePath;
	bs.shoots = _lastShoots;
	bs.sideToMove = sideToMove;
	_fenHistory.push_back(bs);
}

// A new starting position (new game, loaded FEN, edited board): the moves before it are no longer
// this game's, neither for the repetition count nor for the analysis.
void VBoard::ResetHistory(PieceColour sideToMove)
{
	_fenHistory.clear();
	_lastMovePath.clear();
	_lastShoots.clear();
	_previewing = false; // whatever was on show belonged to the game that has just been left behind
	PushHistory(sideToMove);
}

const std::vector<BoardSnapshot>& VBoard::GetHistory() const
{
	return _fenHistory;
}

// Put an earlier position on the board without losing the game: nullptr puts the game back. The
// board is only looked at while a position is on show — mousePressEvent turns the player away, and a
// move arriving from an engine or over the network puts the game back first.
void VBoard::PreviewPosition(const BoardSnapshot* snapshot)
{
	if (snapshot == nullptr && !_previewing) return;
	if (!_previewing) // stepping away from the game: remember where it stands
	{
		_live.fen = _board->GetFEN();
		const PieceStorage* ps = dynamic_cast<const PieceStorage*>(_board);
		_live.pieces = ps != nullptr ? ps->CapturedPieces() : std::vector<std::pair<PieceColour, PieceType>>();
		_live.path = _lastMovePath;
		_live.shoots = _lastShoots;
	}
	_previewing = snapshot != nullptr;
	const BoardSnapshot& shown = _previewing ? *snapshot : _live;
	EngineOutputHandler::TrySetFenToBoard(_board, QByteArray::fromStdString(shown.fen), _gameVariant);
	if (PieceStorage* ps = dynamic_cast<PieceStorage*>(_board)) ps->SetCapturedPieces(shown.pieces);
	_lastMovePath = shown.path; // the move that led here keeps its arrow
	_lastShoots = shown.shoots;
	_currentPiece = std::nullopt; // no half-made move carried into, or out of, the position on show
	_moves.clear();
	_shoots.clear();
	_attackers.clear();
	_defenders.clear();
	_tcMoves.clear();
	if (_statusBar != nullptr)
	{
		_statusBar->showMessage(_previewing ? tr("Reviewing an earlier position — the game is untouched")
			: _currentPlayer == White ? "White move" : "Black move");
	}
	repaint();
}

// The last move as plain coordinates, "e2-e4", "P*e5" for a drop and "e6xh6" for a shot, the squares
// named the way the variant's engines name them: shogi counts files from the right and ranks from the
// top ("7g-7f"), xiangqi counts ranks from 0. Empty when nothing is known of the move (a network
// opponent's).
std::string VBoard::LastMoveText() const
{
	const bool shogi = std::ranges::find(shogiVariants, _gameVariant) != std::end(shogiVariants);
	const auto square = [this, shogi](const std::pair<int, int>& s)
	{
		if (shogi) return std::to_string(_board->GetWidth() - s.first) + static_cast<char>('a' + s.second);
		return static_cast<char>('a' + s.first) + std::to_string(_board->GetHeight() - s.second - (_gameVariant == Xiangqi ? 1 : 0));
	};
	std::string text;
	if (_lastMovePath.size() == 1 && _lastShoots.empty())
	{
		text = _board->GetStringCode(_lastMovePath[0].first, _lastMovePath[0].second) + "*";
	}
	for (size_t i = 0; i < _lastMovePath.size(); i++)
	{
		text += (i > 0 ? "-" : "") + square(_lastMovePath[i]);
	}
	for (const auto& shot : _lastShoots)
	{
		text += "x" + square(shot);
	}
	return text;
}

// Shoot a victim and remember it, so the last-move arrow can tell the shot from the move.
void VBoard::Shoot(int x, int y)
{
	dynamic_cast<KoShogiBoard*>(_board)->Shoot(x, y);
	_pendingShoots.emplace_back(x, y);
}

void VBoard::FinishMove(int x, int y, bool drop)
{
	_lastMovePath.clear();
	_lastShoots = std::exchange(_pendingShoots, {});
	if (!drop && _oldX >= 0)
	{
		_lastMovePath.emplace_back(_oldX, _oldY);
		if (_lionFirstMove.first >= 0) _lastMovePath.push_back(_lionFirstMove);
		if (_lionSecondMove.first >= 0) _lastMovePath.push_back(_lionSecondMove);
	}
	// A shoot branch finishes on the victim's square, which is not a square the shooter went to.
	if (std::ranges::find(_lastShoots, std::pair(x, y)) == std::end(_lastShoots))
	{
		_lastMovePath.emplace_back(x, y);
	}
	PushHistory(_currentPlayer == White ? Black : White);
	if (_comm && _comm->is_connected_remotely())
	{
		_comm->send_move(EngineOutputHandler::GetFenFromBoard(_board, _gameVariant, _currentPlayer == White ? Black : White).toStdString());
		_waitForOtherPlayer = true;
	}
	_currentPlayer = _currentPlayer == White ? Black : White;
	_statusBar->setStyleSheet("QStatusBar { color : black; }");
    _statusBar->showMessage(_currentPlayer == White ? _gameVariant == Xiangqi || _gameVariant == Janggi ? "Red move" : "White move" : "Black move");
	_currentPiece = std::nullopt;
	_oldX = -1;
	_oldY = -1;
	_moves.clear();
	_shoots.clear();
	_tcMoves.clear();
	_lionMovedOnce = false;
	_lionMovedTwice = false;
	_preparedToShoot = false;
	_pieceShotOnce = false;
	_lionFirstMove = { -1, -1 };
	_lionSecondMove = { -1, -1 };
	_firstShoot = { -1, -1 };
	_handPiece.reset();
	this->repaint();
	AnnounceLostKing();
}

// The side to move has no king left to move with: say who won. It may have lost it to a player, an engine or an opponent on the network.
bool VBoard::AnnounceLostKing()
{
	const auto has = [&](PieceType royal) { return _board->HasPiece(royal, _currentPlayer); };
	if (_gameVariant == Sittuyin || has(King) || has(Prince) || has(Emperor) || has(MiddleTroop) && has(Flag)) return false;
	_statusBar->showMessage("Game over");
	QMessageBox::information(this, "Game over", _currentPlayer == Black ? "White wins by eliminating Black King" : "Black wins by eliminating White King");
	return true;
}

void VBoard::CancelLionMove()
{
	_lionMovedOnce = false;
	_lionMovedTwice = false;
	_lionFirstMove = { -1, -1 };
	_lionSecondMove = { -1, -1 };
	_tcMoves.clear();
}

void VBoard::mousePressEvent(QMouseEvent* event)
{
	if (_previewing) return; // an earlier position is on show; it is not a position to play from
	if (event->button() == Qt::MouseButton::LeftButton && CheckHandPiece())
	{
		DropPiece(_handPiece->Type, static_cast<int>(event->position().x()) / (width() / _board->GetWidth()),
			static_cast<int>(event->position().y()) / (height() / _board->GetHeight()));
		return;
	}
	if (!_editorMode && _gameVariant == Sittuyin && !dynamic_cast<SittuyinBoard*>(_board)->GetCapturedPieces(_currentPlayer).empty()) return;
	if (event->button() != Qt::MouseButton::LeftButton) return;
	const int w = this->size().width() / _board->GetWidth();
	const int h = this->size().height() / _board->GetHeight();
    const int x = static_cast<int>(event->position().x()) / w;
    const int y = static_cast<int>(event->position().y()) / h;
	if (!_editorMode && _gameVariant == MusketeerChess)
	{
		if (_currentPlayer == White && dynamic_cast<MusketeerChessBoard*>(_board)->WhitePiecesToPlace > 0) return;
		if (_currentPlayer == Black && dynamic_cast<MusketeerChessBoard*>(_board)->BlackPiecesToPlace > 0) return;
		if (y == 0 || y == _board->GetHeight() - 1) return;
	}
	std::optional<Piece> p = _board->GetData(x, y);
	if (_editorMode && _editor != nullptr)
	{
		auto chosenPiece = _editor->GetBoard()->GetChosenPiece();
		_board->SetData(x, y, chosenPiece);
		repaint();
		return;
	}
	if (_comm != nullptr && _comm->is_connected_remotely() && _waitForOtherPlayer) return;
	if (_blackEngine != nullptr && _blackEngine->IsActive() && _currentPlayer == Black ||
		_whiteEngine != nullptr && _whiteEngine->IsActive() && _currentPlayer == White) return;
	if (AnnounceLostKing()) return;
	const std::shared_ptr<Engine> engine = _currentPlayer == White ? _blackEngine : _whiteEngine;
    const bool isLionPiece = _currentPiece != std::nullopt && std::ranges::find(lionPieces, _currentPiece->Type) != std::end(lionPieces);
	const bool isShootingPiece = _gameVariant == KoShogi && _currentPiece != std::nullopt &&
        std::ranges::find(ShootingPieces, _currentPiece->Type) != std::end(ShootingPieces);
	// Castling check
    if ((_gameVariant == Chess || _gameVariant == CapablancaChess || _gameVariant == GothicChess ||
         _gameVariant == JanusChess || _gameVariant == ChancellorChess || _gameVariant == ModernChess ||
         _gameVariant == OmegaChess || _gameVariant == NightriderChess || _gameVariant == MusketeerChess ||
		 _gameVariant == AmazonChess || _gameVariant == AtomicChess || _gameVariant == CylinderChess ||
		 _gameVariant == KnightmateChess || _gameVariant == CrazyHouse || _gameVariant == SeirawanChess ||
		 _gameVariant == FalconChess || _gameVariant == EmbassyChess || _gameVariant == MaharajaChess) &&
        _currentPiece != std::nullopt && _currentPiece->Type == King && !_currentPiece->HasMoved &&
        p != std::nullopt && p->Colour == _currentPlayer && p->Type == Rook && !p->HasMoved && _board->IsMovePossible(x, y))
	{
		const auto [kingTo, rookTo] = EngineOutputHandler::CastlingTargets(_gameVariant, _oldX, x);
		const int step = kingTo > _oldX ? 1 : -1;
		bool attacked = false;
		Board* probe = _board->Clone();
		const std::optional<Piece> king = probe->GetData(_oldX, _oldY);
		probe->SetData(_oldX, _oldY, std::nullopt); // the king is walking, so it blocks nothing
		for (int f = _oldX; f != kingTo + step && !attacked; f += step)
		{
			probe->SetData(f, _oldY, king);
			attacked = probe->IsSquareUnderAttack(f, _oldY, _currentPlayer);
			probe->SetData(f, _oldY, std::nullopt);
		}
		delete probe;
		if (attacked)
		{
			QMessageBox::warning(this, "Warning", "The king may not castle out of, through, or into check.");
		}
		else
		{
			_board->Move(_oldX, _oldY, kingTo, _oldY, false);
			_board->Move(x, y, rookTo, y, false);
			const char gated = _gameVariant == SeirawanChess ? CheckGating(_oldX, _oldY) : ' ';
			if (engine != nullptr && engine->IsActive())
			{
				const int rank = EngineOutputHandler::EngineRank(_gameVariant, _board->GetHeight(), _oldY);
				engine->Move(_oldX, rank, kingTo, rank, gated);
			}
			dynamic_cast<ChessBoard*>(_board)->WriteCastling(kingTo > _oldX ? "O-O" : "O-O-O", _currentPlayer);
			FinishMove(x, y);
		}
	}
	// Null move
	else if ((_gameVariant == ChuShogi || _gameVariant == DaiShogi || _gameVariant == TenjikuShogi ||
		_gameVariant == DaiDaiShogi || _gameVariant == MakaDaiDaiShogi || _gameVariant == KoShogi || _gameVariant == TaiShogi) &&
        _currentPiece != std::nullopt && p != std::nullopt && p->Colour == _currentPlayer &&
        x == _oldX && y == _oldY && !_lionMovedOnce && _currentPiece->Type != Thunderclap &&
        isLionPiece)
	{
		if (_board->IsMovePossible(x, y) && !CheckRepetition(_oldX, _oldY, x, y))
		{
			if (engine != nullptr && engine->IsActive())
			{
				engine->Move(_oldX, _board->GetHeight() - _oldY, x, _board->GetHeight() - y, ' ');
			}
			FinishMove(x, y);
		}
	}
	// Sittuyin promotion in place: clicking the highlighted square the selected pawn already stands
	// on replaces it with a General. The pawn does not move, but this is a whole move of its own, so it goes to the engine as "d5d5f".
	else if (_gameVariant == Sittuyin && _currentPiece != std::nullopt && x == _oldX && y == _oldY &&
		PossibleMove(x, y) && dynamic_cast<SittuyinBoard*>(_board)->IsPromotionMove(x, y, x, y))
	{
		_board->Promote(x, y);
		if (engine != nullptr && engine->IsActive())
		{
			engine->Move(_oldX, _board->GetHeight() - _oldY, x, _board->GetHeight() - y, 'f');
		}
		EngineOutputHandler::AddMove(_board, _gameVariant, Pawn, _oldX, _oldY, x, y, 'f', ' ');
		FinishMove(x, y);
	}
	// Ultima: a frozen piece is only offered its own square, and clicking that takes it off the board
	else if (_gameVariant == UltimaChess && _currentPiece != std::nullopt && x == _oldX && y == _oldY && PossibleMove(x, y))
	{
		const char letter = _board->GetStringCode(x, y)[0];
		_board->Move(x, y, x, y, false);
		if (engine != nullptr && engine->IsActive())
		{
			engine->Move(letter, '@', x, _board->GetHeight() - y, ' ');
		}
		EngineOutputHandler::AddMove(_board, _gameVariant, _currentPiece->Type, x, y, x, y, ' ', 'x');
		FinishMove(x, y, true);
	}
	// Lion move
    else if (_currentPiece != std::nullopt && (p == std::nullopt || p->Colour != _currentPlayer) && !CheckRepetition(_oldX, _oldY, x, y))
	{
		if (isLionPiece && _gameVariant != ToriShogi && !_lionMovedOnce && EngineOutputHandler::IsLionMove(_currentPiece, _oldX, _oldY, x, y))
		{
            if (_tcMoves.empty() && (abs(_oldX - x) > 1 || abs(_oldY - y) > 1) && _currentPiece->Type == Thunderclap)
			{
			}
			else if (!_tcMoves.empty() && (abs(_tcMoves[_tcMoves.size() - 1].first - x) > 1 ||
                abs(_tcMoves[_tcMoves.size() - 1].second - y) > 1) && _currentPiece->Type == Thunderclap)
			{
			}
            else if (std::ranges::find(_tcMoves, std::pair(x, y)) != std::end(_tcMoves))
			{
			}
            else if (_currentPiece->Type == Thunderclap && PossibleMove(x, y))
			{
				if (_tcMoves.size() < 4)
				{
					_tcMoves.emplace_back(x, y);
					for (int index = _moves.size() - 1; index >= 0; index--)
					{
						if (abs(_tcMoves[_tcMoves.size() - 1].first - _moves[index].first) > 5 - _tcMoves.size() ||
							abs(_tcMoves[_tcMoves.size() - 1].second - _moves[index].second) > 5 - _tcMoves.size())
						{
							_moves.erase(_moves.begin() + index);
						}
					}
					this->repaint();
				}
				else
				{
					_tcMoves.emplace_back(x, y);
                    _tcMoves.insert(_tcMoves.begin(), _board->GetPieceLocation(Thunderclap, _currentPlayer));
					for (int index = 0; index < _tcMoves.size() - 1; index++)
					{
						if (_board->Move(_tcMoves[index].first, _tcMoves[index].second, _tcMoves[index + 1].first, _tcMoves[index + 1].second))
						{
							if (engine != nullptr && engine->IsActive())
							{
								engine->Move(_tcMoves[index].first, _board->GetHeight() - _tcMoves[index].second, 
									_tcMoves[index + 1].first, _board->GetHeight() - _tcMoves[index + 1].second);
							}
						}
					}
					FinishMove(x, y);
				}
			}
			else if (PossibleMove(x, y) && (abs(_oldX - x) == 0 && abs(_oldY - y) == 2 || abs(_oldX - x) == 2 && abs(_oldY - y) == 0 ||
                abs(_oldX - x) == 2 && abs(_oldY - y) == 2) && _currentPiece->Type == RisingDragon)
			{
				if (_board->Move(_oldX, _oldY, x, y))
				{
					if (engine != nullptr && engine->IsActive())
					{
						engine->Move(_oldX, _board->GetHeight() - _oldY, x, _board->GetHeight() - y);
					}
					FinishMove(x, y);
				}
			}
			else if (PossibleMove(x, y) && (abs(_oldX - x) == 0 && abs(_oldY - y) == 2 || abs(_oldX - x) == 2 && abs(_oldY - y) == 0) &&
                _currentPiece->Type == WingedTiger)
			{
				if (_board->Move(_oldX, _oldY, x, y))
				{
					if (engine != nullptr && engine->IsActive())
					{
						engine->Move(_oldX, _board->GetHeight() - _oldY, x, _board->GetHeight() - y);
					}
					FinishMove(x, y);
				}
			}
            else if (PossibleMove(x, y) && (abs(_oldX - x) == 1 && abs(_oldY - y) == 1) && _currentPiece->Type == FlyingHawk)
			{
				if (_board->Move(_oldX, _oldY, x, y))
				{
					if (engine != nullptr && engine->IsActive())
					{
						engine->Move(_oldX, _board->GetHeight() - _oldY, x, _board->GetHeight() - y);
					}
					FinishMove(x, y);
				}
			}
            else if (_gameVariant == KoShogi && (abs(_oldX - x) == 2 || abs(_oldY - y) == 2) && _currentPiece->Type == Lion)
			{
			}
			else if (_gameVariant == KoShogi && (abs(_oldX - x) == 2 && abs(_oldY - y) == 1 || abs(_oldX - x) == 1 && abs(_oldY - y) == 2) &&
                _currentPiece->Type == RisingDragon)
			{
			}
            else if (_gameVariant == KoShogi && (abs(_oldX - x) == 2 && abs(_oldY - y) == 2) && _currentPiece->Type == WingedTiger)
			{
			}
            else if (abs(_oldX - x) + abs(_oldY - y) > 1 && _currentPiece->Type == FlyingHawk)
			{
			}
            else if (PossibleMove(x, y) && _currentPiece->Type == RoamingAssault)
			{
				if (x < _oldX)
				{
					for (int index = _oldX - 1; index >= x; index--)
					{
						_board->Move(index + 1, _oldY, index, y);
					}
				}
				else if (x > _oldX)
				{
					for (int index = _oldX + 1; index <= x; index++)
					{
						_board->Move(index - 1, _oldY, index, y);
					}
				}
				else if (y < _oldY)
				{
					for (int index = _oldY - 1; index >= y; index--)
					{
						_board->Move(_oldX, index + 1, x, index);
					}
				}
				else if (y > _oldY)
				{
					for (int index = _oldY + 1; index <= y; index++)
					{
						_board->Move(_oldX, index - 1, x, index);
					}
				}
				// the sweep is a single displacement as far as the engine is concerned
				FinishRelayedMove(p, engine, x, y);
			}
			else if (PossibleMove(x, y) && (abs(_oldX - x) == 2 || abs(_oldY - y) == 2) &&
                (_currentPiece->Type == Lion || _currentPiece->Type == LionHawk ||
                    _currentPiece->Type == BuddhistSpirit))
			{
				// Lion capture rule #1
				if (_gameVariant == ChuShogi && _board->GetData(x, y) != std::nullopt &&
                    _currentPiece->Type == Lion && _board->GetData(x, y)->Type == Lion &&
					(abs(_oldX - x) == 2 || abs(_oldY - y) == 2))
				{
					const std::vector<std::pair<int, int>> lionDefenders = _board->GetDefenders(x, y);
					if (!lionDefenders.empty())
					{
						return;
					}
				}
				if (_board->Move(_oldX, _oldY, x, y))
				{
					FinishRelayedMove(p, engine, x, y);
				}
			}
			else if (PossibleMove(x, y) && (abs(_oldX - x) == 2 || abs(_oldY - y) == 2) &&
                (_currentPiece->Type == LionDog || _currentPiece->Type == FuriousFiend ||
                    _currentPiece->Type == GreatElephant || _currentPiece->Type == TeachingKing))
			{
				if (p != std::nullopt)
				{
					_lionFirstMove = { x, y };
					_lionMovedOnce = true;
					_lionMovedTwice = true;
					_moves = _board->Moves(); // with the squares that only a longer move reaches
					for (int index = _moves.size() - 1; index >= 0; index--)
					{
						if (!EngineOutputHandler::IsLionMove(_currentPiece, _oldX, _oldY, x, y) ||
							_moves[index] == _lionFirstMove && IsPathBlocked(x, y) ||
							abs(_moves[index].first - x) > 1 || abs(_moves[index].second - y) > 1)
						{
							_moves.erase(_moves.begin() + index);
						}
					}
					this->repaint();
				}
				else if (_board->Move(_oldX, _oldY, x, y))
				{
					FinishRelayedMove(p, engine, x, y);
				}
			}
			else if (PossibleMove(x, y) && (abs(_oldX - x) >= 3 || abs(_oldY - y) >= 3) &&
                (_currentPiece->Type == LionDog || _currentPiece->Type == FuriousFiend ||
                    _currentPiece->Type == GreatElephant || _currentPiece->Type == TeachingKing))
			{
				if (_board->Move(_oldX, _oldY, x, y))
				{
					FinishRelayedMove(p, engine, x, y);
				}
			}
            else if (PossibleMove(x, y) && (abs(_oldX - x) == 2 && _oldY - y == 2 && _currentPiece->Type == Eagle && _currentPiece->Colour == White) ||
                (abs(_oldX - x) == 2 && _oldY - y == -2 && _currentPiece->Type == Eagle && _currentPiece->Colour == Black) ||
                (_oldX == x && _oldY - y == 2 && _currentPiece->Type == Falcon && _currentPiece->Colour == White) ||
                (_oldX == x && _oldY - y == -2 && _currentPiece->Type == Falcon && _currentPiece->Colour == Black))
			{
				if (_board->Move(_oldX, _oldY, x, y))
				{
					FinishRelayedMove(p, engine, x, y);
				}
			}
			else if (!(abs(_oldX - x) == 2 && abs(_oldY - y) == 1 || abs(_oldX - x) == 1 && abs(_oldY - y) == 2) &&
                _currentPiece->Type == KnightCaptain)
			{
			}
			else if (!(abs(_oldX - x) == 2 && abs(_oldY - y) == 0 || abs(_oldX - x) == 0 && abs(_oldY - y) == 2 ||
                abs(_oldX - x) == 2 && abs(_oldY - y) == 2) && (_currentPiece->Type == ExtensiveFog || _currentPiece->Type == HolyLight))
			{
			}
            else if ((abs(_oldX - x) == 4 || abs(_oldY - y) == 4) && (_currentPiece->Type == KnightCaptain ||
                _currentPiece->Type == ExtensiveFog || _currentPiece->Type == HolyLight))
			{
			}
			else if (!(abs(_oldX - x) == 2 && abs(_oldY - y) == 1 || abs(_oldX - x) == 1 && abs(_oldY - y) == 2) && 
                _currentPiece->Type == WingedHorse)
			{
			}
            else if (abs(_oldX - x) + abs(_oldY - y) > 2 && _currentPiece->Type == DoubleKylin)
			{
			}
			else if ((abs(_oldX - x) > 2 || abs(_oldY - y) > 2 || abs(_oldX - x) + abs(_oldY - y) > 1 && abs(_oldX - x) != abs(_oldY - y) ||
                abs(_oldX - x) == 1 && abs(_oldY - y) == 1) && _currentPiece->Type == DoublePhoenix)
			{
			}
			else if (_gameVariant == KoShogi && _board->GetData(x, y) == std::nullopt)
			{
				_lionFirstMove = { x, y };
				_lionMovedOnce = true;
				for (int index = _moves.size() - 1; index >= 0; index--)
				{
                    if (_currentPiece->Type == Lion || _currentPiece->Type == RisingDragon)
					{
						if (!EngineOutputHandler::IsLionMove(_currentPiece, _oldX, _oldY, x, y) ||
							abs(_moves[index].first - x) > 1 || abs(_moves[index].second - y) > 1)
						{
							_moves.erase(_moves.begin() + index);
						}
					}
                    else if (_currentPiece->Type == WingedTiger)
					{
						if (!EngineOutputHandler::IsLionMove(_currentPiece, _oldX, _oldY, x, y) ||
							abs(_moves[index].first - x) > 1 || abs(_moves[index].second - y) > 1 ||
							abs(_moves[index].first - x) == 1 && abs(_moves[index].second - y) != 1 ||
							abs(_moves[index].first - x) != 1 && abs(_moves[index].second - y) == 1)
						{
							_moves.erase(_moves.begin() + index);
						}
					}
                    else if (_currentPiece->Type == FlyingHawk)
					{
						if (!EngineOutputHandler::IsLionMove(_currentPiece, _oldX, _oldY, x, y) ||
							abs(_moves[index].first - x) + abs(_moves[index].second - y) > 1)
						{
							_moves.erase(_moves.begin() + index);
						}
					}
                    else if (_currentPiece->Type == ExtensiveFog || _currentPiece->Type == HolyLight)
					{
						if (abs(_moves[index].first - x) > 2 || abs(_moves[index].second - y) > 2)
						{
							_moves.erase(_moves.begin() + index);
						}
						_shoots = dynamic_cast<KoShogiBoard*>(_board)->GetShoots(_currentPiece, x, y);
						if (!_shoots.empty())
						{
							_preparedToShoot = true;
						}
					}
                    else if (_currentPiece->Type == KnightCaptain)
					{
						if (abs(_moves[index].first - x) >= 3 || abs(_moves[index].second - y) >= 3 ||
							abs(_moves[index].first - x) == 1 && abs(_moves[index].second - y) == 1 ||
							abs(_moves[index].first - x) == 2 && abs(_moves[index].second - y) == 0 ||
							abs(_moves[index].first - x) == 0 && abs(_moves[index].second - y) == 2)
						{
							_moves.erase(_moves.begin() + index);
						}
					}
                    else if (_currentPiece->Type == WingedHorse)
					{
						if (!(abs(_moves[index].first - x) == 2 && abs(_moves[index].second - y) == 1 ||
							abs(_moves[index].first - x) == 1 && abs(_moves[index].second - y) == 2))
						{
							_moves.erase(_moves.begin() + index);
						}
					}
                    else if (_currentPiece->Type == DoubleKylin)
					{
						if (abs(_moves[index].first - x) + abs(_moves[index].second - y) > 2)
						{
							_moves.erase(_moves.begin() + index);
						}
					}
                    else if (_currentPiece->Type == DoublePhoenix)
					{
						if (abs(_moves[index].first - x) > 2 || abs(_moves[index].second - y) > 2 ||
							abs(_moves[index].first - x) + abs(_moves[index].second - y) > 1 &&
							abs(_moves[index].first - x) != abs(_moves[index].second - y) ||
							abs(_moves[index].first - x) == 1 && abs(_moves[index].second - y) == 1)
						{
							_moves.erase(_moves.begin() + index);
						}
					}
				}
				this->repaint();
			}
			else if (PossibleMove(x, y) && _board->GetData(x, y) == std::nullopt)
			{
				if (_board->Move(_oldX, _oldY, x, y))
				{
					FinishRelayedMove(p, engine, x, y);
				}
			}
			else if (PossibleMove(x, y))
			{
				_lionFirstMove = { x, y };
				_lionMovedOnce = true;
				if (_currentPiece->Type == LionDog || _currentPiece->Type == FuriousFiend || _currentPiece->Type == TeachingKing)
				{
					_moves = _board->Moves(); // with the squares that only a longer move reaches
					_moves.emplace_back(_oldX, _oldY);
				}
				for (int index = _moves.size() - 1; index >= 0; index--)
				{
                    if (_currentPiece->Type == LionDog || _currentPiece->Type == FuriousFiend ||
                        _currentPiece->Type == TeachingKing)
					{
						if (!EngineOutputHandler::IsLionMove(_currentPiece, _oldX, _oldY, x, y) ||
							abs(_moves[index].first - x) > 2 || abs(_moves[index].second - y) > 2)
						{
							_moves.erase(_moves.begin() + index);
						}
					}
                    else if (_currentPiece->Type == GreatElephant)
					{
						if (!EngineOutputHandler::IsLionMove(_currentPiece, _oldX, _oldY, x, y) ||
							abs(_moves[index].first - x) > 2 || abs(_moves[index].second - y) > 2 ||
							_currentPlayer == White && abs(_moves[index].first - _oldX) != 0 && _moves[index].second < _oldY ||
							_currentPlayer == Black && abs(_moves[index].first - _oldX) != 0 && _moves[index].second > _oldY)
						{
							_moves.erase(_moves.begin() + index);
						}
					}
                    else if (_currentPiece->Type == Lion || _currentPiece->Type == LionHawk ||
                        _currentPiece->Type == BuddhistSpirit || _currentPiece->Type == RisingDragon)
					{
						if (!EngineOutputHandler::IsLionMove(_currentPiece, _oldX, _oldY, x, y) ||
							abs(_moves[index].first - x) > 1 || abs(_moves[index].second - y) > 1)
						{
							_moves.erase(_moves.begin() + index);
						}
					}
                    else if (_currentPiece->Type == Eagle || _currentPiece->Type == WingedTiger)
					{
						if (!EngineOutputHandler::IsLionMove(_currentPiece, _oldX, _oldY, x, y) ||
							abs(_moves[index].first - x) > 1 || abs(_moves[index].second - y) > 1 ||
							abs(_moves[index].first - x) == 1 && abs(_moves[index].second - y) != 1 ||
							abs(_moves[index].first - x) != 1 && abs(_moves[index].second - y) == 1 ||
							_currentPiece->Type == Eagle && (_moves[index].first == _oldX) != (_moves[index].second == _oldY)) // no turning
						{
							_moves.erase(_moves.begin() + index);
						}
					}
                    else if (_currentPiece->Type == Falcon)
					{
						if (!EngineOutputHandler::IsLionMove(_currentPiece, _oldX, _oldY, x, y) ||
							abs(_moves[index].first - x) > 1 || abs(_moves[index].second - y) > 1 ||
							abs(_moves[index].first - x) != 0)
						{
							_moves.erase(_moves.begin() + index);
						}
					}
                    else if (_currentPiece->Type == FlyingHawk)
					{
						if (!EngineOutputHandler::IsLionMove(_currentPiece, _oldX, _oldY, x, y) ||
							abs(_moves[index].first - x) + abs(_moves[index].second - y) > 1)
						{
							_moves.erase(_moves.begin() + index);
						}
					}
                    else if (_currentPiece->Type == ExtensiveFog || _currentPiece->Type == HolyLight)
					{
						if (abs(_moves[index].first - x) > 2 || abs(_moves[index].second - y) > 2)
						{
							_moves.erase(_moves.begin() + index);
						}
						_shoots = dynamic_cast<KoShogiBoard*>(_board)->GetShoots(_currentPiece, x, y);
						if (!_shoots.empty())
						{
							_preparedToShoot = true;
						}
						repaint();
					}
                    else if (_currentPiece->Type == KnightCaptain)
					{
						if (abs(_moves[index].first - x) >= 3 || abs(_moves[index].second - y) >= 3 ||
							abs(_moves[index].first - x) == 1 && abs(_moves[index].second - y) == 1 ||
							abs(_moves[index].first - x) == 2 && abs(_moves[index].second - y) == 0 ||
							abs(_moves[index].first - x) == 0 && abs(_moves[index].second - y) == 2)
						{
							_moves.erase(_moves.begin() + index);
						}
					}
                    else if (_currentPiece->Type == WingedHorse)
					{
						if (!(abs(_moves[index].first - x) == 2 && abs(_moves[index].second - y) == 1 ||
							abs(_moves[index].first - x) == 1 && abs(_moves[index].second - y) == 2))
						{
							_moves.erase(_moves.begin() + index);
						}
					}
                    else if (_currentPiece->Type == DoubleKylin)
					{
						if (abs(_moves[index].first - x) + abs(_moves[index].second - y) > 2)
						{
							_moves.erase(_moves.begin() + index);
						}
					}
                    else if (_currentPiece->Type == DoublePhoenix)
					{
						if (abs(_moves[index].first - x) > 2 || abs(_moves[index].second - y) > 2 ||
							abs(_moves[index].first - x) + abs(_moves[index].second - y) > 1 &&
							abs(_moves[index].first - x) != abs(_moves[index].second - y) ||
							abs(_moves[index].first - x) == 1 && abs(_moves[index].second - y) == 1)
						{
							_moves.erase(_moves.begin() + index);
						}
					}
				}
				this->repaint();
			}
		}
		else if (isLionPiece && _lionMovedOnce)
		{
			// The two- and three-step moves below never promote: the engines refuse a "+" on them.
			// Clicking the first square again ends the move there, which makes it an ordinary single step.
            if (x == _lionFirstMove.first && y == _lionFirstMove.second && _lionSecondMove.first == -1 &&
                _currentPiece->Type != ExtensiveFog && _currentPiece->Type != HolyLight)
			{
				if (!IsPathBlocked(x, y) && _board->Move(_oldX, _oldY, x, y))
				{
					FinishRelayedMove(p, engine, x, y);
				}
			}
            else if (_currentPiece->Type == Lion || _currentPiece->Type == LionHawk ||
                _currentPiece->Type == BuddhistSpirit || _currentPiece->Type == Falcon || _currentPiece->Type == Eagle ||
                _currentPiece->Type == WingedTiger || _currentPiece->Type == FlyingHawk ||
                _currentPiece->Type == RisingDragon)
			{
				if (PossibleMove(x, y))
				{
					if (dynamic_cast<ChuShogiBoard*>(_board)->DoubleMove(_oldX, _oldY, _lionFirstMove.first, _lionFirstMove.second, x, y))
					{
						if (engine != nullptr && engine->IsActive() && !GiveTenjikuPosition(engine, _currentPlayer == White ? Black : White, true))
						{
							std::dynamic_pointer_cast<WbEngine>(engine)->DoubleMove(_oldX, _board->GetHeight() - _oldY,
								_lionFirstMove.first, _board->GetHeight() - _lionFirstMove.second, x, _board->GetHeight() - y);
						}
						FinishMove(x, y);
					}
				}
			}
            else if (_currentPiece->Type == LionDog || _currentPiece->Type == FuriousFiend ||
                _currentPiece->Type == GreatElephant || _currentPiece->Type == TeachingKing)
			{
				if (_lionMovedTwice && PossibleMove(x, y))
				{
					if (_lionSecondMove.first != -1 && _lionSecondMove != std::pair(x, y)) // the second square again: stop there
					{
						if (dynamic_cast<MakaDaiDaiShogiBoard*>(_board)->TripleMove(_oldX, _oldY,
							_lionFirstMove.first, _lionFirstMove.second,
							_lionSecondMove.first, _lionSecondMove.second, x, y))
						{
							if (engine != nullptr && engine->IsActive())
							{
								std::dynamic_pointer_cast<WbEngine>(engine)->TripleMove(_oldX, _board->GetHeight() - _oldY,
									_lionFirstMove.first, _board->GetHeight() - _lionFirstMove.second,
									_lionSecondMove.first, _board->GetHeight() - _lionSecondMove.second,
									x, _board->GetHeight() - y);
							}
							FinishMove(x, y);
						}
					}
					else
					{
						if (dynamic_cast<ChuShogiBoard*>(_board)->DoubleMove(_oldX, _oldY, _lionFirstMove.first, _lionFirstMove.second, x, y))
						{
							if (engine != nullptr && engine->IsActive())
							{
								std::dynamic_pointer_cast<WbEngine>(engine)->DoubleMove(_oldX, _board->GetHeight() - _oldY,
									_lionFirstMove.first, _board->GetHeight() - _lionFirstMove.second, x, _board->GetHeight() - y);
							}
							FinishMove(x, y);
						}
					}
				}
				// Only a second capture lets the Lion Dog and its like take a third step
				else if (abs(_lionFirstMove.first - x) == 2 || abs(_lionFirstMove.second - y) == 2 ||
					p == std::nullopt && _currentPiece->Type != GreatElephant)
				{
					if (PossibleMove(x, y))
					{
						if (dynamic_cast<ChuShogiBoard*>(_board)->DoubleMove(_oldX, _oldY, _lionFirstMove.first, _lionFirstMove.second, x, y))
						{
							if (engine != nullptr && engine->IsActive())
							{
								std::dynamic_pointer_cast<WbEngine>(engine)->DoubleMove(_oldX, _board->GetHeight() - _oldY,
									_lionFirstMove.first, _board->GetHeight() - _lionFirstMove.second, x, _board->GetHeight() - y);
							}
							FinishMove(x, y);
						}
					}
				}
				else
				{
					if (PossibleMove(x, y))
					{
						_lionSecondMove = { x, y };
						_lionMovedTwice = true;
						for (int index = _moves.size() - 1; index >= 0; index--)
						{
							if (!EngineOutputHandler::IsLionMove(_currentPiece, _lionSecondMove.first, _lionSecondMove.second, x, y) ||
								abs(_moves[index].first - x) > 1 || abs(_moves[index].second - y) > 1)
							{
								_moves.erase(_moves.begin() + index);
							}
						}
						this->repaint();
					}
				}
			}
			else if (_preparedToShoot && !_pieceShotOnce && PossibleShoot(x, y) &&
                (_currentPiece->Type == ExtensiveFog || _currentPiece->Type == HolyLight))
			{
				if (_lionMovedTwice)
				{
					KoShogiBoard* ksBoard = dynamic_cast<KoShogiBoard*>(_board);
					ksBoard->DoubleMove(_oldX, _oldY, _lionFirstMove.first, _lionFirstMove.second, _lionSecondMove.first, _lionSecondMove.second);
					Shoot(x, y);
					FinishMove(x, y);
				}
				else
				{
					_firstShoot = { x, y };
					_preparedToShoot = false;
					_pieceShotOnce = true;
					_shoots.clear();
					repaint();
				}
			}
			else if (PossibleMove(x, y) &&
                (_currentPiece->Type == ExtensiveFog || _currentPiece->Type == HolyLight))
			{
				KoShogiBoard* ksBoard = dynamic_cast<KoShogiBoard*>(_board);
				_shoots = ksBoard->GetShoots(_currentPiece, x, y);
				if (!_lionMovedTwice && !_shoots.empty())
				{
					_lionSecondMove = { x, y };
					_lionMovedTwice = true;
					_preparedToShoot = true;
					_board->RemoveMove(_lionFirstMove.first, _lionFirstMove.second);
					repaint();
				}
				else
				{
					ksBoard->DoubleMove(_oldX, _oldY, _lionFirstMove.first, _lionFirstMove.second, _lionSecondMove.first, _lionSecondMove.second);
					if (_pieceShotOnce)
					{
						Shoot(_firstShoot.first, _firstShoot.second);
					}
					FinishMove(x, y);
				}
			}
			else if ((_moves.empty() || _lionMovedTwice) && PossibleShoot(x, y) &&
                (_currentPiece->Type == ExtensiveFog || _currentPiece->Type == HolyLight))
			{
				KoShogiBoard *ksBoard = dynamic_cast<KoShogiBoard*>(_board);
				ksBoard->DoubleMove(_oldX, _oldY, _lionFirstMove.first, _lionFirstMove.second, _lionSecondMove.first, _lionSecondMove.second);
				Shoot(_firstShoot.first, _firstShoot.second);
				Shoot(x, y);
				FinishMove(x, y);
			}
			else if (x == _lionFirstMove.first && y == _lionFirstMove.second)
			{
				if (_board->Move(_oldX, _oldY, x, y))
				{
					FinishRelayedMove(p, engine, x, y);
				}
			}
            else if (PossibleMove(x, y) && (_currentPiece->Type == KnightCaptain || _currentPiece->Type == WingedHorse ||
                _currentPiece->Type == DoubleKylin || _currentPiece->Type == DoublePhoenix))
			{
				if (dynamic_cast<ChuShogiBoard*>(_board)->DoubleMove(_oldX, _oldY, _lionFirstMove.first, _lionFirstMove.second, x, y))
				{
					if (engine != nullptr && engine->IsActive())
					{
						std::dynamic_pointer_cast<WbEngine>(engine)->DoubleMove(_oldX, _board->GetHeight() - _oldY,
							_lionFirstMove.first, _board->GetHeight() - _lionFirstMove.second, x, _board->GetHeight() - y);
					}
					FinishMove(x, y);
				}
			}
		}
		else if (isShootingPiece && !_preparedToShoot && PossibleMove(x, y))
		{
			_shoots = dynamic_cast<KoShogiBoard*>(_board)->GetShoots(_currentPiece, x, y);
			if (!_shoots.empty())
			{
				_lionFirstMove = { x, y };
				_preparedToShoot = true;
				_moves.clear();
				_board->RemoveMoves();
				repaint();
			}
			else
			{
				// nothing to shoot from there, so it is an ordinary move like any other
				_board->Move(_oldX, _oldY, x, y);
				FinishRelayedMove(p, engine, x, y);
			}
		}
		else if (isShootingPiece && _preparedToShoot && PossibleShoot(x, y))
		{
			KoShogiBoard* ksBoard = dynamic_cast<KoShogiBoard*>(_board);
            if (_currentPiece->BaseType == FrankishCannon && !_pieceShotOnce)
			{
				if (_shoots.size() > 1)
				{
					_pieceShotOnce = true;
					_firstShoot = { x, y };
					repaint();
				}
				else
				{
					ksBoard->Move(_oldX, _oldY, _lionFirstMove.first, _lionFirstMove.second, false);
					Shoot(x, y);
					FinishMove(x, y);
				}
			}
			else
			{
				ksBoard->Move(_oldX, _oldY, _lionFirstMove.first, _lionFirstMove.second, false);
                if (_currentPiece->BaseType == FrankishCannon && _pieceShotOnce)
				{
					Shoot(_firstShoot.first, _firstShoot.second);
				}
				Shoot(x, y);
				FinishMove(x, y);
			}
		}
		else if (x == _lionFirstMove.first && y == _lionFirstMove.second && _preparedToShoot)
		{
			// the shot was offered and declined by re-clicking the destination: still a move
			_board->Move(_oldX, _oldY, _lionFirstMove.first, _lionFirstMove.second, false);
			FinishRelayedMove(p, engine, x, y);
		}
		else if (_board->Move(_oldX, _oldY, x, y))
		{
            const char promotion = CheckPromotion(p, x, y);
			// svengine refuses the Heavenly Tetrarch's three squares sideways, which its own rules allow
			const bool slip = _board->GetData(x, y) == std::nullopt || _currentPiece->Type == HeavenlyTetrarch && abs(_oldX - x) == 3 && _oldY == y;
			if (engine != nullptr && engine->IsActive() && !(slip && GiveTenjikuPosition(engine, _currentPlayer == White ? Black : White, true)))
			{
                if (engine->GetType() == USI)
					engine->Move(_board->GetWidth() - _oldX, _oldY, _board->GetWidth() - x, y, promotion);
				else
					engine->Move(_oldX, EngineOutputHandler::EngineRank(_gameVariant, _board->GetHeight(), _oldY),
					             x, EngineOutputHandler::EngineRank(_gameVariant, _board->GetHeight(), y),
					             EngineOutputHandler::PromotionFor(engine, _board, _gameVariant, x, y, promotion));
			}
			if (_board->GetData(x, y) != std::nullopt)
			{
                EngineOutputHandler::AddMove(_board, _gameVariant, _board->GetData(x, y)->BaseType, _oldX, _oldY, x, y, promotion, p != std::nullopt ? 'x' : ' ');
			}
			FinishMove(x, y);
		}
	}
	else if (x == _oldX && y == _oldY && _lionMovedTwice && _lionSecondMove.first != -1 && abs(_lionSecondMove.first - x) < 2 && abs(_lionSecondMove.second - y) < 2)
	{
		if (dynamic_cast<MakaDaiDaiShogiBoard*>(_board)->TripleMove(_oldX, _oldY, _lionFirstMove.first, _lionFirstMove.second, _lionSecondMove.first, _lionSecondMove.second, x, y))
		{
			if (engine != nullptr && engine->IsActive())
			{
				std::dynamic_pointer_cast<WbEngine>(engine)->TripleMove(_oldX, _board->GetHeight() - _oldY,
					_lionFirstMove.first, _board->GetHeight() - _lionFirstMove.second,
					_lionSecondMove.first, _board->GetHeight() - _lionSecondMove.second,
					x, _board->GetHeight() - y);
			}
			FinishMove(x, y);
		}
	}
	else if (x == _oldX && y == _oldY && _lionMovedOnce && abs(_lionFirstMove.first - x) <= 2 && abs(_lionFirstMove.second - y) <= 2 &&
        (_currentPiece->Type == KnightCaptain || _currentPiece->Type == ExtensiveFog || _currentPiece->Type == HolyLight ||
        _currentPiece->Type == DoubleKylin || _currentPiece->Type == DoublePhoenix || _currentPiece->Type == WingedHorse))
	{
		if (dynamic_cast<ChuShogiBoard*>(_board)->DoubleMove(_oldX, _oldY, _lionFirstMove.first, _lionFirstMove.second, x, y))
		{
			if (engine != nullptr && engine->IsActive())
			{
				std::dynamic_pointer_cast<WbEngine>(engine)->DoubleMove(_oldX, _board->GetHeight() - _oldY, _lionFirstMove.first, _board->GetHeight() - _lionFirstMove.second, x, _board->GetHeight() - y);
			}
            EngineOutputHandler::AddMove(_board, _gameVariant, _board->GetData(x, y)->Type, _oldX, _oldY, _lionFirstMove.first, _lionFirstMove.second, x, y);
			FinishMove(x, y);
		}
	}
	else if (x == _oldX && y == _oldY && _lionMovedOnce && abs(_lionFirstMove.first - x) < 2 && abs(_lionFirstMove.second - y) < 2)
	{
		if (dynamic_cast<ChuShogiBoard*>(_board)->DoubleMove(_oldX, _oldY, _lionFirstMove.first, _lionFirstMove.second, x, y))
		{
			if (engine != nullptr && engine->IsActive() && !GiveTenjikuPosition(engine, _currentPlayer == White ? Black : White, true))
			{
				std::dynamic_pointer_cast<WbEngine>(engine)->DoubleMove(_oldX, _board->GetHeight() - _oldY, _lionFirstMove.first, _board->GetHeight() - _lionFirstMove.second, x, _board->GetHeight() - y);
			}
            EngineOutputHandler::AddMove(_board, _gameVariant, _board->GetData(x, y)->Type, _oldX, _oldY, _lionFirstMove.first, _lionFirstMove.second, x, y);
			FinishMove(x, y);
		}
	}
    else if (p != std::nullopt && p->Colour == _currentPlayer)
	{
		_currentPiece = _board->GetData(x, y);
		_oldX = x;
		_oldY = y;
		_board->GetMoves(p, x, y);
		_preparedToShoot = false;
		_shoots.clear();
		_moves = _board->Moves();
		// A capture on the second square may jump, but only as the first step of a longer move
		std::erase_if(_moves, [this](const std::pair<int, int>& t) { return IsPathBlocked(t.first, t.second) &&
			(_board->GetData(t.first, t.second) == std::nullopt || abs(t.first - _oldX) > 2 || abs(t.second - _oldY) > 2); });
		CancelLionMove();
        if (_gameVariant != ShoShogi && _gameVariant != ChuShogi && _gameVariant != DaiShogi && _gameVariant != TenjikuShogi &&
            _gameVariant != DaiDaiShogi && _gameVariant != MakaDaiDaiShogi && _gameVariant != KoShogi && _gameVariant != TaiShogi)
		{
			// CalculateCheck erases from _moves, so walk a copy of it
			for (const auto& [mx, my] : std::vector(_moves))
			{
				EngineOutputHandler::CalculateCheck(_board, _currentPlayer, _moves, x, y, mx, my);
			}
		}
		if (_gameVariant == Sittuyin)
		{
			// A promotion may not threaten anything, so drop the promotion moves that would put the
			// General next to an enemy piece or leave the opponent in check. Ordinary pawn moves
			// stay: only the promotion carries this restriction.
			SittuyinBoard* sBoard = dynamic_cast<SittuyinBoard*>(_board);
			for (int index = static_cast<int>(_moves.size()) - 1; index >= 0; index--)
			{
				const std::pair<int, int> t = _moves[index];
				if (sBoard->IsPromotionMove(x, y, t.first, t.second) && sBoard->PromotionThreatens(x, y, t.first, t.second))
				{
					_board->RemoveMove(t.first, t.second);
					_moves.erase(_moves.begin() + index);
				}
			}
		}
        if (_gameVariant == Xiangqi || (_gameVariant == Janggi && dynamic_cast<XiangqiBoard*>(_board)->AreTwoKingsLookingOnEachOther()))
        {
            std::ranges::for_each(_moves, [this, x, y](std::pair<int, int> t)
            {
	            EngineOutputHandler::CalculateXiangqiCheck(_board, _moves, x, y, t.first, t.second);
            });
        }
        if (_gameVariant == OmegaChess)
        {
            std::ranges::for_each(_moves, [this](std::pair<int, int> t)
            {
	            if (t.second == 0 && t.first >= 1 && t.first <= _board->GetWidth() - 2 ||
		            t.second == _board->GetHeight() - 1 && t.first >= 1 && t.first <= _board->GetWidth() - 2 ||
		            t.first == 0 && t.second >= 1 && t.second <= _board->GetHeight() - 2 ||
		            t.first == _board->GetWidth() - 1 && t.second >= 1 && t.second <= _board->GetHeight() - 2)
	            {
		            _board->RemoveMove(t.first, t.second);
		            EngineOutputHandler::RemoveMove(_moves, t.first, t.second);
	            }
            });
        }
        this->repaint();
	}
}

// Finish a plain displacement that was completed outside the main move branch below: promote,
// tell the engine, record it. Ko Shogi's shooting pieces and the roaming assault each reach
// FinishMove down a branch of their own, and every one of those dropped the engine relay - the
// GUI moved the piece and the engine, never told whose turn it now was, simply sat there.
// `captured` is the destination occupant read before the move; the piece has already moved.
void VBoard::FinishRelayedMove(const std::optional<Piece>& captured, const std::shared_ptr<Engine>& engine, int x, int y)
{
	const char promotion = CheckPromotion(captured, x, y);
	const bool burnt = _board->GetData(x, y) == std::nullopt;
	if (engine != nullptr && engine->IsActive() && !(burnt && GiveTenjikuPosition(engine, _currentPlayer == White ? Black : White, true)))
	{
		engine->Move(_oldX, _board->GetHeight() - _oldY, x, _board->GetHeight() - y, promotion);
	}
	if (_board->GetData(x, y) != std::nullopt)
	{
		EngineOutputHandler::AddMove(_board, _gameVariant, _board->GetData(x, y)->BaseType, _oldX, _oldY, x, y,
			promotion, captured != std::nullopt ? 'x' : ' ');
	}
	FinishMove(x, y);
}

// svengine's Tenjiku does not keep to its own rules beside a Fire Demon: a Lion that takes one step there survives, and one that
// burns after two captures leaves the first piece standing. So after such a move it is given the position instead of the move.
bool VBoard::GiveTenjikuPosition(const std::shared_ptr<Engine>& engine, PieceColour toMove, bool go) const
{
	const auto wb = std::dynamic_pointer_cast<WbEngine>(engine);
	if (_gameVariant != TenjikuShogi || wb == nullptr || !wb->IsActive() || !wb->GetOption("shogivar") || !wb->GetOption("setboard")) return false;
	wb->SetFEN(EngineOutputHandler::GetFenFromBoard(_board, _gameVariant, toMove).toStdString());
	if (go) wb->Move();
	return true;
}

// The Lion Dog, the Teaching King and the Furious Fiend slide, so a piece in the way stops them. Within two squares the Fiend jumps like a Lion.
bool VBoard::IsPathBlocked(int x, int y) const
{
	const int dx = x - _oldX, dy = y - _oldY, steps = std::max(abs(dx), abs(dy));
	if (_currentPiece == std::nullopt || _currentPiece->Type != LionDog && _currentPiece->Type != TeachingKing &&
		(_currentPiece->Type != FuriousFiend || steps <= 2)) return false;
	for (int i = 1; i < steps; i++)
	{
		if (_board->GetData(_oldX + dx * i / steps, _oldY + dy * i / steps) != std::nullopt) return true;
	}
	return false;
}

// Whether the piece on (x, y) could never move again, even on an empty board. That is what makes a promotion compulsory.
bool VBoard::IsStranded(int x, int y) const
{
	const std::unique_ptr<Board> empty(_board->Clone());
	for (int i = 0; i < empty->GetWidth(); i++)
	{
		for (int j = 0; j < empty->GetHeight(); j++)
		{
			if (i != x || j != y) empty->SetData(i, j, std::nullopt);
		}
	}
	empty->GetMoves(empty->GetData(x, y), x, y);
	return empty->Moves().empty();
}

// Was this player's previous move the one that brought the current piece into the promotion zone?
bool VBoard::HasJustEnteredZone() const
{
	if (_fenHistory.size() < 2) return false;
	const BoardSnapshot& previous = _fenHistory[_fenHistory.size() - 2]; // what this player left behind last time
	return previous.sideToMove != _currentPlayer && previous.path.size() > 1 && previous.path.back() == std::pair(_oldX, _oldY) &&
		!EngineOutputHandler::IsInsidePromotionZone(_gameVariant, _currentPlayer, previous.path.front().second);
}

char VBoard::CheckPromotion(const std::optional<Piece>& p, int x, int y)
{
	char promotion = ' ';
	if (_gameVariant == GrandeAcedrex)
	{
		if (_currentPiece->Type == Pawn &&
			((y == 11 && _currentPiece->Colour == Black) ||
				(y == 0 && _currentPiece->Colour == White)))
		{
			switch (x)
			{
			case 0:
			case 11:
				promotion = 'r';
				_board->Promote(x, y, Rook);
				break;
			case 1:
			case 10:
				promotion = 'l';
				_board->Promote(x, y, Lion);
				break;
			case 2:
			case 9:
				promotion = 'u';
				_board->Promote(x, y, Unicorn);
				break;
			case 3:
			case 8:
				promotion = 'g';
				_board->Promote(x, y, Giraffe);
				break;
			case 4:
			case 7:
				promotion = 'c';
				_board->Promote(x, y, Bishop);
				break;
			default:
				promotion = 'a';
				_board->Promote(x, y, Aanca);
				break;
			}
		}
	}
	else if (_gameVariant == GrandChess)
    {
        GrandChessBoard* gcBoard = dynamic_cast<GrandChessBoard*>(_board);
        auto capturedPieces = gcBoard->GetCapturedPieces(_currentPlayer == White ? Black : White);
        if (_currentPiece->Type == Pawn && !capturedPieces.empty() &&
            ((y >= 7 && _currentPiece->Colour == Black) ||
            (y <= 2 && _currentPiece->Colour == White)))
        {
            PromotionDialog* pd = new PromotionDialog(this);
            pd->SetEnabled(Rook, std::ranges::find(capturedPieces, Rook) != std::end(capturedPieces));
            pd->SetEnabled(Knight, std::ranges::find(capturedPieces, Knight) != std::end(capturedPieces));
            pd->SetEnabled(Bishop, std::ranges::find(capturedPieces, Bishop) != std::end(capturedPieces));
            pd->SetEnabled(Queen, std::ranges::find(capturedPieces, Queen) != std::end(capturedPieces));
            pd->SetEnabled(Archbishop, std::ranges::find(capturedPieces, Archbishop) != std::end(capturedPieces));
            pd->SetEnabled(Chancellor, std::ranges::find(capturedPieces, Chancellor) != std::end(capturedPieces));
            pd->SetEnabled(Champion, false);
            pd->SetEnabled(Wizard, false);
			pd->SetEnabled(Nightrider, false);
			if (pd->exec() == QDialog::Accepted)
            {
                const PieceType pt = pd->GetChosenPiece();
                promotion = EngineOutputHandler::ChessPieceChar(pt);
                _board->Promote(x, y, pt);
                gcBoard->RemoveCapturedPiece(pt, _currentPlayer);
            }
            else if (y == 9 || y == 0)
            {
                promotion = EngineOutputHandler::ChessPieceChar(capturedPieces[0]);
                _board->Promote(x, y, capturedPieces[0]);
                gcBoard->RemoveCapturedPiece(capturedPieces[0], _currentPlayer);
            }
        }
    }
    else if (_gameVariant == OmegaChess)
    {
        if (_currentPiece->Type == Pawn &&
            ((y == 10 && _currentPiece->Colour == Black) ||
            (y == 1 && _currentPiece->Colour == White)))
        {
            PromotionDialog* pd = new PromotionDialog(this);
			pd->SetEnabled(Nightrider, false);
			if (pd->exec() == QDialog::Accepted)
            {
                const PieceType pt = pd->GetChosenPiece();
                promotion = EngineOutputHandler::ChessPieceChar(pt);
                _board->Promote(x, y, pt);
            }
            else
            {
                promotion = 'q';
                _board->Promote(x, y, Queen);
            }
        }
    }
	else if (_gameVariant == MusketeerChess)
	{
		if (_currentPiece->Type == Pawn &&
			((y == 8 && _currentPiece->Colour == Black) ||
			(y == 1 && _currentPiece->Colour == White)))
		{
			PromotionDialog* pd = new PromotionDialog(this);
			pd->SetEnabled(Nightrider, false);
			if (pd->exec() == QDialog::Accepted)
			{
				const PieceType pt = pd->GetChosenPiece();
				promotion = EngineOutputHandler::ChessPieceChar(pt);
				_board->Promote(x, y, pt);
			}
			else
			{
				promotion = 'q';
				_board->Promote(x, y, Queen);
			}
		}
		// A Musketeer piece that just gated in behind the moving piece rides along on the same move,
		// as "b1c3l". Leave it off and it exists on our board only, so every later move of it is an
		// illegal move to the engine. A pawn promotion cannot gate, so the two never collide.
		else if (const PieceType gated = dynamic_cast<MusketeerChessBoard*>(_board)->GatedPiece; gated != None)
		{
			promotion = EngineOutputHandler::MusketeerPieceChar(gated);
		}
	}
	else if (_gameVariant == SeirawanChess)
	{
		if (_currentPiece->Type == Pawn &&
			((y == _board->GetHeight() - 1 && _currentPiece->Colour == Black) ||
			(y == 0 && _currentPiece->Colour == White)))
		{
			// A pawn may promote to a Hawk or an Elephant here whether or not one is still held -
			// both engines allow it - so the hand is left alone. The letters are the gating ones.
			PromotionDialog* pd = new PromotionDialog(this);
			pd->SetEnabled(Champion, false);
			pd->SetEnabled(Wizard, false);
			pd->SetEnabled(Nightrider, false);
			const PieceType pt = pd->exec() == QDialog::Accepted ? pd->GetChosenPiece() : Queen;
			promotion = EngineOutputHandler::SeirawanPieceChar(pt);
			_board->Promote(x, y, pt);
		}
		// A pawn promotion cannot gate, so the two never collide.
		else
		{
			promotion = CheckGating(_oldX, _oldY);
		}
	}
	else if (_gameVariant == UltimaChess)
	{
		// no promotion
	}
	else if (_gameVariant == GreatChess)
	{
		if (_currentPiece->Type == Pawn &&
			((y == _board->GetHeight() - 1 && _currentPiece->Colour == Black) ||
			(y == 0 && _currentPiece->Colour == White)))
		{
			promotion = 'q';
			_board->Promote(x, y, Queen);
		}
	}
	else if (std::ranges::find(chessVariants, _gameVariant) != std::end(chessVariants))
    {
        if (_currentPiece->Type == Pawn &&
            ((y == _board->GetHeight() - 1 && _currentPiece->Colour == Black) ||
                (y == 0 && _currentPiece->Colour == White)))
        {
            PromotionDialog* pd = new PromotionDialog(this);
            pd->SetEnabled(Champion, false);
            pd->SetEnabled(Wizard, false);
			pd->SetEnabled(Nightrider, _gameVariant == NightriderChess);
			pd->SetEnabled(Falcon, _gameVariant == FalconChess);
			if (_gameVariant == Chess || _gameVariant == NightriderChess || _gameVariant == CrazyHouse ||
				_gameVariant == FalconChess || _gameVariant == MaharajaChess)
            {
                pd->SetEnabled(Archbishop, false);
                pd->SetEnabled(Chancellor, false);
            }
            else if (_gameVariant == JanusChess || _gameVariant == ModernChess)
            {
                pd->SetEnabled(Chancellor, false);
            }
            else if (_gameVariant == ChancellorChess)
            {
                pd->SetEnabled(Archbishop, false);
            }
            if (pd->exec() == QDialog::Accepted)
            {
                const PieceType pt = pd->GetChosenPiece();
                promotion = EngineOutputHandler::ChessPieceChar(pt);
                _board->Promote(x, y, pt);
            }
            else
            {
                promotion = 'q';
                _board->Promote(x, y, Queen);
            }
        }
    }
    else if (_gameVariant == Shatranj)
	{
        if (_currentPiece->Type == Pawn &&
            ((y == _board->GetHeight() - 1 && _currentPiece->Colour == Black) ||
                (y == 0 && _currentPiece->Colour == White)))
		{
			promotion = 'q';
            _board->Promote(x, y);
		}
	}
	else if (_gameVariant == CourierChess)
	{
		if (_currentPiece->Type == Pawn &&
			((y == _board->GetHeight() - 1 && _currentPiece->Colour == Black) ||
				(y == 0 && _currentPiece->Colour == White)))
		{
			promotion = 'f';
			_board->Promote(x, y);
		}
		}
	else if (_gameVariant == Shatar)
	{
		if (_currentPiece->Type == Pawn &&
			((y == _board->GetHeight() - 1 && _currentPiece->Colour == Black) ||
				(y == 0 && _currentPiece->Colour == White)))
		{
			promotion = 'j';
			_board->Promote(x, y);
		}
	}
	else if (_gameVariant == Makruk)
	{
        if (_currentPiece->Type == Pawn &&
            ((y >= 5 && _currentPiece->Colour == Black) ||
                (y <= 2 && _currentPiece->Colour == White)))
		{
			promotion = _currentPlayer == White ? 'M' : 'm';
            _board->Promote(x, y);
		}
	}
	else if (_gameVariant == Sittuyin)
	{
		// A pawn only ever steps diagonally onto an empty square as part of a promotion - its
		// ordinary diagonal move is a capture - so the shape of the move identifies it on its own.
		// mousePressEvent offers none but the legal ones, and the pawn has already moved by now,
		// so there is nothing left to re-check here. Promoting in place never reaches this.
		if (_currentPiece->Type == Pawn && p == std::nullopt &&
			abs(x - _oldX) == 1 && abs(y - _oldY) == 1)
		{
			promotion = 'f';
			_board->Promote(x, y);
		}
	}
	else if (_gameVariant == KyotoShogi)
    {
        if (_currentPiece->Type != King)
        {
            promotion = '+';
            _board->Promote(x, y);
        }
    }
    else if (_gameVariant == MicroShogi)
	{
		// MicroShogiBoard::Move has turned the capturing piece over already
		if (p != std::nullopt && _currentPiece->Type != King) promotion = '+';
	}
    else if (_gameVariant == DaiDaiShogi || _gameVariant == TaiShogi)
	{
        if (!_currentPiece->IsPromoted && p != std::nullopt &&
            dynamic_cast<MakaDaiDaiShogiBoard*>(_board)->PromotesTo(_currentPiece->Type) != None)
		{
			promotion = '+';
            _board->Promote(x, y);
		}
	}
	else if (_gameVariant == MakaDaiDaiShogi)
	{
        if (!_currentPiece->IsPromoted && p != std::nullopt &&
            dynamic_cast<MakaDaiDaiShogiBoard*>(_board)->PromotesTo(_currentPiece->Type) != None)
		{
            if (p->BaseType == Deva)
			{
				promotion = '+';
                _board->Promote(x, y, TeachingKing);
			}
            else if (p->BaseType == DarkSpirit)
			{
				promotion = '+';
                _board->Promote(x, y, BuddhistSpirit);
			}
            else
			{
				promotion = '+';
                _board->Promote(x, y);
			}
		}
	}
	else if (_gameVariant == KoShogi)
	{
		// If the Taoist priest is captured, the drum and banner can no longer promote.
        if (dynamic_cast<KoShogiBoard*>(_board)->IsTaoistPriestCaptured() && (_currentPiece->Type == Flag || _currentPiece->Type == Drum))
		{
		}
        else if (_currentPiece->Type != King && _currentPiece->Type != Lion &&
                 _currentPiece->Type != Bishop && !_currentPiece->IsPromoted && p != std::nullopt &&
			     ((y >= 13 && _currentPiece->Colour == Black) || (y <= 5 && _currentPiece->Colour == White)))
		{
            if (p->Type == King || p->Type == Prince || p->Type == MiddleTroop || p->Type == Flag || p->Type == Drum)
			{
				promotion = '+';
                _board->Promote(x, y);
			}
            else if (std::ranges::find(StepMovers, _currentPiece->Type) != std::end(StepMovers))
			{
                if (p->Type == Lion || p->Type == RisingDragon || p->Type == RoamingAssault || p->Type == Thunderclap)
				{
					promotion = '+';
                    _board->Promote(x, y);
				}
			}
            else if (_currentPiece->Type == Knight)
			{
                if (p->Type == FrankishCannon)
				{
					promotion = '+';
                    _board->Promote(x, y);
				}
			}
            else if (p->IsPromoted || AskForPromotion())
			{
				promotion = '+';
                _board->Promote(x, y);
			}
			else
			{
				promotion = '=';
			}
			// When the clerk promotes to master at arms, all the allied advance and rear guards promote as well, while any enemy poison flame dies.
            if (promotion == '+' && _currentPiece->BaseType == Kylin && _currentPiece->Type == DoubleKylin)
			{
				const auto aguards = EngineOutputHandler::GetPieceLocations(_board, AdvanceGuard, _currentPlayer);
				for (const auto& aguard : aguards)
				{
                    _board->Promote(aguard.first, aguard.second);
				}
				const auto rguards = EngineOutputHandler::GetPieceLocations(_board, RearGuard, _currentPlayer);
				for (const auto& rguard : rguards)
				{
                    _board->Promote(rguard.first, rguard.second);
				}
				const auto pfLocations = EngineOutputHandler::GetPieceLocations(_board, PoisonFlame, _currentPlayer == White ? Black : White);
				for (const auto& pfLocation : pfLocations)
				{
					_board->SetData(pfLocation.first, pfLocation.second, std::nullopt);
				}
			}
		}
	}
	else if (_board->GetData(x, y) == std::nullopt)
	{
		// burnt beside a Fire Demon: nothing left to promote
	}
	else if (std::ranges::find(shogiVariants, _gameVariant) != std::end(shogiVariants))
	{
		const bool inZone = EngineOutputHandler::IsInsidePromotionZone(_gameVariant, _currentPlayer, y);
		const bool wasInZone = EngineOutputHandler::IsInsidePromotionZone(_gameVariant, _currentPlayer, _oldY);
		const bool canPromote = EngineOutputHandler::CanBePromoted(_currentPiece, _gameVariant, _oldY, y);
		const bool mustPromote = canPromote && (_gameVariant == ToriShogi || IsStranded(x, y));
		// Chu Shogi: a pawn that did not promote on entering has to wait for the last rank, any other piece
		// may not promote on the very next turn, unless it captures
		const bool hasDeclined = _gameVariant == ChuShogi && wasInZone && (_currentPiece->Type == Pawn || p == std::nullopt && HasJustEnteredZone());
		if (mustPromote || canPromote && !hasDeclined)
		{
			if (mustPromote || AskForPromotion())
			{
				_board->Promote(x, y);
				promotion = '+';
			}
			else
			{
				promotion = '=';
			}
		}
		else if (_gameVariant == ToriShogi && (inZone || wasInZone))
		{
			// svengine wants the "+" here from every piece, even one that has nothing to promote to
			const auto engine = std::dynamic_pointer_cast<WbEngine>(_currentPlayer == White ? _blackEngine : _whiteEngine);
			if (engine != nullptr && engine->GetOption("shogivar")) promotion = '+';
		}
	}
	return promotion;
}

// Seirawan gating. A piece that leaves its own starting square on the back rank may bring a held
// Hawk or Elephant in behind it, onto the square it just left, as part of the same move - and that
// is the only way either of them ever reaches the board. The engines read it as the move with the
// piece letter appended ("b1c3h"), so the letter has to ride along on the move that is relayed:
// without it the gated piece exists on QBoard's board alone and every later move of it comes back
// "Illegal move". Declining is a legal choice, so closing the dialog is not an error.
char VBoard::CheckGating(int x, int y)
{
	SeirawanChessBoard* board = dynamic_cast<SeirawanChessBoard*>(_board);
	if (board == nullptr || _currentPiece == std::nullopt) return ' ';
	// HasMoved is read off the copy taken when the piece was picked up, so it still says what was
	// true before the move. The square is empty by now unless castling put the rook back on it.
	if (_currentPiece->HasMoved || y != board->BackRank(_currentPlayer)) return ' ';
	if (board->GetData(x, y) != std::nullopt) return ' ';
	const std::vector<PieceType> hand = board->GetCapturedPieces(_currentPlayer);
	if (hand.empty()) return ' ';
	PromotionDialog* pd = new PromotionDialog(this);
	for (const PieceType pieceType : { Rook, Knight, Bishop, Queen, Champion, Wizard, Nightrider, Archbishop, Chancellor })
	{
		pd->SetEnabled(pieceType, std::ranges::find(hand, pieceType) != std::end(hand));
	}
	if (pd->exec() != QDialog::Accepted) return ' ';
	const PieceType gated = pd->GetChosenPiece();
	if (!board->Gate(x, y, gated, _currentPlayer)) return ' ';
	return EngineOutputHandler::SeirawanPieceChar(gated);
}

bool VBoard::event(QEvent* event)
{
	if (event->type() == QEvent::HoverMove && std::ranges::find(shogiVariants, _gameVariant) != std::end(shogiVariants))
	{
		const QHoverEvent* hoverEvent = dynamic_cast<QHoverEvent*>(event);
		const int w = this->size().width() / _board->GetWidth();
		const int h = this->size().height() / _board->GetHeight();
        const int x = static_cast<int>(hoverEvent->position().x()) / w;
        const int y = static_cast<int>(hoverEvent->position().y()) / h;
		if (x < _board->GetWidth() && y < _board->GetHeight() && (x != _px || y != _py))
		{
			_px = x;
			_py = y;
			const std::optional<Piece> p = _board->GetData(x, y);
			if (p != std::nullopt)
			{
				_attackers = _board->GetAttackers(x, y);
				_defenders = _board->GetDefenders(x, y);
			}
			else
			{
				_attackers.clear();
				_defenders.clear();
			}
			this->repaint();
		}
	}
	return QWidget::event(event); // Call base class implementation
}

Board* VBoard::GetBoard() const
{
	return _board;
}

GameVariant VBoard::GetGameVariant() const
{
	return _gameVariant;
}

void VBoard::SetGameVariant(GameVariant gameVariant)
{
	_lastMovePath.clear();
	if (_whiteEngine != nullptr)
	{
		_whiteEngine->SetActive(false);
	}
	if (_blackEngine != nullptr)
	{
		_blackEngine->SetActive(false);
	}
	_currentPiece = std::nullopt;
	_moves.clear();
	_shoots.clear();
	_attackers.clear();
	_defenders.clear();
	_gameVariant = gameVariant;
	int s = 66;
	switch (_gameVariant)
	{
	case Chess:
		_board = new ChessBoard();
		break;
    case CapablancaChess:
        _board = new CapablancaChessBoard();
        break;
    case GothicChess:
        _board = new GothicChessBoard();
        break;
    case JanusChess:
        _board = new JanusChessBoard();
        break;
    case GrandChess:
        _board = new GrandChessBoard();
        break;
    case OmegaChess:
        _board = new OmegaChessBoard();
        break;
	case NightriderChess:
		_board = new NightriderChessBoard();
		break;
	case CourierChess:
        _board = new CourierChessBoard();
        break;
    case ChancellorChess:
        _board = new ChancellorChessBoard();
        break;
    case ModernChess:
        _board = new ModernChessBoard();
        break;
	case MusketeerChess:
		_board = new MusketeerChessBoard();
		break;
	case SeirawanChess:
		_board = new SeirawanChessBoard();
		break;
	case CrazyHouse:
		_board = new CrazyHouseBoard();
		break;
	case GrandeAcedrex:
        _board = new GrandeAcedrexBoard();
        break;
	case AmazonChess:
		_board = new AmazonChessBoard();
		break;
	case AtomicChess:
		_board = new AtomicChessBoard();
		break;
	case CylinderChess:
		_board = new CylinderChessBoard();
		break;
	case FalconChess:
		_board = new FalconChessBoard();
		break;
	case EmbassyChess:
		_board = new EmbassyChessBoard();
		break;
	case MaharajaChess:
		_board = new MaharajaChessBoard();
		break;
	case GreatChess:
		_board = new GreatChessBoard();
		break;
	case UltimaChess:
		_board = new UltimaChessBoard();
		break;
	case KnightmateChess:
		_board = new KnightmateChessBoard();
		break;
	case Shogi:
		_board = new ShogiBoard();
		break;
	case ShoShogi:
		_board = new ShogiBoard();
		dynamic_cast<ShogiBoard*>(_board)->SetDrops(false);
		break;
	case ChuShogi:
		_board = new ChuShogiBoard();
		break;
	case DaiShogi:
		s = 60;
		_board = new DaiShogiBoard();
		break;
	case TenjikuShogi:
		s = 56;
		_board = new TenjikuShogiBoard();
		break;
	case DaiDaiShogi:
		s = 52;
		_board = new DaiDaiShogiBoard();
		break;
	case MakaDaiDaiShogi:
		s = 48;
		_board = new MakaDaiDaiShogiBoard();
		break;
	case KoShogi:
		s = 48;
		_board = new KoShogiBoard();
		break;
	case TaiShogi:
		s = 36;
		_board = new TaiShogiBoard();
		break;
	case MicroShogi:
        _board = new MicroShogiBoard();
        break;
    case KyotoShogi:
        _board = new KyotoShogiBoard();
        break;
    case MiniShogi:
		_board = new MiniShogiBoard();
		break;
	case JudkinShogi:
		_board = new JudkinShogiBoard();
		break;
    case WhaleShogi:
        _board = new WhaleShogiBoard();
        break;
    case ToriShogi:
        _board = new ToriShogiBoard();
        break;
    case EuroShogi:
        _board = new EuroShogiBoard();
        break;
    case YariShogi:
        _board = new YariShogiBoard();
        break;
    case HeianShogi:
        _board = new HeianShogiBoard();
        break;
    case HeianDaiShogi:
        _board = new HeianDaiShogiBoard();
        break;
	case CrazyWa:
		_board = new WaShogiBoard();
		break;
	case Xiangqi:
		_board = new XiangqiBoard();
		break;
	case Shatranj:
		_board = new ShatranjBoard();
		break;
	case Makruk:
		_board = new MakrukBoard();
		break;
    case Janggi:
        _board = new JanggiBoard();
        break;
    case Shatar:
        _board = new ShatarBoard();
        break;
	case Sittuyin:
		_board = new SittuyinBoard();
		break;
	}
	ResetHistory(White);
	if (this->_window != nullptr)
	{
		if (!this->_window->isMaximized() && !this->_window->isFullScreen())
		{
			this->_window->resize((_board->GetWidth() + (HasHandPanel() ? 2 : 0)) * s + (HasHandPanel() ? 20 : 0) + 281,
				_board->GetHeight() * s + 101);
		}
		Relayout();
	}
}

void VBoard::Relayout()
{
	QWidget* area = parentWidget();
	if (area == nullptr || _groupBox == nullptr || _textEdit == nullptr || _textEdit2 == nullptr)
	{
		return;
	}
	constexpr int margin = 10;
	constexpr int panelWidth = 250;
	constexpr int clockHeight = 90;
	const int availWidth = area->width() - panelWidth - 3 * margin;
	const int availHeight = area->height() - 2 * margin;
	const bool hand = HasHandPanel() && _hands[0] != nullptr;
	const int cell = std::max(8, std::min(hand ? (availWidth - 2 * margin) / (_board->GetWidth() + 2) : availWidth / _board->GetWidth(),
		availHeight / _board->GetHeight()));
	const int boardWidth = _board->GetWidth() * cell + 1;
	const int boardHeight = _board->GetHeight() * cell + 1;
	const int totalWidth = boardWidth + (hand ? 2 * (cell + margin) : 0);
	const int left = margin + std::max(0, (availWidth - totalWidth) / 2);
	const int top = margin + std::max(0, (availHeight - boardHeight) / 2);
	const int boardLeft = left + (hand ? cell + margin : 0);
	setGeometry(boardLeft, top, boardWidth, boardHeight);
	for (HandPanel* panel : _hands)
	{
		if (panel != nullptr) panel->setVisible(hand);
	}
	if (hand)
	{
		_hands[0]->setGeometry(left, top, cell, boardHeight);
		_hands[1]->setGeometry(boardLeft + boardWidth + margin, top, cell, boardHeight);
	}
	const int panelX = area->width() - panelWidth - margin;
	const int textHeight = std::max(40, (availHeight - clockHeight - 2 * margin) / 2);
	_groupBox->setGeometry(panelX, margin, panelWidth, clockHeight);
	_textEdit->setGeometry(panelX, margin + clockHeight + margin, panelWidth, textHeight);
	_textEdit2->setGeometry(panelX, margin + clockHeight + 2 * margin + textHeight, panelWidth, textHeight);
}

PieceStyle VBoard::GetPieceStyle() const
{
	return _pieceStyle;
}

void VBoard::SetPieceStyle(PieceStyle pieceStyle)
{
	_pieceStyle = pieceStyle;
}

EngineOutput VBoard::GetEngineOutput() const
{
	return _engineOutput;
}

void VBoard::SetEngineOutput(EngineOutput engineOutput)
{
	_engineOutput = engineOutput;
}

PieceColour VBoard::GetCurrentPlayer() const
{
	return _currentPlayer;
}

void VBoard::SetCurrentPlayer(PieceColour currentPlayer)
{
	_lastMovePath.clear();
	_moves.clear();
	_shoots.clear();
	_handPiece.reset();
	_currentPlayer = currentPlayer;
}

void VBoard::SetTextEdit(QTextEdit* textEdit)
{
	_textEdit = textEdit;
}

void VBoard::SetTextEdit2(QTextEdit* textEdit)
{
	_textEdit2 = textEdit;
}

void VBoard::SetGroupBox(QGroupBox* groupBox)
{
    _groupBox = groupBox;
}

bool VBoard::PossibleMove(int x, int y) const
{
	return std::ranges::any_of(_moves, [x, y](const std::pair<int, int>& p) {return p.first == x && p.second == y;});
}

bool VBoard::PossibleShoot(int x, int y) const
{
	return std::ranges::any_of(_shoots, [x, y](const std::pair<int, int> t) {return t.first == x && t.second == y;});
}

void VBoard::SetMainWindow(QMainWindow *window)
{
	_window = window;
}

void VBoard::SetWhiteEngine(std::shared_ptr<Engine> engine)
{
	_whiteEngine = std::move(engine);
	_whiteEngineBuffer.clear();
}

void VBoard::SetBlackEngine(std::shared_ptr<Engine> engine)
{
	_blackEngine = std::move(engine);
	_blackEngineBuffer.clear();
}

// Hand a loaded or edited position to the engines, and let the one whose turn it is play on from it
void VBoard::GivePosition(const std::string& fen) const
{
	for (const auto& engine : { _blackEngine, _whiteEngine })
	{
		if (engine == nullptr || !engine->IsActive()) continue;
		if (const auto wb = std::dynamic_pointer_cast<WbEngine>(engine); wb != nullptr && !wb->GetOption("setboard"))
		{
			wb->Edit(_board);
			continue;
		}
		engine->SetFEN(fen);
		if (engine == (_currentPlayer == White ? _whiteEngine : _blackEngine)) engine->Move();
	}
}

void VBoard::SetCommunications(Communications* _communications)
{
	_waitForOtherPlayer = _comm != nullptr && _comm->is_listening();
	_comm = _communications;
}

void VBoard::SetWaitForOtherPlayer(bool waitForOtherPlayer)
{
	_waitForOtherPlayer = waitForOtherPlayer;
}

QStatusBar* VBoard::GetStatusBar() const
{
	return _statusBar;
}

void VBoard::SetStatusBar(QStatusBar* statusBar)
{
	_statusBar = statusBar;
}

bool VBoard::GetEditorMode() const
{
	return _editorMode;
}

void VBoard::SetEditorMode(bool editorMode, bool newGameStarted)
{
	if (editorMode)
	{
		if (std::ranges::find(chessVariants, _gameVariant) != std::end(chessVariants))
		{
			dynamic_cast<ChessBoard*>(_board)->SetCastling("-");
			dynamic_cast<ChessBoard*>(_board)->SetEnPassant("-");
		}
		delete _editorBoard;
		_editorBoard = _board->Clone();
		if (_editor == nullptr)
		{
			_editor = new Editor();
		}
		int s;
		switch (_gameVariant)
		{
		case DaiShogi:
			s = 60;
			break;
		case TenjikuShogi:
			s = 56;
			break;
		case DaiDaiShogi:
			s = 52;
			break;
		case MakaDaiDaiShogi:
		case KoShogi:
			s = 48;
			break;
		case TaiShogi:
			s = 36;
			break;
		default:
			s = 66;
			break;
		}
		const int rowCount = _gameVariant == DaiDaiShogi || _gameVariant == MakaDaiDaiShogi || _gameVariant == TaiShogi ?
			11 : ZBoard::GetRowCount(_gameVariant) * 2 + 1;
		_editor->GetBoard()->Setup(_board->GetWidth(), rowCount, _gameVariant, _pieceStyle);
		const QSize dims = _editor->GetBoard()->Dimensions();
		_editor->resize(dims.width() * s + 21, dims.height() * s + 21);
		_editor->Relayout();
	}
    else if (!newGameStarted)
	{
		if (*_board != _editorBoard->GetFEN())
		{
			QMessageBox mb(QMessageBox::Question, "Question", "Do you want to preserve the changes?",
				QMessageBox::Yes | QMessageBox::No);
			const int response = mb.exec();
			if (response == QMessageBox::Yes)
			{
				delete _editorBoard;
				_editorBoard = nullptr;
				ResetHistory(_currentPlayer);
				GivePosition(EngineOutputHandler::GetFenFromBoard(_board, _gameVariant, _currentPlayer).toStdString());
			}
			else
			{
				delete _board;
				_board = _editorBoard;
				_editorBoard = nullptr;
				repaint();
			}
		}
	}
	if (_editor != nullptr)
	{
		_editor->setVisible(editorMode);
	}
	_editorMode = editorMode;
}

bool VBoard::GetHighlightMoves() const
{
	return _highlightMoves;
}

void VBoard::SetHighlightMoves(bool highlightMoves)
{
	_highlightMoves = highlightMoves;
}

bool VBoard::GetHighlightShoots() const
{
	return _highlightShoots;
}

void VBoard::SetHighlightShoots(bool highlightShoots)
{
	_highlightShoots = highlightShoots;
}

bool VBoard::GetHighlightAttackers() const
{
	return _highlightAttackers;
}

void VBoard::SetHighlightAttackers(bool highlightAttackers)
{
	_highlightAttackers = highlightAttackers;
}

bool VBoard::GetHighlightDefenders() const
{
	return _highlightDefenders;
}

void VBoard::SetHighlightDefenders(bool highlightDefenders)
{
	_highlightDefenders = highlightDefenders;
}

bool VBoard::GetHighlightLastMoves() const
{
	return _highlightLastMoves;
}

void VBoard::SetHighlightLastMoves(bool highlightLastMoves)
{
	_highlightLastMoves = highlightLastMoves;
}

bool VBoard::GetTimerState() const
{
    return _timerState;
}

void VBoard::SetTimerState(bool timerState)
{
    _timerState = timerState;
}

std::vector<std::pair<QString, QBrush*>> VBoard::ColorTable()
{
	return {
		{ "LightSquareColor", &_lightSquareColor },
		{ "DarkSquareColor", &_darkSquareColor },
		{ "MoveColor", &_moveColor },
		{ "CaptureColor", &_captureColor },
		{ "NullMoveColor", &_nullMoveColor },
		{ "CastlingColor", &_castlingColor },
		{ "EnPasantColor", &_enPasantColor },
		{ "ShootingColor", &_shootingColor },
		{ "AttackerColor", &_attackerColor },
		{ "DefenderColor", &_defenderColor },
		{ "LastMoveColor", &_lastMoveColor },
		{ "CheckColor", &_checkColor },
		{ "CheckmateColor", &_checkmateColor },
		{ "StalemateColor", &_stalemateColor },
		{ "FrozenColor", &_frozenColor },
		{ "ThunderclapMoveColor", &_thunderclapMoveColor },
		{ "HeavenlyTetrarchMoveColor", &_heavenlyTetrarchMoveColor },
		{ "MusketeerBackRankColor", &_musketeerBackRankColor },
		{ "ShogiRelayMoveColor", &_shogiRelayMoveColor },
		{ "ShogiRelayCaptureColor", &_shogiRelayCaptureColor }
	};
}

// GetColors() returns a QMap, which sorts alphabetically; this keeps the ColorTable() order
// for anything that shows the colours to the user.
QStringList VBoard::ColorOrder()
{
	QStringList keys;
	for (const auto& [key, brush] : ColorTable())
		keys << key;
	return keys;
}

QMap<QString, QBrush> VBoard::GetColors()
{
	QMap<QString, QBrush> colors;
	for (const auto& [key, brush] : ColorTable())
		colors.insert(key, *brush);
	return colors;
}

void VBoard::SetColors(const QMap<QString, QBrush>& colors)
{
	// Unknown or missing keys are left alone, so a hand-edited ini can override just one
	// colour and the rest keep their built-in defaults.
	for (const auto& [key, brush] : ColorTable())
	{
		const auto it = colors.constFind(key);
		if (it != colors.constEnd())
			*brush = *it;
	}
	update();
}

bool VBoard::CheckRepetition(int oldX, int oldY, int newX, int newY)
{
	// Repetition rule
	Board *board = _board->Clone();
	board->Move(oldX, oldY, newX, newY);
	int repetitions = 0;
	for (auto& _whiteMove : _fenHistory)
	{
		if (*board == _whiteMove.fen)
		{
			repetitions++;
		}
	}
	delete board;
	if (repetitions >= 4)
	{
		QMessageBox::warning(this, "Warning", "Repetition rule violated.\nPlease make another move.");
		return true;
	}
	return false;
}

void VBoard::ReportInfo(const QString& buf, const QString& infoStr, QTextEdit* textEdit, LogLevel logLevel)
{
	switch (logLevel)
	{
	case LogLevel::Info:
		QMessageBox::information(this, infoStr, buf);
		break;
	case LogLevel::Warning:
		QMessageBox::warning(this, infoStr, buf);
		break;
	case LogLevel::Error:
		QMessageBox::critical(this, infoStr, buf);
		break;
	}
	Logger::writeToLog(buf, logLevel);
	textEdit->setText(buf);
}

void VBoard::whiteEngineReadyReadStandardOutput()
{
	if (_whiteEngine == nullptr || !_whiteEngine->IsActive()) return;
	QProcess* p = dynamic_cast<QProcess*>(sender());
	if (p == nullptr) return;
	_whiteEngineBuffer.append(p->readAllStandardOutput());
	const qsizetype nl = EngineOutputHandler::CutAtLastCompleteMove(_whiteEngineBuffer);
	if (nl == -1) return; // no complete line yet — wait for the rest
	const QByteArray buf = _whiteEngineBuffer.left(nl + 1);
	_whiteEngineBuffer.remove(0, nl + 1);
	if (buf.contains("Illegal move"))
	{
		PreviewPosition(nullptr); // the rollback belongs to the game, not to the position on show
        EngineOutputHandler::RollbackIllegalMove(_gameVariant, _board, _fenHistory);
		// An engine only echoes the move back, which says nothing about why it refused. Report the
		// position the move was made from as well, so the two boards can be compared afterwards.
		ReportInfo(buf + "\nPosition: " + QByteArray::fromStdString(_board->GetFEN()) + " b",
			"Illegal move", _textEdit2, LogLevel::Error);
        this->repaint();
        this->_statusBar->showMessage("Black move");
		_currentPlayer = Black;
		return;
	}
	if (buf.contains("tellusererror"))
	{
		ReportInfo(buf, "tellusererror", _textEdit2, LogLevel::Error);
		return;
	}
	if (buf.contains("telluser"))
	{
		ReportInfo(buf, "telluser", _textEdit2, LogLevel::Info);
		return;
	}
	if (buf.contains("tellall"))
	{
		ReportInfo(buf, "tellall", _textEdit2, LogLevel::Info);
		return;
	}
	if (buf.contains("tellopponent"))
	{
		ReportInfo(buf, "tellopponent", _textEdit2, LogLevel::Info);
		return;
	}
	if (buf.contains("askuser"))
	{
		if (_whiteEngine->GetType() != XBoard) return;
		QString str = buf.mid(buf.indexOf("askuser") + QString("askuser").length()).trimmed();
		QStringList parts = str.split(' ');
		if (parts.size() < 2) return;
		const QString& reptag = parts.first();
		const QString& message = parts.sliced(1).join(' ');
		bool ok;
		QString text = QInputDialog::getText(this, message, reptag, QLineEdit::Normal,	"", &ok);
		if (ok)
		{
			dynamic_cast<WbEngine*>(_whiteEngine.get())->SendString((reptag + " " + text).toLatin1());
		}
		return;
	}
	if (EngineResigns(buf, _whiteEngine))
	{
		this->_statusBar->showMessage("Game over");
		QMessageBox::information(this, "Game over", "White engine resigns - Black wins");
		return;
	}
	if (buf.contains("offer draw"))
	{
		this->_statusBar->showMessage("Game over");
		QMessageBox::information(this, "Draw", "");
		return;
	}
	if (buf.contains("bestmove win"))
	{
		this->_statusBar->showMessage("Game over");
		QMessageBox::information(this, "Game over", "White engine declares a win");
		return;
	}
	const QByteArray moveArray = EngineOutputHandler::ExtractMove(buf, _whiteEngine->GetType(), _gameVariant, _board);
	if (!moveArray.isEmpty()) PreviewPosition(nullptr); // the move is played on the game, not on the position on show
	// Read the king off the board before ReadStandardOutput moves it: an "O-O" reply names no
	// squares, and the opponent has to be told the king's own from-to.
	const Move castling = moveArray.contains("O-O")
		? EngineOutputHandler::CastlingToMove(moveArray, _board, White)
		: Move{ .x1 = -1, .y1 = -1, .x2 = -1, .y2 = -1 };
	EngineOutputHandler::ReadStandardOutput(buf, _whiteEngine, _board, _textEdit2, _gameVariant, _engineOutput, White);
	RecordEngineMove(moveArray, castling, _whiteEngine, White);
	// Anything else an engine says - its features, its thinking, the "setup" Nebiyu puts before its move
	// in Ultima - leaves the turn where it is.
	if (moveArray.isEmpty())
	{
		this->repaint();
		return;
	}
	PushHistory(Black);
	_currentPlayer = Black;
	const bool resync = _gameVariant == TenjikuShogi && !_lastMovePath.empty() && (_lastMovePath.size() > 2 ||
		_board->GetData(_lastMovePath.back().first, _lastMovePath.back().second) == std::nullopt);
	if (resync) GiveTenjikuPosition(_whiteEngine, Black, false);
	if (_blackEngine != nullptr && _blackEngine->IsActive() && !(resync && GiveTenjikuPosition(_blackEngine, Black, true)) &&
		!EngineOutputHandler::RelayMove(_blackEngine, moveArray, castling, _board, _gameVariant)) return;
	this->_statusBar->showMessage("Black move");
	this->repaint();
	AnnounceLostKing();
}

void VBoard::whiteEngineReadyReadStandardError() const
{
	QProcess* process = dynamic_cast<QProcess*>(sender());
	const QByteArray buf = process->readAllStandardError();
	if (!buf.isEmpty())
	{
		Logger::writeToLog("Error while running process " + process->program(), LogLevel::Error);
		Logger::writeToLog(buf, LogLevel::Error);
		EngineOutputHandler::ReadStandardError(buf, this->_textEdit2);
	}
}

void VBoard::blackEngineReadyReadStandardOutput()
{
	if (_blackEngine == nullptr || !_blackEngine->IsActive()) return;
	QProcess *p = dynamic_cast<QProcess*>(sender());
	if (p == nullptr) return;
	_blackEngineBuffer.append(p->readAllStandardOutput());
	const qsizetype nl = EngineOutputHandler::CutAtLastCompleteMove(_blackEngineBuffer);
	if (nl == -1) return; // no complete line yet — wait for the rest
	const QByteArray buf = _blackEngineBuffer.left(nl + 1);
	_blackEngineBuffer.remove(0, nl + 1);
	if (buf.contains("Illegal move"))
	{
		PreviewPosition(nullptr); // the rollback belongs to the game, not to the position on show
		EngineOutputHandler::RollbackIllegalMove(_gameVariant, _board, _fenHistory);
		// An engine only echoes the move back, which says nothing about why it refused. Report the
		// position the move was made from as well, so the two boards can be compared afterwards.
		ReportInfo(buf + "\nPosition: " + QByteArray::fromStdString(_board->GetFEN()) + " w",
			"Illegal move", _textEdit, LogLevel::Error);
        this->repaint();
        this->_statusBar->showMessage(_gameVariant == Xiangqi || _gameVariant == Janggi ? "Red move" : "White move");
		_currentPlayer = White;
		return;
	}
	if (buf.contains("tellusererror"))
	{
		ReportInfo(buf, "tellusererror", _textEdit, LogLevel::Error);
		return;
	}
	if (buf.contains("telluser"))
	{
		ReportInfo(buf, "telluser", _textEdit, LogLevel::Info);
		return;
	}
	if (buf.contains("tellall"))
	{
		ReportInfo(buf, "tellall", _textEdit, LogLevel::Info);
		return;
	}
	if (buf.contains("tellopponent"))
	{
		ReportInfo(buf, "tellopponent", _textEdit, LogLevel::Info);
		return;
	}
	if (buf.contains("askuser"))
	{
		if (_blackEngine->GetType() != XBoard) return;
		QString str = buf.mid(buf.indexOf("askuser") + QString("askuser").length()).trimmed();
		QStringList parts = str.split(' ');
		if (parts.size() < 2) return;
		const QString& reptag = parts.first();
		const QString& message = parts.sliced(1).join(' ');
		bool ok;
		QString text = QInputDialog::getText(this, message, reptag, QLineEdit::Normal, "", &ok);
		if (ok)
		{
			dynamic_cast<WbEngine*>(_blackEngine.get())->SendString((reptag + " " + text).toLatin1());
		}
		return;
	}
	if (EngineResigns(buf, _blackEngine))
	{
		this->_statusBar->showMessage("Game over");
		QMessageBox::information(this, "Game over", "Black engine resigns - White wins");
		return;
	}
	if (buf.contains("offer draw"))
	{
		this->_statusBar->showMessage("Game over");
		QMessageBox::information(this, "Draw", "");
		return;
	}
	if (buf.contains("bestmove win"))
	{
		this->_statusBar->showMessage("Game over");
		QMessageBox::information(this, "Game over", "Black engine declares a win");
		return;
	}
	const QByteArray moveArray = EngineOutputHandler::ExtractMove(buf, _blackEngine->GetType(), _gameVariant, _board);
	if (!moveArray.isEmpty()) PreviewPosition(nullptr); // the move is played on the game, not on the position on show
	// See the White handler: the second engine needs coordinates, and they have to be read before
	// ReadStandardOutput moves the king off them.
	const Move castling = moveArray.contains("O-O")
		? EngineOutputHandler::CastlingToMove(moveArray, _board, Black)
		: Move{ .x1 = -1, .y1 = -1, .x2 = -1, .y2 = -1 };
	EngineOutputHandler::ReadStandardOutput(buf, _blackEngine, _board, _textEdit, _gameVariant, _engineOutput, Black);
	RecordEngineMove(moveArray, castling, _blackEngine, Black);
	if (moveArray.isEmpty()) // see the White handler
	{
		this->repaint();
		return;
	}
	PushHistory(White);
	_currentPlayer = White;
	const bool resync = _gameVariant == TenjikuShogi && !_lastMovePath.empty() && (_lastMovePath.size() > 2 ||
		_board->GetData(_lastMovePath.back().first, _lastMovePath.back().second) == std::nullopt);
	if (resync) GiveTenjikuPosition(_blackEngine, White, false);
	if (_whiteEngine != nullptr && _whiteEngine->IsActive() && !(resync && GiveTenjikuPosition(_whiteEngine, White, true)) &&
		!EngineOutputHandler::RelayMove(_whiteEngine, moveArray, castling, _board, _gameVariant)) return;
    this->_statusBar->showMessage(_gameVariant == Xiangqi || _gameVariant == Janggi ? "Red move" : "White move");
	this->repaint();
	AnnounceLostKing();
}

void VBoard::blackEngineReadyReadStandardError() const
{
	QProcess* process = dynamic_cast<QProcess*>(sender());
	const QByteArray buf = process->readAllStandardError();
	if (!buf.isEmpty())
	{
		Logger::writeToLog("Error while running process " + process->program(), LogLevel::Error);
		Logger::writeToLog(buf, LogLevel::Error);
		EngineOutputHandler::ReadStandardError(buf, this->_textEdit);
	}
}

void VBoard::contextMenuEvent(QContextMenuEvent* event)
{
	if (_handPiece != std::nullopt) // right-click puts a picked-up piece back instead of opening the menu
	{
		_handPiece.reset();
		repaint();
		return;
	}
	if (_editorMode) return;

	const int w = this->size().width() / _board->GetWidth();
	const int h = this->size().height() / _board->GetHeight();
	const int x = event->x() / w;
	const int y = event->y() / h;

	if (!HasHandPanel() && _gameVariant != MusketeerChess) return;
	if ((_blackEngine != nullptr && _blackEngine->IsActive() && _currentPlayer == Black) ||
		(_whiteEngine != nullptr && _whiteEngine->IsActive() && _currentPlayer == White)) return;
	if (_gameVariant == MusketeerChess && _currentPlayer == White && dynamic_cast<MusketeerChessBoard*>(_board)->WhitePiecesToPlace == 0) return;
	if (_gameVariant == MusketeerChess && _currentPlayer == Black && dynamic_cast<MusketeerChessBoard*>(_board)->BlackPiecesToPlace == 0) return;

	QMenu menu(this);

	if (_gameVariant == MusketeerChess && _currentPlayer == Black && _musketeerPiece != None)
	{
		const std::string str = StringManager::PieceType2Description(_gameVariant, _musketeerPiece);
		menu.addAction(QString::fromStdString(str));
	}
	else
	{
		const auto cps = dynamic_cast<PieceStorage*>(_board)->GetCapturedPieces(_currentPlayer);
		for (const auto cp : cps)
		{
			const std::string str = StringManager::PieceType2Description(_gameVariant, cp);
			menu.addAction(QString::fromStdString(str));
			// A Kyoto or Micro coin in hand may be dropped on either face, so offer the other one too.
			// The hand stores only one of them, which is half of the legal drops.
			if (const PieceType other = EngineOutputHandler::OtherFace(_gameVariant, cp); other != None)
			{
				menu.addAction(QString::fromStdString(StringManager::PieceType2Description(_gameVariant, other)));
			}
		}
	}

	// Execute the menu at the cursor position
	const QAction* selectedAction = menu.exec(event->globalPos());

	if (selectedAction != nullptr)
	{
		DropPiece(StringManager::Description2PieceType(_gameVariant, selectedAction->text().toStdString()), x, y);
	}
}

// Drop a piece from the side to move's hand on (x, y), if the variant's drop rules allow it.
void VBoard::DropPiece(PieceType newPiece, int x, int y)
{
	if (_board->GetData(x, y) != std::nullopt)
	{
		QMessageBox mb(QMessageBox::Warning, "Illegal drop", "Square is already occupied",
			QMessageBox::Ok, this);
		mb.exec();
		return;
	}
	if (const char* error = DropError(newPiece, x, y))
	{
		QMessageBox mb(QMessageBox::Warning, "Illegal drop", error, QMessageBox::Ok, this);
		mb.exec();
		return;
	}
	if (_gameVariant == Sittuyin)
	{
		if (newPiece == Rook)
		{
			if ((_currentPlayer == White && y != _board->GetHeight() - 1) || (_currentPlayer == Black && y != 0))
			{
				QMessageBox mb(QMessageBox::Warning, "Illegal drop", "Rook can only be placed on the first row",
					QMessageBox::Ok, this);
				mb.exec();
				return;
			}
		}
		else
		{
			bool isValidCell;
			if (_currentPlayer == White)
			{
				isValidCell = y >= _board->GetHeight() - 2 || (y == _board->GetHeight() - 3 && x > 3);
			}
			else
			{
				isValidCell = y <= 1 || (y == 2 && x <= 3);
			}
			if (!isValidCell)
			{
				QMessageBox mb(QMessageBox::Warning, "Illegal drop", "Piece cannot be placed on this square",
					QMessageBox::Ok, this);
				mb.exec();
				return;
			}
		}
	}
	if (_gameVariant == MusketeerChess)
	{
		if ((_currentPlayer == White && y != _board->GetHeight() - 1) || (_currentPlayer == Black && y != 0))
		{
			QMessageBox mb(QMessageBox::Warning, "Illegal drop", "Pieces can only be placed on the first row",
				QMessageBox::Ok, this);
			mb.exec();
			return;
		}
		if ((x == _board->GetWidth() - 1 || x == 0) && _board->GetData(4, y) != std::nullopt)
		{
			QMessageBox mb(QMessageBox::Warning, "Illegal drop", "Piece cannot be places on Rook file because another piece has been placed on the King file",
				QMessageBox::Ok, this);
			mb.exec();
			return;
		}
		if (x == 4 && (_board->GetData(_board->GetWidth() - 1, y) != std::nullopt || _board->GetData(0, y) != std::nullopt))
		{
			QMessageBox mb(QMessageBox::Warning, "Illegal drop", "Piece cannot be places on King file because another piece has been placed on the Rook file",
				QMessageBox::Ok, this);
			mb.exec();
			return;
		}
	}
	_board->SetData(x, y, Piece(newPiece, _currentPlayer));
	// On the board a Yari rook is "Y" and a tokin may be "+P", but a drop takes one letter: "R", and "A" in Micro
	const char sc = newPiece == YariRook ? 'R' : newPiece == Tokin ? (_gameVariant == MicroShogi ? 'A' : 'T') : _board->GetStringCode(x, y)[0];
	const std::shared_ptr<Engine> engine = _currentPlayer == White ? _blackEngine : _whiteEngine;
	if (engine != nullptr && engine->IsActive() && _gameVariant != MusketeerChess)
	{
            if (engine->GetType() == USI)
			engine->Move(sc, '*', _board->GetWidth() - x, y, ' ');
		else
			engine->Move(sc, '@', x, _board->GetHeight() - y, ' ');
	}
	EngineOutputHandler::AddMove(_board, _gameVariant, newPiece, sc, '*', x, y, ' ', ' ');
	auto* store = dynamic_cast<PieceStorage*>(_board);
	// A Kyoto or Micro coin is held under one face; dropping the other face spends the same coin.
	if (!store->RemoveCapturedPiece(newPiece, _currentPlayer))
	{
		store->RemoveCapturedPiece(EngineOutputHandler::OtherFace(_gameVariant, newPiece), _currentPlayer);
	}
	if (_gameVariant == MusketeerChess)
	{
		if (_currentPlayer == White)
		{
			dynamic_cast<MusketeerChessBoard*>(_board)->WhitePiecesToPlace--;
			if (dynamic_cast<MusketeerChessBoard*>(_board)->WhitePiecesToPlace >= 0)
			{
				if (_blackEngine != nullptr && _blackEngine->IsActive()) return;
			}
			_musketeerPiece = newPiece;
		}
		else
		{
			dynamic_cast<MusketeerChessBoard*>(_board)->BlackPiecesToPlace--;
			if (dynamic_cast<MusketeerChessBoard*>(_board)->BlackPiecesToPlace >= 0)
			{
				if (_whiteEngine != nullptr && _whiteEngine->IsActive()) return;
			}
		}
	}
	FinishMove(x, y, true);
}
