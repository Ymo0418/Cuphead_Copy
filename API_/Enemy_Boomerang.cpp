#include "stdafx.h"
#include "Enemy_Boomerang.h"

CEnemy_Boomerang::CEnemy_Boomerang()
{
	m_bCome = true;
	m_bUp = (rand() % 2 == 0);

	m_iHp = 20;
	m_tInfo.fX = 565;
	m_tInfo.fY = 385 + 40 * (m_bUp ? 1.f : -1.f);
	m_tInfo.fCX = 110;
	m_tInfo.fCY = 60;

	m_tFrame.dwSpeed = 50;
	m_tFrame.dwTime = GetTickCount();
	m_tFrame.sMotion = 0;
	m_tFrame.sFrameStart = 0;
	m_tFrame.sFrameEnd = 7;
}

CEnemy_Boomerang::~CEnemy_Boomerang()
{
}

void CEnemy_Boomerang::Initialize()
{
}

int CEnemy_Boomerang::Update()
{
	if (m_bDead)
	{
		return OBJ_DEAD;
	}

	m_tInfo.fX += 8.f * (m_bCome ? -1.f : 1.f);

	__super::Update_Rect();
	return OBJ_NOEVENT;
}

void CEnemy_Boomerang::Late_Update()
{
	if (m_tRect.left >= 900)
	{
		m_bDead = true;
		return;
	}

	if (m_tInfo.fX <= -100)
	{
		m_bCome = false;
		m_tInfo.fY = 385 + 40 * (m_bUp ? -1.f : 1.f);
	}
	CObj::Move_ImageFrame();
}

void CEnemy_Boomerang::Render(HDC hDC)
{
	HDC hMemDC = BmpMgr->Find_Img(L"Stage2_Boomerang");
	//Rectangle(hDC, (int)ScrollMgr->Get_ScrollX() + m_tRect.left, m_tRect.top, (int)ScrollMgr->Get_ScrollX() + m_tRect.right, m_tRect.bottom);

	GdiTransparentBlt(hDC,
		(int)(m_tInfo.fX - 80) + (int)ScrollMgr->Get_ScrollX(),
		(int)(m_tInfo.fY - 40),
		160,
		80,
		hMemDC,
		m_tFrame.sFrameStart * 220,
		0,
		220,
		120,
		(int)RGB(3, 3, 3));
}

void CEnemy_Boomerang::Release()
{
	EffectMgr->Add_Effect(new CEffect(L"Eft_Player_ExDust", { m_tInfo.fX, m_tInfo.fY, 100, 100 }));
}
