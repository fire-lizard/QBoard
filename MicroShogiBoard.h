#pragma once
#include "KyotoShogiBoard.h"

PieceType MicroFlip(PieceType pieceType);

class MicroShogiBoard : public KyotoShogiBoard
{
public:
    MicroShogiBoard();
    ~MicroShogiBoard() override;
    void Initialize() override;
    Board* Clone() override;
    bool Move(int oldX, int oldY, int newX, int newY, bool cl = true) override;
    void Promote(int x, int y, PieceType pt = None) override;
    // Micro Shogi has its own coins and its own engines: its tokin is the back of the bishop, "+B", not Kyoto's "T".
    std::string GetStringCode(int x, int y) const override;

private:

    PieceType _initialSetup[5][4] = {
        { King, Bishop, Gold, Silver },
        { Pawn, None, None, None },
        { None, None, None, None },
        { None, None, None, Pawn },
        { Silver, Gold, Bishop, King }
    };
};
