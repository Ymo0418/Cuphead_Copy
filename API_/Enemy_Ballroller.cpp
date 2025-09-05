#include "stdafx.h"
#include "Enemy_Ballroller.h"
#include "SoundMgr.h"

CEnemy_Ballroller::CEnemy_Ballroller()
{
	m_iHp = 100;
	m_tInfo = { 490, 485 - 45, 40, 90 };
	m_ePreState = ANIM_END;
	m_eCurState = ANIM_ROLLING;
	m_tFrame.dwTime = GetTickCount();
	m_tFrame.sMotion = 0;
	m_fSpeed = 2.f;
}

CEnemy_Ballroller::~CEnemy_Ballroller()
{
}

void CEnemy_Ballroller::Initialize()
{
}

int CEnemy_Ballroller::Update()
{
	if (m_tInfo.fX >= 770)
	{
		m_bLookDir = LOOK_LEFT;

		if (m_eCurState == ANIM_ROLLING)
			m_tFrame.sMotion = 1;
	}
	else if (m_tInfo.fX <= 490)
	{
		m_bLookDir = LOOK_RIGHT;

		if (m_eCurState == ANIM_ROLLING)
			m_tFrame.sMotion = 0;
	}

	m_tInfo.fX += m_fSpeed * (m_bLookDir ? 1.f : -1.f);
	__super::Update_Rect();
	return OBJ_NOEVENT;
}

void CEnemy_Ballroller::Late_Update()
{
	CObj::Move_ImageFrame();
	Change_FrameInfo();
}

void CEnemy_Ballroller::Render(HDC hDC)
{
	if (m_tRect.right + ScrollMgr->Get_ScrollX() < -50)
		return;

	HDC hMemDC = CBmpMgr::Get_Instance()->Find_Img(L"Stage1_Ballroller");
	//Rectangle(hDC, (int)ScrollMgr->Get_ScrollX() + m_tRect.left, m_tRect.top, (int)ScrollMgr->Get_ScrollX() + m_tRect.right, m_tRect.bottom);
	
	if (m_eCurState == ANIM_ROLLING)
	{
		GdiTransparentBlt(hDC,
			int(m_tInfo.fX - 45 + ScrollMgr->Get_ScrollX()),
			int(m_tInfo.fY - 50 + ScrollMgr->Get_ScrollY()),
			90,
			100,
			hMemDC,
			m_tFrame.sFrameStart * 200,
			m_tFrame.sMotion * 230,
			200,
			230,
			(int)RGB(83, 83, 83));
	}
	else
	{
		GdiTransparentBlt(hDC,
			int(m_tInfo.fX - 45 + ScrollMgr->Get_ScrollX()),
			int(m_tRect.bottom - 100 + ScrollMgr->Get_ScrollY()),
			90,
			100,
			hMemDC,
			m_tFrame.sFrameStart * 200,
			m_tFrame.sMotion * 230,
			200,
			230,
			(int)RGB(83, 83, 83));
	}
}

void CEnemy_Ballroller::Release()
{
}


void CEnemy_Ballroller::Change_FrameInfo()
{
	if (m_ePreState != m_eCurState)
	{
		m_tFrame.dwTime = GetTickCount();

		switch (m_eCurState)
		{
		case ANIM_ROLLING:
			m_tFrame.sFrameStart = 0;
			m_tFrame.sFrameEnd = 9;
			m_tFrame.dwSpeed = 100;
			m_tFrame.sMotion = (m_bLookDir ? 0 : 1);
			break;
		case ANIM_BALL:
			m_tFrame.sFrameStart = 0;
			m_tFrame.sFrameEnd = 2;
			m_tFrame.dwSpeed = 100;
			m_tFrame.sMotion = 2;

			m_tInfo.fY = float(m_tRect.bottom - 25);
			m_tInfo.fCY = 50;
			break;
		case ANIM_END:
			break;
		default:
			break;
		}

		m_ePreState = m_eCurState;
	}
}

void CEnemy_Ballroller::Get_Damaged(const int& _iDamage)
{
	if (m_eCurState == ANIM_BALL)
		return;
	
	m_iHp -= _iDamage;

	if (m_iHp <= 0)
	{
		m_eCurState = ANIM_BALL;

		EffectMgr->Add_Effect(new CEffect(L"Eft_Player_ExDust", { m_tInfo.fX, m_tInfo.fY, 80, 80 }));
		SoundMgr->PlaySound(L"BallRoller.wav", SOUND_EFFECT, 1.f);
		m_fSpeed = 3.f;
	}
}
