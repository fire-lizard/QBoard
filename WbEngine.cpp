#include "WbEngine.h"
#include <QRegularExpression>

WbEngine::WbEngine()
{
}

WbEngine::~WbEngine()
{
	Quit();
}

EngineProtocol WbEngine::GetType()
{
	return XBoard;
}

void WbEngine::SetEngineDepth(int engineDepth)
{
    _engineDepth = engineDepth;
    if (_process != nullptr && _process->processId() > 0 && _process->state() != QProcess::ProcessState::NotRunning && _useEngineDepth)
    {
        WriteToProcess("sd " + QByteArray::number(_engineDepth) + "\n");
    }
}

void WbEngine::SetEngineTime(int engineTime)
{
	_engineTime = engineTime;
	if (_process != nullptr && _process->processId() > 0 && _process->state() != QProcess::ProcessState::NotRunning && _useEngineTime)
	{
		WriteToProcess("st " + QByteArray::number(_engineTime) + "\n");
	}
}

void WbEngine::SetFEN(std::string fen)
{
	_fen = std::move(fen);
	if (_setboard)
	{
		// Without "force" the engines disagree about what comes next: some start thinking at once, others
		// wait for a "go" even after the next move. Now they all wait for the "go" that Move() or Send() gives.
		WriteToProcess(QByteArray::fromStdString("force\nsetboard " + EngineLetters(_fen) + "\n"));
		_forced = true;
	}
	_moves.clear();
}

// For an engine that names a two-sided coin by its front, with a plus for its back: QBoard's letters of the backs, and their fronts
std::pair<QByteArray, QByteArray> WbEngine::Coins() const
{
	if (_variant == "micro_shogi" && (_shogivar || _sjaak)) return { "RLNAT", "GSPBB" };
	if (_variant == "kyotoshogi" && _fairy) return { "RBTG", "PSLN" };
	return {};
}

// A position the way this engine reads it, where that is not QBoard's own
std::string WbEngine::EngineLetters(const std::string& fen) const
{
	// Nebiyu crashes, or takes the move number for the half-move clock, unless it gets both. QBoard writes both for chess only.
	static const QRegularExpression oneNumber(R"(( [wb](?: -)*)(?: \d+)?\s*$)");
	if (_nebiyu) return QString::fromStdString(fen).replace(oneNumber, "\\1 0 1").toStdString();
	const bool yari = _variant == "yarishogi" && !_shogivar;
	const auto [backs, fronts] = Coins();
	if (!yari && backs.isEmpty()) return fen;
	const size_t end = std::min(fen.find(' '), fen.size());
	std::string result;
	bool inHand = false;
	for (const char c : fen.substr(0, end))
	{
		if (c == '[') inHand = true;
		if (yari) // only svengine calls the Yari rook "Y"
		{
			result.push_back(c == 'Y' ? 'R' : c == 'y' ? 'r' : c);
			continue;
		}
		if (inHand && c == '+') continue;
		if (!std::isalpha(static_cast<unsigned char>(c)))
		{
			result.push_back(c);
			continue;
		}
		const char lowerCase = c & 0x20;
		const char upper = c & ~0x20;
		const qsizetype back = backs.indexOf(upper);
		const char front = back != -1 ? fronts[back] : upper;
		if (!inHand && back != -1) result.push_back('+');
		result.push_back(front | lowerCase);
		// In Micro svengine only drops the faces it is told of, and takes both off once one of them is used
		if (const qsizetype face = inHand && _shogivar ? QByteArray("GSPB").indexOf(front) : -1; face != -1)
		{
			result.push_back("RLNA"[face] | lowerCase);
		}
	}
	return result + fen.substr(end);
}

void WbEngine::Edit(const Board* board) const
{
	PieceColour pieceColour = White;
	WriteToProcess("edit\n");
	WriteToProcess("#\n");
	for (int j = 0; j < board->GetHeight(); j++)
	{
		for (int i = 0; i < board->GetWidth(); i++)
		{
			std::optional<Piece> p = board->GetData(i, j);
			if (p != std::nullopt)
			{
				const char letter = i + 97;
				const int number = board->GetHeight() - j;
                const PieceColour newPieceColour = p->Colour;
				std::string str;
				if (newPieceColour != pieceColour)
				{
					WriteToProcess("c\n");
					pieceColour = newPieceColour;
				}
                str += board->GetStringCode(i, j);
				str.push_back(letter);
				str += std::to_string(number);
				str.push_back('\n');
				WriteToProcess(QByteArray::fromStdString(str));
			}
		}
	}
	WriteToProcess(".\n");
}

