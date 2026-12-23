#pragma once
#include "ChessBoard.h"

// Ultima, also known as Baroque Chess. Everything but the King and the Pawn moves like a queen, and
// each piece has its own way of capturing, hardly ever by landing on its victim - see Victims.
class UltimaChessBoard : public ChessBoard
{
public:
	UltimaChessBoard();
	~UltimaChessBoard() override;
	void Initialize() override;
	Board* Clone() override;
	void GetMoves(const std::optional<Piece>& piece, int x, int y) override;
	bool Move(int oldX, int oldY, int newX, int newY, bool cl = true) override;
	std::string GetStringCode(int x, int y) const override;
	void WriteMove(PieceType pieceType, int x1, int y1, int x2, int y2, char promotion, bool capture) override;
	bool IsSquareUnderAttack(int x, int y, PieceColour pieceColour) override;
	std::vector<std::pair<int, int>> Victims(int x1, int y1, int x2, int y2) const;

private:
	bool IsEnemy(int x, int y, PieceColour pieceColour, PieceType pieceType = None) const;
	bool IsFrozen(const Piece& piece, int x, int y) const;
	void CheckLine(const Piece& piece, int x, int y, int dx, int dy);

	bool _captured = false; // whether the last move took anything, for the PGN
	PieceType _backRank[8] = { Immobilizer, LongLeaper, Chameleon, King, Withdrawer, Chameleon, LongLeaper, Coordinator };
};
