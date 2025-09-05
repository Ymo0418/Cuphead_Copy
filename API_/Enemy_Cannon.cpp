#include "stdafx.h"
#include "Enemy_Cannon.h"

bool CEnemy_Cannon::m_bUpPos = false;

CEnemy_Cannon::CEnemy_Cannon()
{
	m_bUp = m_bUpPos;
	m_dwLastShotTime = GetTickCount() + DWORD(m_bUp ? (-1.f * STAGE2_CANNON_COOLDOWN) : STAGE2_CANNON_COOLDOWN * -0.5f);

	m_iHp = 70;
	m_bDestroyable = true;
	m_tInfo.fX = 2585.f;
	m_tInfo.fY = float(315 + (m_bUp ? -110 : 0));
	m_tInfo.fCX = 95.f;
	m_tInfo.fCY = 60.f;

	m_tFrame.dwSpeed = 70;
	m_tFrame.dwTime = GetTickCount();
	m_tFrame.sMotion = 0;
	m_tFrame.sFrameStart = 0;
	m_tFrame.sFrameEnd = 5;

	m_ePreState = ANIM_END;
	m_eCurState = ANIM_IDLE;
	m_bUpPos = !m_bUpPos;
}

CEnemy_Cannon::~CEnemy_Cannon()
{
	Release();
}

void CEnemy_Cannon::Initialize()
{
}

int CEnemy_Cannon::Update()
{
	if (m_bDead)
		return OBJ_DEAD;

	__super::Update_Rect();
	return OBJ_NOEVENT;
}

void CEnemy_Cannon::Late_Update()
{
	Change_AnimState();
	Move_ImageFrame();
}

void CEnemy_Cannon::Render(HDC hDC)
{
	if (m_tRect.right + (int)ScrollMgr->Get_ScrollX() < -200 ||
		m_tRect.left + (int)ScrollMgr->Get_ScrollX() > 1000)
		return;

	HDC hMemDC = BmpMgr->Find_Img(L"Stage1_Cannon");
	//Rectangle(hDC, (int)ScrollMgr->Get_ScrollX() + m_tRect.left, m_tRect.top, (int)ScrollMgr->Get_ScrollX() + m_tRect.right, m_tRect.bottom);
	
	GdiTransparentBlt(hDC,
		(int)(m_tInfo.fX - 75) + (int)ScrollMgr->Get_ScrollX(),
		(int)(m_tInfo.fY - 75),
		150,
		150,
		hMemDC,
		m_tFrame.sFrameStart * 200,
		0,
		200,
		200,
		(int)RGB(83, 83, 83));
}

void CEnemy_Cannon::Release()
{
	EffectMgr->Add_Effect(new CEffect(L"Eft_Player_ExDust", { m_tInfo.fX, m_tInfo.fY, 120, 120 }));
}

void CEnemy_Cannon::Change_AnimState()
{
	if (m_dwLastShotTime + STAGE2_CANNON_COOLDOWN < GetTickCount())
	{
		m_dwLastShotTime = GetTickCount();

		m_eCurState = ANIM_SHOT; 
	}
}

void CEnemy_Cannon::Move_ImageFrame()
{
	if (m_eCurState == ANIM_IDLE)
		return;

	if (m_tFrame.dwTime + m_tFrame.dwSpeed < GetTickCount())
	{
		++m_tFrame.sFrameStart;

		if(m_tFrame.sFrameStart == 4)
			if ((int)ScrollMgr->Get_ScrollX() < -740 && (int)ScrollMgr->Get_ScrollX() > -2680)
				SoundMgr->PlaySound(L"Cannon_Shot.wav", SOUND_EFFECT, 1.f);

		if (m_tFrame.sFrameStart > m_tFrame.sFrameEnd)
		{
			m_tFrame.sFrameStart = 0;
			m_eCurState = ANIM_IDLE;

			EffectMgr->Add_Effect(new CEffect(L"Eft_Player_ExDust", { float(m_tRect.left), m_tInfo.fY, 80, 80 }));
			CObj* pObj = CAbstractFactory<CEnemy_CannonBall>::Create();
			pObj->Set_Pos(float(m_tRect.left), m_tInfo.fY);
			ObjMgr->Add_Object(OBJ_ENEMY, pObj);
		}

		m_tFrame.dwTime = GetTickCount();
	}
}
