#pragma once
#include "Engine.h"
#include "Board.h"

class WbEngine : public Engine
{
public:
	WbEngine();
	~WbEngine() override;
    void SetEngineDepth(int engineDepth) override;
	void SetEngineTime(int engineTime) override;
    void SetFEN(std::string fen) override;
	void SetMemory(int memorySize);
	EngineProtocol GetType() override;
	void StartGame(QString variant = "") override;
	void Move() override;
	void Move(QByteArray moveStr) override;
	void Move(signed char x1, signed char y1, signed char x2, signed char y2, char promotion = ' ') override;
	void DoubleMove(signed char x1, signed char y1, signed char x2, signed char y2, signed char x3, signed char y3);
	void TripleMove(signed char x1, signed char y1, signed char x2, signed char y2, signed char x3, signed char y3, signed char x4, signed char y4);
	void SendString(const QByteArray& str) const;
	QByteArray AddMove(QByteArray moveStr) override;
	QByteArray AddMove(signed char x1, signed char y1, signed char x2, signed char y2, char promotion = ' ') override;
	QByteArray AddMove(signed char x1, signed char y1, signed char x2, signed char y2, signed char x3, signed char y3);
	QByteArray AddMove(signed char x1, signed char y1, signed char x2, signed char y2, signed char x3, signed char y3, signed char x4, signed char y4);
	void SetOption(const std::string& name, bool value);
	bool GetOption(const std::string& name) const;
	void Edit(const Board* board) const;

private:
	std::pair<QByteArray, QByteArray> Coins() const;
	std::string EngineLetters(const std::string& fen) const;
	void Send(const QByteArray& move);

	bool _memory = false;
    int _memorySize = 32;
	bool _usermove = false;
	bool _setboard = false;
	bool _shogivar = false;
	bool _sjaak = false;
	bool _fairy = false;
	bool _nebiyu = false;
	bool _forced = false;
	QString _variant;
};
