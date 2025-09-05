#include "stdafx.h"
#include "Enemy_Rain.h"

CEnemy_Rain::CEnemy_Rain()
{
	m_tInfo.fX = float(rand() % 400 + 100);
	m_tInfo.fY = -50;
	m_tInfo.fCX = 30;
	m_tInfo.fCY = 30;

	m_tFrame.dwSpeed = 80;
	m_tFrame.dwTime = GetTickCount();
	m_tFrame.sMotion = 0;
	m_tFrame.sFrameStart = 0;
	m_tFrame.sFrameEnd = 5;
}

CEnemy_Rain::~CEnemy_Rain()
{
	Release();
}

void CEnemy_Rain::Initialize()
{
}

int CEnemy_Rain::Update()
{
	if (m_bDead)
		return OBJ_DEAD;

	m_tInfo.fY += 2.f;

	__super::Update_Rect();
	return OBJ_NOEVENT;
}

void CEnemy_Rain::Late_Update()
{
	if (m_tRect.top >= 500)
	{
		m_bDead = true;
		return;
	}
	CObj::Move_ImageFrame();
}

void CEnemy_Rain::Render(HDC hDC)
{
	HDC hMemDC = BmpMgr->Find_Img(L"Stage2_Rain");
	//Rectangle(hDC, (int)ScrollMgr->Get_ScrollX() + m_tRect.left, m_tRect.top, (int)ScrollMgr->Get_ScrollX() + m_tRect.right, m_tRect.bottom);

	GdiTransparentBlt(hDC,
		(int)(m_tInfo.fX - 15) + (int)ScrollMgr->Get_ScrollX(),
		(int)(m_tInfo.fY - 15),
		30,
		30,
		hMemDC,
		m_tFrame.sFrameStart * 60,
		0,
		60,
		60,
		(int)RGB(3, 3, 3));
}

void CEnemy_Rain::Release()
{
	EffectMgr->Add_Effect(new CEffect(L"Eft_Player_ExDust", { m_tInfo.fX, m_tInfo.fY, 80, 80 }));
}
