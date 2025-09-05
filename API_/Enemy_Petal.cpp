#include "stdafx.h"
#include "Enemy_Petal.h"

CEnemy_Petal::CEnemy_Petal(const bool& _bFirst)
{
	m_bFirst = _bFirst;

	m_tInfo.fX = -30;
	m_tInfo.fY = 300;
	m_tInfo.fCX = 30;
	m_tInfo.fCY = 30;

	m_tFrame.dwSpeed = 50;
	m_tFrame.dwTime = GetTickCount();
	m_tFrame.sMotion = 0;
	m_tFrame.sFrameStart = 0;
	m_tFrame.sFrameEnd = 7;
}

CEnemy_Petal::~CEnemy_Petal()
{
}

void CEnemy_Petal::Initialize()
{
}

int CEnemy_Petal::Update()
{
	if (m_bDead)
	{
		return OBJ_DEAD;
	}

	if (m_bFirst)
	{
		m_tInfo.fX += 2.f;
		m_tInfo.fY = 300 + sin(m_tInfo.fX / 30) * 70;
	}
	else
	{
		m_tInfo.fX += 0.8f;
		m_tInfo.fY = 250 + cos(m_tInfo.fX / 35) * 90;
	}

	__super::Update_Rect();
	return OBJ_NOEVENT;
}

void CEnemy_Petal::Late_Update()
{
	if (m_tRect.left >= 900)
	{
		m_bDead = true;
		return;
	}

	CObj::Move_ImageFrame();
}

void CEnemy_Petal::Render(HDC hDC)
{
	HDC hMemDC = BmpMgr->Find_Img(L"Stage2_Petal");
	//Rectangle(hDC, (int)ScrollMgr->Get_ScrollX() + m_tRect.left, m_tRect.top, (int)ScrollMgr->Get_ScrollX() + m_tRect.right, m_tRect.bottom);

	GdiTransparentBlt(hDC,
		(int)(m_tInfo.fX - 20) + (int)ScrollMgr->Get_ScrollX(),
		(int)(m_tInfo.fY - 20),
		40,
		40,
		hMemDC,
		m_tFrame.sFrameStart * 60,
		0,
		60,
		60,
		(int)RGB(3, 3, 3));
}

void CEnemy_Petal::Release()
{
}
