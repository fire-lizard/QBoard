#pragma once
#include <QMenu>
#include <QStatusBar>
#include <QPainter>
#include <QMouseEvent>
#include <QGroupBox>
#include <QInputDialog>
#include "mainwindow.h"
#include "TaiShogiBoard.h"
#include "KoShogiBoard.h"
#include "GothicChessBoard.h"
#include "JanusChessBoard.h"
#include "ChancellorChessBoard.h"
#include "ModernChessBoard.h"
#include "GrandChessBoard.h"
#include "OmegaChessBoard.h"
#include "NightriderChessBoard.h"
#include "AmazonChessBoard.h"
#include "AtomicChessBoard.h"
#include "CylinderChessBoard.h"
#include "FalconChessBoard.h"
#include "EmbassyChessBoard.h"
#include "MaharajaChessBoard.h"
#include "GreatChessBoard.h"
#include "UltimaChessBoard.h"
#include "KnightmateChessBoard.h"
#include "CourierChessBoard.h"
#include "MusketeerChessBoard.h"
#include "SeirawanChessBoard.h"
#include "CrazyHouseBoard.h"
#include "GrandeAcedrexBoard.h"
#include "JanggiBoard.h"
#include "ShatarBoard.h"
#include "MicroShogiBoard.h"
#include "JudkinShogiBoard.h"
#include "WhaleShogiBoard.h"
#include "ToriShogiBoard.h"
#include "EuroShogiBoard.h"
#include "YariShogiBoard.h"
#include "HeianShogiBoard.h"
#include "WaShogiBoard.h"
#include "TenjikuShogiBoard.h"
#include "MakrukBoard.h"
#include "SittuyinBoard.h"
#include "promotiondialog.h"
#include "EngineOutputHandler.h"
#include "graphicsmanager.h"
#include "editor.h"
#include "Logger.h"

class VBoard;

// A side's pieces in hand, beside the board. VBoard does the painting and the clicks.
class HandPanel : public QWidget
{
public:
	HandPanel(VBoard* vboard, PieceColour colour, QWidget* parent) : QWidget(parent), _vboard(vboard), _colour(colour) {}

protected:
	void paintEvent(QPaintEvent*) override;
	void mousePressEvent(QMouseEvent* event) override;

private:
	VBoard* _vboard;
	PieceColour _colour;
};

class VBoard : public QWidget
{
	Q_OBJECT
	friend class HandPanel;
public:
	explicit VBoard(QWidget *parent = nullptr);
	~VBoard() override;
	Board* GetBoard() const;
	GameVariant GetGameVariant() const;
	void SetGameVariant(GameVariant gameVariant);
	PieceStyle GetPieceStyle() const;
	void SetPieceStyle(PieceStyle pieceStyle);
	EngineOutput GetEngineOutput() const;
	void SetEngineOutput(EngineOutput engineOutput);
	PieceColour GetCurrentPlayer() const;
	void SetCurrentPlayer(PieceColour currentPlayer);
	void SetTextEdit(QTextEdit *textEdit);
    void SetTextEdit2(QTextEdit *textEdit);
    void SetGroupBox(QGroupBox *groupBox);
	void SetMainWindow(QMainWindow *window);
	void SetWhiteEngine(std::shared_ptr<Engine> engine);
	void SetBlackEngine(std::shared_ptr<Engine> engine);
	void GivePosition(const std::string& fen) const;
	void SetCommunications(Communications* communications);
	void SetWaitForOtherPlayer(bool waitForOtherPlayer);
	QStatusBar* GetStatusBar() const;
	void SetStatusBar(QStatusBar* statusBar);
	bool GetEditorMode() const;
    void SetEditorMode(bool editorMode, bool newGameStarted = false);
	bool GetHighlightMoves() const;
	void SetHighlightMoves(bool highlightMoves);
	bool GetHighlightShoots() const;
	void SetHighlightShoots(bool highlightShoots);
	bool GetHighlightAttackers() const;
	void SetHighlightAttackers(bool highlightAttackers);
	bool GetHighlightDefenders() const;
	void SetHighlightDefenders(bool highlightDefenders);
	bool GetHighlightLastMoves() const;
	void SetHighlightLastMoves(bool highlightLastMoves);
    bool GetTimerState() const;
    void SetTimerState(bool timerState);
	QMap<QString, QBrush> GetColors();
	void SetColors(const QMap<QString, QBrush>& colors);
	QStringList ColorOrder();
	void Relayout();
	const std::vector<BoardSnapshot>& GetHistory() const;
	void ResetHistory(PieceColour sideToMove);
	void PushHistory(PieceColour sideToMove);
	bool AnnounceLostKing();
	void PreviewPosition(const BoardSnapshot* snapshot);

protected:
	void contextMenuEvent(QContextMenuEvent* event) override;

