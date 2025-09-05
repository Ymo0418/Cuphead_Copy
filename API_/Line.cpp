#include "stdafx.h"
#include "Line.h"

tagLine::tagLine()
{
	ZeroMemory(this, sizeof(LINE));
}

tagLine::tagLine(const FPOINT& _tA, const FPOINT& _tB)
{
	if (_tA.fX <= _tB.fX)
	{
		tLeft = _tA;
		tRight = _tB;
	}
	else
	{
		tLeft = _tB;
		tRight = _tA;
	}
}

tagLine::tagLine(tagLine & _tLine)
{
	tLeft = _tLine.tLeft;
	tRight = _tLine.tRight;
}

tagLine::~tagLine()
{
}

void tagLine::Render(HDC hDC)
{
	const float& fScrollX = ScrollMgr->Get_ScrollX();
	MoveToEx(hDC, int(tLeft.fX  + fScrollX), int(tLeft.fY), NULL);
	LineTo(hDC, int(tRight.fX + fScrollX), int(tRight.fY));
}