void WbEngine::StartGame(QString variant)
{
	_moves.clear();
	_variant = variant;
	_forced = false;
    WriteToProcess("xboard\n");
    WriteToProcess("protover 2\n");
	WriteToProcess("new\n");
	if (variant != "")
	{
        const QString str = "variant " + variant + "\n";
        WriteToProcess(str.toLatin1());
	}
	if (_useEngineDepth)
	{
		WriteToProcess("sd " + QByteArray::number(_engineDepth) + "\n");
	}
	if (_useEngineTime)
	{
		WriteToProcess("st " + QByteArray::number(_engineTime) + "\n");
	}
}

void WbEngine::SetMemory(int memorySize)
{
	const QString memoryStr = "memory " + QString::number(_memorySize) + "\n";
	WriteToProcess(memoryStr.toLatin1());
	_memorySize = memorySize;
}

void WbEngine::Move()
{
	_textEdit->setText("");
	WriteToProcess("go\n");
	_forced = false;
}

void WbEngine::Move(QByteArray moveStr)
{
	Send(AddMove(std::move(moveStr)));
}

// Pass on the opponent's move, for the engine to answer
void WbEngine::Send(const QByteArray& move)
{
	_textEdit->setText("");
	WriteToProcess(move + (_forced ? "\ngo\n" : "\n"));
	_forced = false;
}

void WbEngine::Move(signed char x1, signed char y1, signed char x2, signed char y2, char promotion)
{
	Send(AddMove(x1, y1, x2, y2, promotion));
}

void WbEngine::DoubleMove(signed char x1, signed char y1, signed char x2, signed char y2, signed char x3, signed char y3)
{
	Send(AddMove(x1, y1, x2, y2, x3, y3));
}

void WbEngine::TripleMove(signed char x1, signed char y1, signed char x2, signed char y2, signed char x3, signed char y3, signed char x4, signed char y4)
{
	Send(AddMove(x1, y1, x2, y2, x3, y3, x4, y4));
}

void WbEngine::SendString(const QByteArray& str) const
{
	WriteToProcess(str + "\n");
}

QByteArray WbEngine::AddMove(QByteArray moveStr)
{
	if (_usermove)
	{
		moveStr = "usermove " + moveStr;
	}
	_moves.push_back(moveStr);
	return moveStr;
}

QByteArray WbEngine::AddMove(signed char x1, signed char y1, signed char x2, signed char y2, char promotion)
{
	QByteArray moveStr;
	if (_usermove)
	{
		moveStr += "usermove ";
	}
	if (y1 == '@')
	{
		// Only svengine drops a back by its own letter, the others want "+S@" for Micro's lance
		const auto [backs, fronts] = Coins();
		if (const qsizetype back = _shogivar ? -1 : backs.indexOf(x1); back != -1)
		{
			moveStr.push_back('+');
			x1 = fronts[back];
		}
		moveStr.push_back(x1);
		moveStr.push_back(y1);
		moveStr.push_back(static_cast<char>(x2 + 97));
		moveStr.push_back(QString::number(y2)[0].toLatin1());
		if (y2 >= 10) moveStr.push_back(QString::number(y2)[1].toLatin1());
	}
	else if (x1 == x2 && y1 == y2 && promotion == ' ')
	{
		// Same square and nothing else to say: a pass. With a promotion piece it is Sittuyin's
		// in-place promotion instead, which has to keep its coordinates ("d5d5f", not "@@@@f").
		moveStr += "@@@@";
	}
	else if (y1 <= 25 || y2 <= 25)
	{
		moveStr.push_back(static_cast<char>(x1 < 30 ? x1 + 97 : x1));
		moveStr.push_back(QString::number(y1)[0].toLatin1());
		if (y1 >= 10) moveStr.push_back(QString::number(y1)[1].toLatin1());
		moveStr.push_back(static_cast<char>(x2 < 30 ? x2 + 97 : x2));
		moveStr.push_back(QString::number(y2)[0].toLatin1());
		if (y2 >= 10) moveStr.push_back(QString::number(y2)[1].toLatin1());
	}
	else
	{
		moveStr.push_back(x1);
		moveStr.push_back(y1);
		moveStr.push_back(x2);
		moveStr.push_back(y2);
	}
    if (promotion == 'n' || promotion == 'b' || promotion == 'r' || promotion == 'q' ||
		promotion == 'j' || promotion == 'f' || promotion == 'a' || promotion == 'c' ||
		promotion == 'w' || promotion == 'm' || promotion == 'M' || promotion == '+' || promotion == '-' ||
		promotion == 'd' || promotion == 'e' || promotion == 'h' || promotion == 'l' ||
		promotion == 's' || promotion == 'u')
	{
		moveStr.push_back(promotion);
	}
	_moves.push_back(moveStr);
	return moveStr;
}

