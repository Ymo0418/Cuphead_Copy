#pragma once
#include "Define.h"
#include "ScrollMgr.h"

typedef struct tagLine
{
	tagLine();
	tagLine(const FPOINT& _tA, const FPOINT& _tB);
	tagLine(tagLine& _tLine);
	~tagLine();

	void	Render(HDC hDC);

	FPOINT tLeft;
	FPOINT tRight;

	bool selected = false;	//for test
}LINE;