	bool event(QEvent* event) override;

	void paintEvent(QPaintEvent*) override;

	void mousePressEvent(QMouseEvent* event) override;

private:
	bool CheckRepetition(int oldX, int oldY, int newX, int newY);
    char CheckPromotion(const std::optional<Piece>& p, int x, int y);
	bool IsStranded(int x, int y) const;
	bool HasJustEnteredZone() const;
	bool IsPathBlocked(int x, int y) const;
	bool GiveTenjikuPosition(const std::shared_ptr<Engine>& engine, PieceColour toMove, bool go) const;
	char CheckGating(int x, int y);
	bool PossibleMove(int x, int y) const;
	bool PossibleShoot(int x, int y) const;
	bool EngineResigns(const QByteArray& buf, const std::shared_ptr<Engine>& engine) const;
	bool AskForPromotion();
	void Shoot(int x, int y);
	void FinishMove(int x, int y, bool drop = false);
	void FinishRelayedMove(const std::optional<Piece>& captured, const std::shared_ptr<Engine>& engine, int x, int y);
	void CancelLionMove();
	void ReportInfo(const QString& buf, const QString& infoStr, QTextEdit* textEdit, LogLevel logLevel);
	void DrawLastMove(QPainter& painter, int w, int h) const;
	void RecordEngineMove(const QByteArray& moveArray, const Move& castling, const std::shared_ptr<Engine>& engine, PieceColour colour);
	std::string LastMoveText() const;
	std::vector<std::pair<QString, QBrush*>> ColorTable();
	static void DrawArrow(QPainter& painter, std::vector<QLineF> legs, const QColor& colour, int w, int h);
	bool HasHandPanel() const;
	bool CanUseHand() const;
	bool CheckHandPiece();
	std::vector<std::pair<PieceType, int>> HandTiles(PieceColour colour) const;
	void PaintHand(QWidget* panel, PieceColour colour);
	void HandClick(QWidget* panel, PieceColour colour, QMouseEvent* event);
	void DropPiece(PieceType newPiece, int x, int y);
	const char* DropError(PieceType type, int x, int y) const;
	bool KingAttacked(Board* board, PieceColour colour) const;
	bool HasLegalMove(Board* position, PieceColour colour) const;
	void UpdateKingStatus();

