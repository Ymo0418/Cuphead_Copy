#include "stdafx.h"
#include "Enemy_Waffle.h"
#include "ObjMgr.h"
#include "Bullet_Waffle.h"

CEnemy_Waffle::CEnemy_Waffle()
{
	m_iHp = 250;
	m_tInfo.fCX = 80;
	m_tInfo.fCY = 90;
	m_ePreState = ANIM_END;
	m_eCurState = ANIM_LEFT;
	m_bIntroDone = false;
	m_bSpliting = false;
	m_bLookDir = LOOK_LEFT;

	m_tCenterPoint = { 800, 400 };
	m_fRadian = 0.f;
}

CEnemy_Waffle::~CEnemy_Waffle()
{
	Release();
}

void CEnemy_Waffle::Initialize()
{
}

int CEnemy_Waffle::Update()
{
	if (m_bDead)
	{
		m_tInfo.fY += 3.f;
		__super::Update_Rect();

		if (m_tInfo.fY >= 700)
			return OBJ_DEAD;
		else
			return OBJ_NOEVENT;
	}

	if (!m_bIntroDone)
	{
		m_tCenterPoint.fX -= 2.f;
		if (m_tCenterPoint.fX <= 500)
		{
			m_bIntroDone = true;
			m_dwLastSplitTime = GetTickCount();
		}

		m_tInfo.fX = m_tCenterPoint.fX + cos(m_fRadian) * STAGE3_WAFFLE_ROT_RADIUS;
		m_tInfo.fY = m_tCenterPoint.fY + sin(m_fRadian * 2.f) * STAGE3_WAFFLE_ROT_RADIUS;
		__super::Update_Rect();
		return OBJ_NOEVENT;
	}

	if (!m_bSpliting)
	{
		if (m_tCenterPoint.fX >= 500)
			m_bLookDir = LOOK_LEFT;
		else if (m_tCenterPoint.fX <= 100)
			m_bLookDir = LOOK_RIGHT;

		m_tCenterPoint.fX += STAGE3_WAFFLE_SPEED * (m_bLookDir ? .1f : -.1f);
		m_fRadian += STAGE3_WAFFLE_ROT_SPEED;

		m_tInfo.fX = m_tCenterPoint.fX + cos(m_fRadian) * STAGE3_WAFFLE_ROT_RADIUS;
		m_tInfo.fY = m_tCenterPoint.fY + sin(m_fRadian * 2.f) * STAGE3_WAFFLE_ROT_RADIUS;
	}

	__super::Update_Rect();
	return OBJ_NOEVENT;
}

void CEnemy_Waffle::Late_Update()
{
	if(m_bIntroDone)
		Change_AnimState();
	Move_ImageFrame();
	Change_FrameInfo();
}

void CEnemy_Waffle::Render(HDC hDC)
{
	HDC hMemDC = CBmpMgr::Get_Instance()->Find_Img(L"Stage3_Waffle");
	//Rectangle(hDC, (int)ScrollMgr->Get_ScrollX() + m_tRect.left, m_tRect.top, (int)ScrollMgr->Get_ScrollX() + m_tRect.right, m_tRect.bottom);
	GdiTransparentBlt(hDC,
		m_tRect.left - 35,
		m_tRect.top - 35,
		150,
		150,
		hMemDC,
		m_tFrame.sFrameStart * 270,
		m_tFrame.sMotion * 270,
		270,
		270,
		(int)RGB(3, 3, 3));
}

void CEnemy_Waffle::Release()
{
}

