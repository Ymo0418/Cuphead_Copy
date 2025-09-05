#include "stdafx.h"
#include "Enemy_Boss3.h"

CEnemy_Boss3::CEnemy_Boss3(CObj* _pBaroness) : m_pBaroness(_pBaroness)
{
	ZeroMemory(&m_tHandFrame, sizeof(FRAME));
}

CEnemy_Boss3::~CEnemy_Boss3()
{
}

void CEnemy_Boss3::Initialize()
{
	m_tInfo = { 640, 370, 230, 230 };
	m_ePreState = ANIM_END;
	m_eCurState = ANIM_IDLE;

	m_iHp = STAGE3_BOSS_HP;
	m_tFrame.sMotion = 0;
	m_tFrame.dwSpeed = 70;
	m_tFrame.sFrameEnd = 10;
	m_tFrame.dwTime = 0;
	m_dwCandyTime = 0;
	m_dwBeanTime = 0;

	m_tHandFrame.sMotion = 0;
	m_tHandFrame.dwSpeed = 86;
	m_tHandFrame.sFrameStart = 0;
	m_sHand2FrameStart = 4;
	m_tHandFrame.sFrameEnd = 8;
	m_tHandFrame.dwTime = 0;
}

int CEnemy_Boss3::Update()
{
	if (!m_bWaffleTrigger && m_iHp <= STAGE3_BOSS_HP * 0.8f)
	{
		ObjMgr->Add_Object(OBJ_ENEMY, CAbstractFactory<CEnemy_Waffle>::Create());
		m_bWaffleTrigger = true;
	}
	__super::Update_Rect();
	return OBJ_NOEVENT;
}

void CEnemy_Boss3::Late_Update()
{
	Move_ImageFrame();
	//Change_FrameInfo();
}

void CEnemy_Boss3::Render(HDC hDC)
{
#pragma region Hand1
	HDC hMemDC1 = CBmpMgr::Get_Instance()->Find_Img(L"Stage3_Hand");
	GdiTransparentBlt(hDC,
		340 + (int)ScrollMgr->Get_ScrollX(),
		300,
		290,
		190,
		hMemDC1,
		m_tHandFrame.sFrameStart * 440,
		m_tHandFrame.sMotion * 360,
		440,
		360,
		(int)RGB(3, 3, 3));
#pragma endregion
#pragma region Body
	HDC hMemDC2 = CBmpMgr::Get_Instance()->Find_Img(L"Stage3_Boss");
	//Rectangle(hDC, (int)ScrollMgr->Get_ScrollX() + m_tRect.left, m_tRect.top, (int)ScrollMgr->Get_ScrollX() + m_tRect.right, m_tRect.bottom);
	GdiTransparentBlt(hDC,
		450 + (int)ScrollMgr->Get_ScrollX(),
		120,
		420,
		420,
		hMemDC2,
		m_tFrame.sFrameStart * 700,
		m_tFrame.sMotion * 700,
		700,
		700,
		(int)RGB(3, 3, 3));
#pragma endregion
#pragma region Hand2
	HDC hMemDC3 = CBmpMgr::Get_Instance()->Find_Img(L"Stage3_Hand");
	GdiTransparentBlt(hDC,
		560 + (int)ScrollMgr->Get_ScrollX(),
		370,
		290,
		190,
		hMemDC3,
		m_sHand2FrameStart * 440,
		m_tHandFrame.sMotion * 360,
		440,
		360,
		(int)RGB(3, 3, 3));
#pragma endregion
}

void CEnemy_Boss3::Release()
{
}

void CEnemy_Boss3::Move_ImageFrame()
{
	if (m_tFrame.dwTime + m_tFrame.dwSpeed < GetTickCount())
	{
		++m_tFrame.sFrameStart;

		if (m_tFrame.sFrameStart == 4)
		{
			if (!m_bBaronessTrigger && m_iHp <= STAGE3_BOSS_HP * 0.5f)
			{
				static_cast<CEnemy_Baroness*>(m_pBaroness)->Set_RideOnCake();
				m_bBaronessTrigger = true;
			}
		}

		if (m_tFrame.sFrameStart > m_tFrame.sFrameEnd)
		{
			m_tFrame.sFrameStart = 0;

			if (m_bDead)
			{
				EffectMgr->Add_Effect(new CEffect(L"Eft_Player_Damaged", { (float)(m_tRect.left) + (float)(rand() % (int)(m_tInfo.fCX)),
					(float)(m_tRect.top) + (float)(rand() % (int)(m_tInfo.fCY)), 90, 90 }));
			}

		}

		m_tFrame.dwTime = GetTickCount();
	}

	if (m_tHandFrame.dwTime + m_tHandFrame.dwSpeed < GetTickCount())
	{
		++m_tHandFrame.sFrameStart;
		++m_sHand2FrameStart;

		if (m_tHandFrame.sFrameStart > m_tHandFrame.sFrameEnd)
			m_tHandFrame.sFrameStart = 0;
		if (m_sHand2FrameStart > m_tHandFrame.sFrameEnd)
			m_sHand2FrameStart = 0;

		m_tHandFrame.dwTime = GetTickCount();
	}
}

void CEnemy_Boss3::Get_Damaged(const int & _iDamage)
{
	m_iHp -= _iDamage;
	if (m_iHp <= 0)
	{
		m_bDead = true;
		m_pBaroness->Set_IsDead(true);
		m_tFrame.sMotion = 1;
		m_tFrame.sFrameStart = 0;
		m_tFrame.sFrameEnd = 7;
	}
}