#include "stdafx.h"
#include "Enemy_CannonBall.h"

CEnemy_CannonBall::CEnemy_CannonBall()
{
	m_bDestroyable = false;
	m_tInfo.fCX = 35;
	m_tInfo.fCY = 35;
	m_tFrame.dwSpeed = 100;
	m_tFrame.sFrameEnd = 6;
	m_tFrame.dwTime = 0;
}

CEnemy_CannonBall::~CEnemy_CannonBall()
{
	Release();
}

int CEnemy_CannonBall::Update()
{
	if (m_bDead || m_tInfo.fX < 1430)
		return OBJ_DEAD;

	m_tInfo.fX -= 3.3f;

	__super::Update_Rect();
	return OBJ_NOEVENT;
}

void CEnemy_CannonBall::Late_Update()
{
	CObj::Move_ImageFrame();
}

void CEnemy_CannonBall::Render(HDC hDC)
{
	HDC hMemDC = BmpMgr->Find_Img(L"Stage1_CannonBall");
	//Rectangle(hDC, (int)ScrollMgr->Get_ScrollX() + m_tRect.left, m_tRect.top, (int)ScrollMgr->Get_ScrollX() + m_tRect.right, m_tRect.bottom);

	GdiTransparentBlt(hDC,
		(int)(m_tInfo.fX - 40) + (int)ScrollMgr->Get_ScrollX(),
		(int)(m_tInfo.fY - 40),
		80,
		80,
		hMemDC,
		m_tFrame.sFrameStart * 200,
		0,
		200,
		200,
		(int)RGB(83, 83, 83));
}

void CEnemy_CannonBall::Release()
{
	EffectMgr->Add_Effect(new CEffect(L"Eft_Player_ExDust", { m_tInfo.fX, m_tInfo.fY, 80, 80 }));
}