QByteArray WbEngine::AddMove(signed char x1, signed char y1, signed char x2, signed char y2, signed char x3, signed char y3)
{
	QByteArray moveStr;
	moveStr += "usermove ";
	if (y1 <= 25 || y2 <= 25)
	{
		moveStr.push_back(static_cast<char>(x1 < 30 ? x1 + 97 : x1));
		moveStr.push_back(QString::number(y1)[0].toLatin1());
		if (y1 >= 10) moveStr.push_back(QString::number(y1)[1].toLatin1());
		moveStr.push_back(static_cast<char>(x2 < 30 ? x2 + 97 : x2));
		moveStr.push_back(QString::number(y2)[0].toLatin1());
		if (y2 >= 10) moveStr.push_back(QString::number(y2)[1].toLatin1());
	}
	else
	{
		moveStr.push_back(x1);
		moveStr.push_back(y1);
		moveStr.push_back(x2);
		moveStr.push_back(y2);
	}
	moveStr.push_back(',');
	if (y2 <= 25 || y3 <= 25)
	{
		moveStr.push_back(static_cast<char>(x2 < 30 ? x2 + 97 : x2));
		moveStr.push_back(QString::number(y2)[0].toLatin1());
		if (y2 >= 10) moveStr.push_back(QString::number(y2)[1].toLatin1());
		moveStr.push_back(static_cast<char>(x3 < 30 ? x3 + 97 : x3));
		moveStr.push_back(QString::number(y3)[0].toLatin1());
		if (y3 >= 10) moveStr.push_back(QString::number(y3)[1].toLatin1());
	}
	else
	{
		moveStr.push_back(x2);
		moveStr.push_back(y2);
		moveStr.push_back(x3);
		moveStr.push_back(y3);
	}
	_moves.push_back(moveStr);
	return moveStr;
}

QByteArray WbEngine::AddMove(signed char x1, signed char y1, signed char x2, signed char y2, signed char x3, signed char y3, signed char x4, signed char y4)
{
	QByteArray moveStr;
	moveStr += "usermove ";
	if (y1 <= 25 || y2 <= 25)
	{
		moveStr.push_back(static_cast<char>(x1 < 30 ? x1 + 97 : x1));
		moveStr.push_back(QString::number(y1)[0].toLatin1());
		if (y1 >= 10) moveStr.push_back(QString::number(y1)[1].toLatin1());
		moveStr.push_back(static_cast<char>(x2 < 30 ? x2 + 97 : x2));
		moveStr.push_back(QString::number(y2)[0].toLatin1());
		if (y2 >= 10) moveStr.push_back(QString::number(y2)[1].toLatin1());
	}
	else
	{
		moveStr.push_back(x1);
		moveStr.push_back(y1);
		moveStr.push_back(x2);
		moveStr.push_back(y2);
	}
	moveStr.push_back(',');
	if (y2 <= 25 || y3 <= 25)
	{
		moveStr.push_back(static_cast<char>(x2 < 30 ? x2 + 97 : x2));
		moveStr.push_back(QString::number(y2)[0].toLatin1());
		if (y2 >= 10) moveStr.push_back(QString::number(y2)[1].toLatin1());
		moveStr.push_back(static_cast<char>(x3 < 30 ? x3 + 97 : x3));
		moveStr.push_back(QString::number(y3)[0].toLatin1());
		if (y3 >= 10) moveStr.push_back(QString::number(y3)[1].toLatin1());
	}
	else
	{
		moveStr.push_back(x2);
		moveStr.push_back(y2);
		moveStr.push_back(x3);
		moveStr.push_back(y3);
	}
	moveStr.push_back(',');
	if (y3 <= 25 || y4 <= 25)
	{
		moveStr.push_back(static_cast<char>(x3 < 30 ? x3 + 97 : x3));
		moveStr.push_back(QString::number(y3)[0].toLatin1());
		if (y3 >= 10) moveStr.push_back(QString::number(y3)[1].toLatin1());
		moveStr.push_back(static_cast<char>(x4 < 30 ? x4 + 97 : x4));
		moveStr.push_back(QString::number(y4)[0].toLatin1());
		if (y4 >= 10) moveStr.push_back(QString::number(y4)[1].toLatin1());
	}
	else
	{
		moveStr.push_back(x3);
		moveStr.push_back(y3);
		moveStr.push_back(x4);
		moveStr.push_back(y4);
	}
	_moves.push_back(moveStr);
	return moveStr;
}

void WbEngine::SetOption(const std::string& name, bool value)
{
	if (name == "setboard") _setboard = value;
	if (name == "memory") _memory = value;
	if (name == "usermove") _usermove = value;
	if (name == "shogivar") _shogivar = value;
	if (name == "sjaak") _sjaak = value;
	if (name == "fairy") _fairy = value;
	if (name == "nebiyu") _nebiyu = value;
}

bool WbEngine::GetOption(const std::string& name) const
{
	if (name == "setboard") return _setboard;
	if (name == "memory") return _memory;
	if (name == "usermove") return _usermove;
	if (name == "shogivar") return _shogivar;
	if (name == "sjaak") return _sjaak;
	if (name == "fairy") return _fairy;
	if (name == "nebiyu") return _nebiyu;
	return false;
}
