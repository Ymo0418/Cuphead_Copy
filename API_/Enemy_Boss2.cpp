#include "stdafx.h"
#include "Enemy_Boss2.h"


CEnemy_Boss2::CEnemy_Boss2()
{
	m_tInfo = { 630, 290, 60, 130 };
	
	m_ePreState = ANIM_END;
	m_eCurState = ANIM_IDLE;

	m_iHp = 1000;
	m_tFrame.sFrameEnd = 100;
	m_tFrame.dwTime = 0;
	m_dwVineTime = 0;
	m_dwRainTime = 0;
	m_dwPetalTime = 0;
	m_dwExTime = 0;

	CObj* pBody = CAbstractFactory<CEnemy>::Create();
	pBody->Set_Destroyable(false);
	pBody->Set_Pos(m_tInfo.fX + 50, 450);
	pBody->Set_Size(200, 320);
	ObjMgr->Add_Object(OBJ_ENEMY_CANTHIT, pBody);
}

CEnemy_Boss2::~CEnemy_Boss2()
{
}

void CEnemy_Boss2::Initialize()
{

}

int CEnemy_Boss2::Update()
{
	if(m_iHp <= 690)
		m_bEmpowered = true;
	if (m_iHp <= 0 && !m_bEndTrigger)
	{
		m_eCurState = ANIM_DEAD;
		m_bEndTrigger = true;
		EffectMgr->StageEnding(END_KNACK);
		SoundMgr->StopAll();
		SoundMgr->PlaySound(L"StageWin.mp3", SOUND_EFFECT, 1.f);
	}

	if (m_eCurState == ANIM_NEXTIDLE)
	{
		Empowered_Act();
	}

	__super::Update_Rect();
	return OBJ_NOEVENT;
}

void CEnemy_Boss2::Late_Update()
{
	Move_ImageFrame();
	Change_FrameInfo();
}

void CEnemy_Boss2::Render(HDC hDC)
{
	HDC hMemDC = CBmpMgr::Get_Instance()->Find_Img(L"Stage2_Boss");

	//Rectangle(hDC, (int)ScrollMgr->Get_ScrollX() + m_tRect.left, m_tRect.top, (int)ScrollMgr->Get_ScrollX() + m_tRect.right, m_tRect.bottom);

	GdiTransparentBlt(hDC,
		430 + (int)ScrollMgr->Get_ScrollX(),
		60,
		450,
		530,
		hMemDC,
		m_tFrame.sFrameStart * 600,
		m_tFrame.sMotion * 700,
		600,
		700,
		(int)RGB(3, 3, 3));
}

void CEnemy_Boss2::Release()
{
}

void CEnemy_Boss2::Change_AnimState()
{
}

void CEnemy_Boss2::Move_ImageFrame()
{
	if (m_tFrame.dwTime + m_tFrame.dwSpeed < (DWORD)GetTickCount())
	{
		++m_tFrame.sFrameStart;
		if (m_tFrame.sFrameStart > m_tFrame.sFrameEnd)
		{
			m_tFrame.sFrameStart = 0;

			switch (m_eCurState)
			{
			case ANIM_IDLE:
				if (m_bEmpowered)
					m_eCurState = ANIM_NEXT;
				else
					Select_Act();
				break;
			case ANIM_FIRESTART:
				ObjMgr->Add_Object(OBJ_ENEMY, CAbstractFactory<CEnemy_Boomerang>::Create());
				m_eCurState = ANIM_FIREEND;
				break;
			case ANIM_FIREEND:
				m_eCurState = ANIM_IDLE;
				break;
			case ANIM_RAINSTART:
				m_eCurState = ANIM_RAIN;
				SoundMgr->PlaySound(L"RainLoop.wav", SOUND_EFFECT, .8f);
				break;
			case ANIM_RAIN:
				ObjMgr->Add_Object(OBJ_ENEMY, CAbstractFactory<CEnemy_Rain>::Create());

				if (m_iActCount == 0)
					m_eCurState = ANIM_RAINEND;
				else
					--m_iActCount;
				break;
			case CEnemy_Boss2::ANIM_RAINEND:
				m_eCurState = ANIM_IDLE;
				break;
			case CEnemy_Boss2::ANIM_NEXT:
				ObjMgr->Add_Object(OBJ_ENEMY_CANTHIT, CAbstractFactory<CEnemy_Vine>::Create());
				SoundMgr->PlaySound(L"Vine.wav", SOUND_EFFECT, .8f);
				m_eCurState = ANIM_NEXTIDLE;
				m_dwExTime = GetTickCount();
				m_dwRainTime = GetTickCount();
				m_dwVineTime = GetTickCount();
				m_dwPetalTime = GetTickCount();
				m_dwExTime = 0;
				break;
			case CEnemy_Boss2::ANIM_NEXTIDLE:
			case ANIM_DEAD:
			case CEnemy_Boss2::ANIM_END:
			default:
				break;
			}
		}
		

		m_tFrame.dwTime = (DWORD)GetTickCount();
	}
}