void CEnemy_Waffle::Move_ImageFrame()
{
	if (m_tFrame.dwTime + m_tFrame.dwSpeed < GetTickCount())
	{
		++m_tFrame.sFrameStart;

		if (m_tFrame.sFrameStart > m_tFrame.sFrameEnd)
		{
			switch (m_eCurState)
			{
			case ANIM_LEFT:
			case ANIM_RIGHT:
				m_tFrame.sFrameStart = 0;
				break;
			case ANIM_DEAD:
				m_tFrame.sFrameStart = 0;
				EffectMgr->Add_Effect(new CEffect(L"Eft_Player_Damaged", { (float)(m_tRect.left) + (float)(rand() % (int)(m_tInfo.fCX)), 
																		   (float)(m_tRect.top) +  (float)(rand() % (int)(m_tInfo.fCY)), 90, 90 }));
				break;
			case ANIM_SPLIT:
				if (m_tFrame.sFrameStart == 8)
				{
					m_tFrame.sFrameEnd++;
					m_tFrame.dwSpeed = 1400;

					SoundMgr->PlaySound(L"WaffleSplit.wav", SOUND_EFFECT, 0.6f);
					CObj* pBullet = nullptr;

					pBullet = CAbstractFactory<CBullet_Waffle>::Create();
					static_cast<CBullet*>(pBullet)->Set_Bullet_Dir(Bullet_Dir(0));
					pBullet->Set_Pos(m_tInfo.fX + 30, m_tInfo.fY);
					ObjMgr->Add_Object(OBJ_ENEMY, pBullet);
					pBullet = CAbstractFactory<CBullet_Waffle>::Create();
					static_cast<CBullet*>(pBullet)->Set_Bullet_Dir(Bullet_Dir(1));
					pBullet->Set_Pos(m_tInfo.fX + 30, m_tInfo.fY - 30);
					ObjMgr->Add_Object(OBJ_ENEMY, pBullet);
					pBullet = CAbstractFactory<CBullet_Waffle>::Create();
					static_cast<CBullet*>(pBullet)->Set_Bullet_Dir(Bullet_Dir(2));
					pBullet->Set_Pos(m_tInfo.fX, m_tInfo.fY - 30);
					ObjMgr->Add_Object(OBJ_ENEMY, pBullet);
					pBullet = CAbstractFactory<CBullet_Waffle>::Create();
					static_cast<CBullet*>(pBullet)->Set_Bullet_Dir(Bullet_Dir(3));
					pBullet->Set_Pos(m_tInfo.fX - 30, m_tInfo.fY - 30);
					ObjMgr->Add_Object(OBJ_ENEMY, pBullet);
					pBullet = CAbstractFactory<CBullet_Waffle>::Create();
					static_cast<CBullet*>(pBullet)->Set_Bullet_Dir(Bullet_Dir(4));
					pBullet->Set_Pos(m_tInfo.fX - 30, m_tInfo.fY);
					ObjMgr->Add_Object(OBJ_ENEMY, pBullet);
					pBullet = CAbstractFactory<CBullet_Waffle>::Create();
					static_cast<CBullet*>(pBullet)->Set_Bullet_Dir(Bullet_Dir(5));
					pBullet->Set_Pos(m_tInfo.fX - 30, m_tInfo.fY + 30);
					ObjMgr->Add_Object(OBJ_ENEMY, pBullet);
					pBullet = CAbstractFactory<CBullet_Waffle>::Create();
					static_cast<CBullet*>(pBullet)->Set_Bullet_Dir(Bullet_Dir(6));
					pBullet->Set_Pos(m_tInfo.fX, m_tInfo.fY + 30);
					ObjMgr->Add_Object(OBJ_ENEMY, pBullet);
					pBullet = CAbstractFactory<CBullet_Waffle>::Create();
					static_cast<CBullet*>(pBullet)->Set_Bullet_Dir(Bullet_Dir(7));
					pBullet->Set_Pos(m_tInfo.fX + 30, m_tInfo.fY + 30);
					ObjMgr->Add_Object(OBJ_ENEMY, pBullet);
				}
				else
				{
					SoundMgr->PlaySound(L"WaffleMerge.wav", SOUND_EFFECT, 0.6f);
					m_eCurState = ANIM_MERGE;
				}
				break;
			case ANIM_MERGE:
				m_bSpliting = false;
				m_dwLastSplitTime = GetTickCount();
				break;
			case ANIM_END:
				break;
			default:
				break;
			}
		}

		m_tFrame.dwTime = GetTickCount();
	}
}

void CEnemy_Waffle::Change_FrameInfo()
{
	if (m_ePreState != m_eCurState)
	{
		m_tFrame.sFrameStart = 0;
		m_tFrame.sMotion = (short)m_eCurState;
		m_tFrame.dwTime = GetTickCount();

		switch (m_eCurState)
		{
		case ANIM_LEFT:
		case ANIM_RIGHT:
			m_tFrame.sFrameEnd = 8;
			m_tFrame.dwSpeed = 60;
			break;
		case ANIM_SPLIT:
			m_tFrame.sFrameEnd = 7;
			m_tFrame.dwSpeed = 60;
			break;
		case ANIM_MERGE:
			m_tFrame.sFrameEnd = 8;
			m_tFrame.dwSpeed = 60;
			break;
		case ANIM_DEAD:
			m_tFrame.sFrameEnd = 6;
			m_tFrame.dwSpeed = 60;
			break;
		case ANIM_END:
			break;
		default:
			break;
		}
		m_ePreState = m_eCurState;
	}
}

void CEnemy_Waffle::Change_AnimState()
{
	if (m_bDead)
	{
		if (m_eCurState != ANIM_DEAD)
		{
			m_eCurState = ANIM_DEAD;
			SoundMgr->PlaySound(L"WaffleDead.wav", SOUND_EFFECT, 0.2f);

		}
		return;
	}

	if (m_dwLastSplitTime + STAGE3_WAFFLE_SPLIT_COOLDOWN <= GetTickCount())
	{
		m_bSpliting = true;
		m_eCurState = ANIM_SPLIT;
		m_dwLastSplitTime = GetTickCount();
		return;
	}

	if(m_bSpliting == false)
		m_eCurState = ((m_tInfo.fX - ObjMgr->Get_Player()->Get_Info().fX <= 0) ? ANIM_RIGHT : ANIM_LEFT);
	
}
