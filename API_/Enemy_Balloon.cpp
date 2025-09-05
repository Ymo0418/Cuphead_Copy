#include "stdafx.h"
#include "Enemy_Balloon.h"
#include "SoundMgr.h"

CEnemy_Balloon::CEnemy_Balloon()
{
	m_tInfo = { 4560, 0, 30, 30 };
	m_tFrame.sFrameEnd = 14;
	m_tFrame.dwSpeed = 70;
}

CEnemy_Balloon::~CEnemy_Balloon()
{
	Release();
}

void CEnemy_Balloon::Initialize()
{
}

int CEnemy_Balloon::Update()
{
	if (m_bDead || m_tInfo.fX <= 4000)
		return OBJ_DEAD;

	if (m_tInfo.fY < 400 && !m_bGround)
	{
		m_tInfo.fX -= 0.5f;
		m_tInfo.fY += 3.f;
		if(m_tInfo.fY >= 400)
			m_bGround = true;
	}
	else
	{
		m_tInfo.fX -= 2.f;
		m_tInfo.fY += sin(m_tInfo.fX / 40) * 4;
	}

	__super::Update_Rect();
	return OBJ_NOEVENT;
}

void CEnemy_Balloon::Late_Update()
{
	CObj::Move_ImageFrame();
}

void CEnemy_Balloon::Render(HDC hDC)
{
	if (m_tRect.right + (int)ScrollMgr->Get_ScrollX() < -200 ||
		m_tRect.left + (int)ScrollMgr->Get_ScrollX() > 1000)
		return;
	
	HDC hMemDC = BmpMgr->Find_Img(L"Stage1_Balloon");
	//Rectangle(hDC, (int)ScrollMgr->Get_ScrollX() + m_tRect.left, m_tRect.top, (int)ScrollMgr->Get_ScrollX() + m_tRect.right, m_tRect.bottom);

	GdiTransparentBlt(hDC,
		(int)(m_tInfo.fX - 45) + (int)ScrollMgr->Get_ScrollX(),
		(int)(m_tInfo.fY - 45),
		150,
		150,
		hMemDC,
		m_tFrame.sFrameStart * 300,
		0,
		300,
		400,
		(int)RGB(26, 26, 26));
}

void CEnemy_Balloon::Release()
{
	if (m_tRect.right + (int)ScrollMgr->Get_ScrollX() > -100 && m_tRect.left + (int)ScrollMgr->Get_ScrollX() < 700)
	{
		SoundMgr->PlaySound(L"Balloon.wav", SOUND_EFFECT, 0.4f);
		EffectMgr->Add_Effect(new CEffect(L"Eft_BalloonDead", { m_tInfo.fX, m_tInfo.fY, 200,200  }));
	}
}
