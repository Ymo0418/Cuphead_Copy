#include "stdafx.h"
#include "Enemy_Baroness.h"

CEnemy_Baroness::CEnemy_Baroness()
{
	m_dwLastShotTime = GetTickCount();
	m_tFrame.sMotion = 0;
	m_tFrame.dwSpeed = 70;
	m_tFrame.sFrameEnd = 10;
	m_tFrame.dwTime = 0;
}

CEnemy_Baroness::~CEnemy_Baroness()
{
}

void CEnemy_Baroness::Initialize()
{
}

int CEnemy_Baroness::Update()
{
	if (m_bDead)
		m_eCurState = ANIM_DEAD;
	return OBJ_NOEVENT;
}

void CEnemy_Baroness::Late_Update()
{
	//Change_AnimState();
	Move_ImageFrame();
	Change_FrameInfo();
}

void CEnemy_Baroness::Render(HDC hDC)
{
	if (m_eCurState == ANIM_END)
		return;

	HDC hMemDC = CBmpMgr::Get_Instance()->Find_Img(L"Stage3_Baroness");
	//Rectangle(hDC, (int)ScrollMgr->Get_ScrollX() + m_tRect.left, m_tRect.top, (int)ScrollMgr->Get_ScrollX() + m_tRect.right, m_tRect.bottom);
	GdiTransparentBlt(hDC,
		550, 100,
		300, 300,
		hMemDC,
		m_tFrame.sFrameStart * 400,
		m_tFrame.sMotion * 400,
		400,
		400,
		(int)RGB(3, 3, 3));
}

void CEnemy_Baroness::Release()
{
}

void CEnemy_Baroness::Move_ImageFrame()
{
	if (m_tFrame.dwTime + m_tFrame.dwSpeed < GetTickCount())
	{
		++m_tFrame.sFrameStart;
		if(m_eCurState == ANIM_THROW && m_tFrame.sFrameStart == 6)
			ObjMgr->Add_Object(OBJ_ENEMY, CAbstractFactory<CBullet_BaronessHead>::Create());
			
		if (m_tFrame.sFrameStart > m_tFrame.sFrameEnd)
		{
			m_tFrame.sFrameStart = 0;
			switch (m_eCurState)
			{
			case ANIM_SHOTREADY:
				ObjMgr->Add_Object(OBJ_ENEMY_PARRY, CAbstractFactory<CBullet_Baroness>::Create());
				m_eCurState = ANIM_SHOT;
				SoundMgr->PlaySoundW(L"Balloon.wav", SOUND_EFFECT, 1.f);
				break;
			case ANIM_SHOT:
				m_dwLastShotTime = GetTickCount();
				m_eCurState = ANIM_END;
				break;
			case ANIM_COMEUP:
				m_eCurState = ANIM_INTRO;
				m_dwLastShotTime = GetTickCount();
				SoundMgr->PlaySoundW(L"BaronessIntro.wav", SOUND_EFFECT, 1.f);
				break;
			case ANIM_INTRO:
				m_eCurState = ANIM_IDLE;
				break;
			case ANIM_IDLE:
				if (m_dwLastShotTime + STAGE3_BARONESS_HEAD_COOLDOWN <= GetTickCount())
				{
					m_eCurState = ANIM_THROW;
					SoundMgr->PlaySoundW(L"BaronessEffort.wav", SOUND_EFFECT, 1.f);
					m_dwLastShotTime = GetTickCount();
				}
				break;
			case ANIM_THROW:
				m_eCurState = ANIM_IDLE;
				break;
			case ANIM_DEAD:
				break;
			case ANIM_END:
				if (m_bRideOnCake)
				{
					m_eCurState = ANIM_COMEUP;
				}
				else if (m_dwLastShotTime + STAGE3_BARONESS_SHOT_COOLDOWN <= GetTickCount())
				{
					m_eCurState = ANIM_SHOTREADY;
				}
				break;
			default:
				break;
			}
		}

		m_tFrame.dwTime = GetTickCount();
	}
}

void CEnemy_Baroness::Change_FrameInfo()
{
	if (m_ePreState != m_eCurState)
	{
		m_tFrame.sFrameStart = 0;
		m_tFrame.sMotion = (short)m_eCurState;
		m_tFrame.dwTime = GetTickCount();
		m_tFrame.dwSpeed = 70;
		
		switch (m_eCurState)
		{
		case ANIM_SHOTREADY:
			m_tFrame.sFrameEnd = 6;
			break;
		case ANIM_SHOT:
			m_tFrame.sFrameEnd = 9;
			break;
		case ANIM_COMEUP:
			m_tFrame.sFrameEnd = 6;
			break;
		case ANIM_INTRO:
			m_tFrame.sFrameEnd = 9;
			break;
		case ANIM_IDLE:
			m_tFrame.sFrameEnd = 10;
			break;
		case ANIM_THROW:
			m_tFrame.sFrameEnd = 11;
			break;
		case ANIM_DEAD:
			m_tFrame.sFrameEnd = 2;
			break;
		case ANIM_END:
			m_tFrame.sFrameEnd = 8;
			break;
		}

		m_ePreState = m_eCurState;
	}
}

void CEnemy_Baroness::Change_AnimState()
{
	if (m_bDead)
	{
		m_eCurState = ANIM_DEAD;
	}
	else
	{
		if (m_bRideOnCake)
		{
			if (m_eCurState == ANIM_END)
			{
				m_eCurState = ANIM_COMEUP;
			}
		}
		else
		{
		}
	}
}
