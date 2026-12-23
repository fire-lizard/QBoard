#pragma once
#include <map>
#include "Board.h"

class ShatranjBoard : public Board
{
public:
	ShatranjBoard();
	~ShatranjBoard() override;
	void Initialize() override;
	Board* Clone() override;
    void Promote(int x, int y, PieceType pt = None) override;
    void GetMoves(const std::optional<Piece>& piece, int x, int y) override;
	std::string GetStringCode(int x, int y) const override;
	virtual void WriteMove(PieceType pieceType, int x1, int y1, int x2, int y2, char promotion, bool capture);
	std::string GetPGN();

protected:
	virtual char PgnLetter(PieceType pieceType) const;

	std::string _pgn;

private:
	const std::map<PieceType, char> _pieceToPGN = {
		{Pawn, 'P'},
		{Rook, 'R'},
		{Knight, 'N'},
		{Bishop, 'B'},
        {Archbishop, 'A'},
        {Chancellor, 'C'},
        {Falcon, 'F'},
        {Queen, 'Q'},
        {King, 'K'},
        {Champion, 'C'},
        {Wizard, 'W'},
		{Nightrider, 'N'},
		{Silver, 'M'},
		{Amazon, 'G'},
		{Withdrawer, 'W'},
		{LongLeaper, 'L'},
		{Coordinator, 'C'},
		{Immobilizer, 'I'},
		{Chameleon, 'X'}
	};

	PieceType _initialSetup[8][8] = {
		{ Rook, Knight, Bishop, King, Queen, Bishop, Knight, Rook },
		{ Pawn, Pawn, Pawn, Pawn, Pawn, Pawn, Pawn, Pawn },
		{ None, None, None, None, None, None, None, None },
		{ None, None, None, None, None, None, None, None },
		{ None, None, None, None, None, None, None, None },
		{ None, None, None, None, None, None, None, None },
		{ Pawn, Pawn, Pawn, Pawn, Pawn, Pawn, Pawn, Pawn },
		{ Rook, Knight, Bishop, King, Queen, Bishop, Knight, Rook }
	};
};

