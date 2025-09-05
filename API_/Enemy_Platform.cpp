#include "stdafx.h"
#include "Enemy_Platform.h"
#include "SoundMgr.h"

CEnemy_Platform::CEnemy_Platform()
{
	m_bDestroyable = false;
	m_tInfo.fCX = 30;
	m_tInfo.fCY = 45;
	m_tFrame.dwSpeed = 50;
	m_tFrame.sFrameEnd = 7;
	m_pLine = new LINE({0, 0}, {1, 1});
	LineMgr->Add_Line(m_pLine);
}

CEnemy_Platform::~CEnemy_Platform()
{
}

void CEnemy_Platform::Initialize()
{
}

int CEnemy_Platform::Update()
{
	if (!m_bTriggered)
	{
		m_pLine->tLeft = { m_tInfo.fX, m_tInfo.fY + 60};
		m_pLine->tRight = { m_tInfo.fX + STAGE1_PLATFORM_LENGTH, m_tInfo.fY + 60 };
	}
	__super::Update_Rect();
	return OBJ_NOEVENT;
}

void CEnemy_Platform::Late_Update()
{
	Move_ImageFrame();
}

void CEnemy_Platform::Render(HDC hDC)
{
	if (m_tRect.right + (int)ScrollMgr->Get_ScrollX() < -200 ||
		m_tRect.left + (int)ScrollMgr->Get_ScrollX() > 1000)
		return;

	HDC hMemDC = CBmpMgr::Get_Instance()->Find_Img(L"Stage1_Platform");
	//MoveToEx(hDC, (int)ScrollMgr->Get_ScrollX() + m_pLine->tLeft.fX, m_pLine->tLeft.fY, nullptr);
	//LineTo(hDC, (int)ScrollMgr->Get_ScrollX() + m_pLine->tRight.fX, m_pLine->tRight.fY);
	//Rectangle(hDC, (int)ScrollMgr->Get_ScrollX() + m_tRect.left, m_tRect.top, (int)ScrollMgr->Get_ScrollX() + m_tRect.right, m_tRect.bottom);

	GdiTransparentBlt(hDC,
		(m_tRect.left ) + (int)ScrollMgr->Get_ScrollX(),
		(m_tRect.top ) + (int)ScrollMgr->Get_ScrollY(),
		150,
		200,
		hMemDC,
		m_tFrame.sFrameStart * 225, 0,
		225,
		300,
		(int)RGB(3, 3, 3));
}

void CEnemy_Platform::Release()
{
}

void CEnemy_Platform::Move_ImageFrame()
{
	if (!m_bTriggered)
		return;

	if (m_tFrame.dwTime + m_tFrame.dwSpeed < GetTickCount())
	{
		++m_tFrame.sFrameStart;

		if (m_tFrame.sFrameStart > m_tFrame.sFrameEnd)
		{
			m_tFrame.sFrameStart = 0;
			m_bTriggered = false;
		}

		m_tFrame.dwTime = GetTickCount();
	}

}

void CEnemy_Platform::Get_Damaged(const int & _iDamage)
{
	if (m_bTriggered)
		return;

	m_bTriggered = true;
	m_pLine->tRight = { m_pLine->tLeft.fX + 0.01f, m_pLine->tLeft.fY };

	if (((int)ScrollMgr->Get_ScrollX() < -740 && (int)ScrollMgr->Get_ScrollX() > -2680) ||
		(m_tRect.right + (int)ScrollMgr->Get_ScrollX() > -150 && m_tRect.left + (int)ScrollMgr->Get_ScrollX() < 800))
	{
		EffectMgr->Add_Effect(new CEffect(L"Eft_Stage1_PlatformHit", { m_tInfo.fX, m_tInfo.fY, 150, 150 }));
		SoundMgr->PlaySound(L"PlatformRaise.wav", SOUND_EFFECT, 1.f);
	}
}
