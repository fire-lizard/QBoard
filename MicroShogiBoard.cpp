#include "MicroShogiBoard.h"

MicroShogiBoard::MicroShogiBoard()
{
    _width = 4;
    _height = 5;
    MicroShogiBoard::Initialize();
}

MicroShogiBoard::~MicroShogiBoard()
{
}

void MicroShogiBoard::Initialize()
{
    _moveCount = 0;
    _capturedPieces.clear();
    for (int i = 0; i < _width; i++)
    {
        for (int j = 0; j < _height; j++)
        {
            if (_initialSetup[j][i] != None)
            {
                SetData(i, j, Piece(_initialSetup[j][i], j < 2 ? Black : White));
            }
            else
            {
                SetData(i, j, std::nullopt);
            }
        }
    }
}

Board* MicroShogiBoard::Clone()
{
    MicroShogiBoard *cb = new MicroShogiBoard();
    for (int i = 0; i < GetWidth(); i++)
    {
        for (int j = 0; j < GetHeight(); j++)
        {
            const std::optional<Piece> p = GetData(i, j);
            cb->SetData(i, j, p != std::nullopt ? std::make_optional<Piece>(p->Type, p->Colour) : std::nullopt);
        }
    }
    for (const auto& capturedPiece: _capturedPieces)
    {
        cb->AddCapturedPiece(capturedPiece.second, capturedPiece.first);
    }
    cb->SetMoveCount(_moveCount);
    return cb;
}

std::string MicroShogiBoard::GetStringCode(int x, int y) const
{
    if (GetData(x, y) != std::nullopt && GetData(x, y)->Type == Tokin) return "+B";
    return KyotoShogiBoard::GetStringCode(x, y);
}

bool MicroShogiBoard::Move(int oldX, int oldY, int newX, int newY, bool cl)
{
    const PieceType destPieceType = GetData(newX, newY) != std::nullopt ? GetData(newX, newY)->Type : None;
    const bool result = ShogiBoard::Move(oldX, oldY, newX, newY, cl);
    if (result && destPieceType != None)
    {
        Promote(newX, newY);
    }
    return result;
}

PieceType MicroFlip(PieceType pieceType)
{
    switch (pieceType)
    {
    case Rook:
        return Gold;
    case Gold:
        return Rook;
    case Bishop:
        return Tokin;
    case Tokin:
        return Bishop;
    case Lance:
        return Silver;
    case Silver:
        return Lance;
    case Knight:
        return Pawn;
    case Pawn:
        return Knight;
    default:
        return None;
    }
}

void MicroShogiBoard::Promote(int x, int y, PieceType pt)
{
    if (GetData(x, y) != std::nullopt)
    {
        const PieceType pieceType = MicroFlip(_data[x][y]->Type);
        if (pieceType != None)
        {
            _data[x][y]->Type = pieceType;
        }
    }
}