void CEnemy_Boss2::Change_FrameInfo()
{
	if (m_ePreState != m_eCurState)
	{
		m_tFrame.sFrameStart = 0;
		m_tFrame.sMotion = (short)m_eCurState;
		m_tFrame.dwTime = GetTickCount();
		switch (m_eCurState)
		{
		case CEnemy_Boss2::ANIM_IDLE:
			m_tFrame.sFrameStart = 5;
			m_tFrame.sFrameEnd = 11;
			m_tFrame.dwSpeed = 100;
			break;
		case CEnemy_Boss2::ANIM_FIRESTART:
			m_tFrame.sFrameEnd = 10;
			m_tFrame.dwSpeed = 100;
			break;
		case CEnemy_Boss2::ANIM_FIREEND:
			m_tFrame.sFrameEnd = 10;
			m_tFrame.dwSpeed = 100;
			break;
		case CEnemy_Boss2::ANIM_RAINSTART:
			m_tFrame.sFrameEnd = 5;
			m_tFrame.dwSpeed = 100;
			break;
		case CEnemy_Boss2::ANIM_RAIN:
			m_tFrame.sFrameEnd = 7;
			m_tFrame.dwSpeed = 100;
			break;
		case CEnemy_Boss2::ANIM_RAINEND:
			m_tFrame.sFrameEnd = 5;
			m_tFrame.dwSpeed = 100;
			break;
		case CEnemy_Boss2::ANIM_NEXT:
			m_tFrame.sFrameEnd = 8;
			m_tFrame.dwSpeed = 100;
			break;
		case CEnemy_Boss2::ANIM_NEXTIDLE:
			m_tFrame.sFrameEnd = 9;
			m_tFrame.dwSpeed = 100;
			break;
		case ANIM_DEAD:
			m_tFrame.sFrameEnd = 5;
			m_tFrame.dwSpeed = 100;
		case CEnemy_Boss2::ANIM_END:
			break;
		default:
			break;
		}
		m_ePreState = m_eCurState;
	}
}

void CEnemy_Boss2::Select_Act()
{
	if ((rand() % 10) >= 4)
		return;

	switch (rand() % 2 + 1)
	{
	case ACT_RAIN:
		m_iActCount = rand() % 3 + 2;
		m_eCurState = ANIM_RAINSTART;
		SoundMgr->PlaySound(L"RainStart.wav", SOUND_EFFECT, .8f);
		break;
	case ACT_FIRE:
		m_eCurState = ANIM_FIRESTART;
		break;
	}
}

void CEnemy_Boss2::Empowered_Act()
{
	DWORD curTime = GetTickCount();
	CObj* pObj = nullptr;

	if (m_dwExTime + STAGE2_BOSS_EX_COOLDOWN <= curTime)
	{
		pObj = new CEnemy_PlatformVine(VINE_LEFT);
		ObjMgr->Add_Object(OBJ_ENEMY_CANTHIT, pObj);
		pObj = new CEnemy_PlatformVine(VINE_MID);
		ObjMgr->Add_Object(OBJ_ENEMY_CANTHIT, pObj);
		pObj = new CEnemy_PlatformVine(VINE_RIGHT);
		ObjMgr->Add_Object(OBJ_ENEMY_CANTHIT, pObj);

		pObj = new CEnemy_Petal(true);
		ObjMgr->Add_Object(OBJ_ENEMY_PARRY, pObj);
		pObj = new CEnemy_Petal(false);
		ObjMgr->Add_Object(OBJ_ENEMY_PARRY, pObj);

		m_dwRainTime = curTime + 5000;		
		m_dwVineTime = curTime;
		m_dwPetalTime = curTime;
		m_dwExTime = curTime;

		return;
	}

	if (m_dwRainTime + STAGE2_BOSS_RAIN_COOLDOWN <= curTime)
	{
		ObjMgr->Add_Object(OBJ_ENEMY, CAbstractFactory<CEnemy_Rain>::Create());
		m_dwRainTime = curTime;
	}

	if (m_dwVineTime + STAGE2_BOSS_VINE_COOLDOWN <= curTime)
	{
		m_iActCount = rand() % 2 + 1;

		if (rand() % 2)
		{
			pObj = new CEnemy_PlatformVine(VINE_LEFT);
			ObjMgr->Add_Object(OBJ_ENEMY_CANTHIT, pObj);
			--m_iActCount;
		}

		if (m_iActCount == 2)
		{
			pObj = new CEnemy_PlatformVine(VINE_MID);
			ObjMgr->Add_Object(OBJ_ENEMY_CANTHIT, pObj);
			pObj = new CEnemy_PlatformVine(VINE_RIGHT);
			ObjMgr->Add_Object(OBJ_ENEMY_CANTHIT, pObj);
		}
		else if (m_iActCount == 1)
		{
			pObj = new CEnemy_PlatformVine(((rand() % 2) ? VINE_MID : VINE_RIGHT));
			ObjMgr->Add_Object(OBJ_ENEMY_CANTHIT, pObj);
		}

		m_dwVineTime = curTime;
	}


}