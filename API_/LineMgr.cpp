#include "stdafx.h"
#include "LineMgr.h"

CLineMgr* CLineMgr::m_pInstance = nullptr;

CLineMgr::CLineMgr()
{
}

CLineMgr::~CLineMgr()
{
	Release();
}

void CLineMgr::Initialize()
{
}

void CLineMgr::Update()
{
}

void CLineMgr::Late_Update()
{
}

void CLineMgr::Render(HDC hDC)
{
	const float& fScrollX = ScrollMgr->Get_ScrollX();

	for (const auto& pLine : m_LineList)
	{
		if ((WINCX < pLine->tLeft.fX + fScrollX) ||
			(pLine->tRight.fX + fScrollX < 0)) { continue; }

		pLine->Render(hDC);
	}

	for (const auto& pLine : m_WallList)
	{
		pLine->Render(hDC);
	}
}

void CLineMgr::Release()
{
	for_each(m_LineList.begin(), m_LineList.end(), Safe_Delete<LINE*>);
	for_each(m_WallList.begin(), m_WallList.end(), Safe_Delete<LINE*>);
	m_LineList.clear();
	m_WallList.clear();
}

void CLineMgr::Add_Line(LINE * pLine)
{
	if (pLine == nullptr) { return; }

	if (pLine->tLeft.fX == pLine->tRight.fX)
		m_WallList.push_back(pLine);
	else
		m_LineList.push_back(pLine);
}

bool CLineMgr::Exist_Under_Line(const INFO & _tInfo)
{
	return false;
}

bool CLineMgr::Collision_Line_Vertical(INFO& _tInfo, const float& _fMoveY)
{
	if (m_LineList.empty()) { return false; }

	LINE*	pTargetLine = nullptr;
	float	fTargetLineY = 10000.f;

	#pragma region 가로선충돌
	for (auto& pLine : m_LineList)
	{
		pLine->selected = false;
		const FPOINT& tLPoint = pLine->tLeft;
		const FPOINT& tRPoint = pLine->tRight;

		// X 좌표 벗어나는 선 무시
		if (_tInfo.fX < tLPoint.fX || tRPoint.fX <= _tInfo.fX) { continue; }

		const float& x1(tLPoint.fX), &y1(tLPoint.fY);
		const float& x2(tRPoint.fX), &y2(tRPoint.fY);
		const float& fInclination = (y2 - y1) / (x2 - x1);
		const float& fLineY = fInclination * (_tInfo.fX - x1) + y1;

		// Mid 보다 위에 있는 선 무시
		if (_tInfo.fY > fLineY) { continue; }

		// 전에 찾은 선보다 아래있는 선 무시
		if (fLineY >= fTargetLineY) { continue; }

		// 머리보다 아래있는 선 중 제일 위에 있는 선 선택
		pTargetLine = pLine;
		fTargetLineY = fLineY;
	}

	if (!pTargetLine) { return false; }

	pTargetLine->selected = true;

	if (fTargetLineY <= _tInfo.fY + _tInfo.fCY * 0.5f + _fMoveY) 
	{
		_tInfo.fY = fTargetLineY - _tInfo.fCY * 0.5f;
		return true;
	}

	else 
	{
		_tInfo.fY += _fMoveY;
		return false;
	}
	#pragma endregion
}

bool CLineMgr::Collision_Line_Dash(INFO & _tInfo)
{
	if (m_LineList.empty()) { return false; }

	LINE*	pTargetLine = nullptr;
	float	fTargetLineY = 10000.f;

#pragma region 가로선충돌
	for (auto& pLine : m_LineList) {
		pLine->selected = false;
		const FPOINT& tLPoint = pLine->tLeft;
		const FPOINT& tRPoint = pLine->tRight;

		// X 좌표 벗어나는 선 무시
		if (_tInfo.fX < tLPoint.fX || tRPoint.fX <= _tInfo.fX) { continue; }

		const float& x1(tLPoint.fX), &y1(tLPoint.fY);
		const float& x2(tRPoint.fX), &y2(tRPoint.fY);
		const float& fInclination = (y2 - y1) / (x2 - x1);
		const float& fLineY = fInclination * (_tInfo.fX - x1) + y1;

		// Mid 보다 위에 있는 선 무시
		if (_tInfo.fY > fLineY) { continue; }

		// 전에 찾은 선보다 아래있는 선 무시
		if (fLineY >= fTargetLineY) { continue; }

		// 머리보다 아래있는 선 중 제일 위에 있는 선 선택
		pTargetLine = pLine;
		fTargetLineY = fLineY;
	}

	if (!pTargetLine) { return false; }

	pTargetLine->selected = true;

	if (fTargetLineY <= _tInfo.fY + _tInfo.fCY * 0.5f)
	{
		_tInfo.fY = fTargetLineY - _tInfo.fCY * 0.5f;
		return true;
	}

	else
	{
		return false;
	}
#pragma endregion
}

bool CLineMgr::Collision_Line_Wall(INFO& _tInfo, const float& _fMoveX)
{
	if (m_WallList.empty()) 
	{ 
		_tInfo.fX += _fMoveX;
		return false; 
	}

	LINE* pTargetLine = nullptr;

	const float& fLeftX  = ((_fMoveX >= 0) ? _tInfo.fX : (_tInfo.fX + _fMoveX));
	const float& fRightX = ((_fMoveX >= 0) ? (_tInfo.fX + _fMoveX) : _tInfo.fX);
	float		 fHighY;
	float		 fLowY;

	for (auto& pLine : m_WallList)
	{
		if (pLine->tLeft.fX < fLeftX || fRightX < pLine->tLeft.fX) { continue; }

		if (pLine->tLeft.fY >= pLine->tRight.fY)
		{ fHighY = pLine->tRight.fY; fLowY = pLine->tLeft.fY; }
		else
		{ fHighY = pLine->tLeft.fY; fLowY = pLine->tRight.fY; }

		if ((fHighY >= (_tInfo.fY + (_tInfo.fCY * 0.5f))) || (fLowY <= _tInfo.fY - (_tInfo.fCY * 0.5f))) { continue; }

		pTargetLine = pLine;
		break;
	}

	if (pTargetLine == nullptr)
	{
		_tInfo.fX += _fMoveX;
		return false;
	}
	else
	{
		_tInfo.fX = pTargetLine->tLeft.fX + ((_fMoveX > 0) ? -1.f : 1.f);
		return true;
	}

}
