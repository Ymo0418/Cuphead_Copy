#include "stdafx.h"
#include "Bullet_BaronessHead.h"

CBullet_BaronessHead::CBullet_BaronessHead()
{
	m_tInfo = { 600, 250, 30, 30 };
	__super::Update_Rect();
	m_tFrame.dwSpeed = 70;
	m_tFrame.sFrameEnd = 4;

	m_bDestroyable = false;
	m_dwSpawnTime = GetTickCount();
	m_dwLastCheckTime = 0;
}

CBullet_BaronessHead::~CBullet_BaronessHead()
{
}

void CBullet_BaronessHead::Initialize()
{
}

int CBullet_BaronessHead::Update()
{
	if (m_dwSpawnTime + 5000 <= GetTickCount())
		return OBJ_DEAD;

	switch (m_eState)
	{
	case STATE_GO:
		m_tInfo.fX = ((m_iCurPos)* m_tTargetInfo.fX + (60 - m_iCurPos) * m_tFromInfo.fX) / 60.f;
		m_tInfo.fY = ((m_iCurPos)* m_tTargetInfo.fY + (60 - m_iCurPos) * m_tFromInfo.fY) / 60.f;
		m_iCurPos++;
		if (m_dwLastCheckTime + 1000 <= GetTickCount())
		{
			m_eState = STATE_STOP;
			m_dwLastCheckTime = GetTickCount();
			m_iCurPos = 0;
		}
		break;
	case STATE_STOP:
		if (m_dwLastCheckTime + 1000 <= GetTickCount())
		{
			m_eState = STATE_GO;
			m_dwLastCheckTime = GetTickCount();

			m_tTargetInfo = ObjMgr->Get_Player()->Get_Info();
			m_tFromInfo = m_tInfo;
		}
		break;
	}

	__super::Update_Rect();
	return OBJ_NOEVENT;
}

void CBullet_BaronessHead::Late_Update()
{
	CObj::Move_ImageFrame();
}

void CBullet_BaronessHead::Render(HDC hDC)
{
	HDC hMemDC = CBmpMgr::Get_Instance()->Find_Img(L"Stage3_BaronessHead");

	//Rectangle(hDC, m_tRect.left, m_tRect.top, m_tRect.right, m_tRect.bottom);
	GdiTransparentBlt(hDC,
		m_tRect.left - 25,
		m_tRect.top - 25,
		90,
		90,
		hMemDC,
		m_tFrame.sFrameStart * 200, 0,
		200,
		200,
		(int)RGB(3, 3, 3));
}

void CBullet_BaronessHead::Release()
{
	if (m_tInfo.fX <= -100 || m_tInfo.fY >= 700)
		return;
	SoundMgr->PlaySound(L"Pop.wav", SOUND_EFFECT, 1.f);
	EffectMgr->Add_Effect(new CEffect(L"Eft_Player_ExDust", { m_tInfo.fX, m_tInfo.fY, 80, 80 }));
}