	Board *_board;
	Board *_editorBoard = nullptr;
	PieceColour _currentPlayer = White;
	PieceStyle _pieceStyle = European;
	EngineOutput _engineOutput = Verbose;
	std::optional<Piece> _currentPiece;
	std::optional<Piece> _handPiece; // picked up from a hand panel, waiting for a square
	HandPanel* _hands[2] = {}; // Black's on the left, White's on the right
	int _oldX = -1;
	int _oldY = -1;
	int _px = -1;
	int _py = -1;
	std::vector<std::pair<int, int>> _moves;
	std::vector<std::pair<int, int>> _shoots;
	std::vector<std::pair<int, int>> _attackers;
	std::vector<std::pair<int, int>> _defenders;
	std::vector<BoardSnapshot> _fenHistory;
	// The game itself, while an earlier position is being shown instead (see PreviewPosition)
	bool _previewing = false;
	BoardSnapshot _live;
	QStatusBar *_statusBar = nullptr;
	QTextEdit *_textEdit = nullptr;
	QTextEdit *_textEdit2 = nullptr;
    QGroupBox *_groupBox = nullptr;
	QMainWindow *_window = nullptr;
	GameVariant _gameVariant = Chess;
	std::shared_ptr<Engine> _whiteEngine = nullptr;
	std::shared_ptr<Engine> _blackEngine = nullptr;
	Editor *_editor = nullptr;
	PieceType _musketeerPiece = None;
	bool _editorMode = false;
	bool _lionMovedOnce = false;
	bool _lionMovedTwice = false;
	bool _preparedToShoot = false;
	bool _pieceShotOnce = false;
	std::pair<int, int> _firstShoot = { -1, -1 };
	std::pair<int, int> _lionFirstMove = { -1, -1 };
	std::pair<int, int> _lionSecondMove = { -1, -1 };
	std::vector<std::pair<int, int>> _tcMoves;
	std::vector<std::pair<int, int>> _lastMovePath;
	std::vector<std::pair<int, int>> _pendingShoots;
	std::vector<std::pair<int, int>> _lastShoots;
	bool _highlightMoves = true;
	bool _highlightShoots = true;
	bool _highlightAttackers = false;
	bool _highlightDefenders = false;
	bool _highlightLastMoves = true;
    bool _timerState = false;
	Communications* _comm = nullptr;
	bool _waitForOtherPlayer = false;
	// Engine stdout arrives in arbitrary pipe chunks; accumulate and only parse whole lines
	// so a bestmove/move split across two readyRead signals is not silently dropped.
	QByteArray _whiteEngineBuffer;
	QByteArray _blackEngineBuffer;

	QBrush _shogiRelayMoveColor = QColorConstants::Svg::lightgreen;
	QBrush _shogiRelayCaptureColor = QColorConstants::Svg::hotpink;
	QBrush _musketeerBackRankColor = QColorConstants::Svg::wheat;
	QBrush _moveColor = QColorConstants::Svg::cyan;
	QBrush _captureColor = QColorConstants::Svg::red;
	QBrush _nullMoveColor = QColorConstants::Svg::magenta;
	QBrush _thunderclapMoveColor = QColorConstants::Svg::yellow;
	QBrush _heavenlyTetrarchMoveColor = QColorConstants::Svg::orange;
	QBrush _shootingColor = QColorConstants::Svg::violet;
	QBrush _attackerColor = QColorConstants::Svg::salmon;
	QBrush _defenderColor = QColorConstants::Svg::aquamarine;
	QBrush _castlingColor = QColorConstants::Svg::magenta;
	QBrush _enPasantColor = QColorConstants::Svg::blue;
	QBrush _darkSquareColor = Qt::gray;
	QBrush _lightSquareColor = Qt::NoBrush;
	QBrush _frozenColor = QColorConstants::Svg::lightsteelblue;
	QBrush _lastMoveColor = QColorConstants::Svg::orangered;
	QBrush _checkColor = QColorConstants::Svg::gold;
	QBrush _checkmateColor = QColorConstants::Svg::crimson;
	QBrush _stalemateColor = QColorConstants::Svg::mediumpurple;
	// Side to move's king and the brush for its square (nullptr: not in check and has a move),
	// recomputed only when _kingStatusKey (the position) changes.
	std::string _kingStatusKey;
	std::pair<int, int> _kingSquare = { -1, -1 };
	const QBrush* _kingBrush = nullptr;

public slots :

	void whiteEngineReadyReadStandardOutput();

	void whiteEngineReadyReadStandardError() const;

	void blackEngineReadyReadStandardOutput();

	void blackEngineReadyReadStandardError() const;
};
