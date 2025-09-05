#include "stdafx.h"
#include "Player.h"
#include "SceneMgr.h"

CPlayer::CPlayer()
{
	m_tInfo = { 100, 100, PLAYER_WIDTH, PLAYER_HEIGHT };

	m_iHp = 7;
	m_dwLastDashTime = 0;
	m_dwDamagedTime = 0;
	m_fJumpPower = 25.f;
	m_fCurJumpTime = 0.f;
	m_fJumpTopTime = m_fJumpPower / GRAVITY;
	m_fJumpTotalTick = 30.f;
	m_fJumpCurveLean = m_fJumpPower / (m_fJumpTopTime * m_fJumpTopTime);

	m_ePreState = ANIM_END;
	m_eCurState = ANIM_STAND;
}

CPlayer::~CPlayer()
{
	Release();
}

void CPlayer::Initialize()
{
}

int CPlayer::Update()
{
	if (m_bDead)
	{
		return OBJ_NOEVENT;
	}

	if (KeyMgr->Key_Down('B'))
		Parry();

	Get_Key();

	if (!m_bExDoing)
		Move();

	__super::Update_Rect();
	return OBJ_NOEVENT;
}

void CPlayer::Late_Update()
{
	if (m_eCurState == ANIM_END)
		return;

	Change_AnimState();
	Move_ImageFrame();
	Change_FrameInfo();
	Offset();	
}

void CPlayer::Render(HDC hDC)
{
	if (!m_bDead && m_dwDamagedTime + PLAYER_BASE_IMUNE_TIME > GetTickCount())
		if ((GetTickCount() % 10) < 4)
			return;

	HDC hMemDC = BmpMgr->Find_Img(((m_bLookDir == LOOK_LEFT) ? L"Player_Left" : L"Player_Right"));

	//Rectangle(hDC, (int)ScrollMgr->Get_ScrollX() + m_tRect.left, m_tRect.top, (int)ScrollMgr->Get_ScrollX() + m_tRect.right, m_tRect.bottom);
	
	GdiTransparentBlt(hDC,
		(int)(m_tInfo.fX  - PLAYER_IMAGE_WIDTH * 0.5f) + (int)ScrollMgr->Get_ScrollX(),
		(int)(m_tRect.bottom - (PLAYER_HEIGHT * 0.5f) - PLAYER_IMAGE_HEIGHT * 0.5f - 15),
		PLAYER_IMAGE_WIDTH,
		PLAYER_IMAGE_HEIGHT,
		hMemDC,
		m_tFrame.sFrameStart * 300,
		m_tFrame.sMotion * 180,
		300,
		180,
		(int)RGB(3, 3, 3));


	TCHAR		m_szFPS[32];
	swprintf_s(m_szFPS, L"%f", m_tInfo.fX);
	SetWindowText(g_hWnd, m_szFPS);
}

void CPlayer::Release()
{
	Safe_Delete(m_Weapons.front());
	if (m_Weapons.size() > 1)
		Safe_Delete(m_Weapons.back());
}

void CPlayer::Get_Key()
{
	if (KeyMgr->Key_Down(VK_TAB) && m_Weapons.size() > 1)
		swap(m_Weapons.front(), m_Weapons.back());

	if (m_bDamaging)
		return;

	if (m_iEx >= 100 && KeyMgr->Key_Down(VK_C) && !m_bExDoing)
	{
		m_iEx -= 100;
		m_bExDoing = true;
		m_tMovement.fX = 0.f;
	}
	else if (m_bCanDash && (m_dwLastDashTime + PLAYER_BASE_DASH_COOLDOWN <= GetTickCount()) && KeyMgr->Key_Down(VK_SHIFT))
	{
		SoundMgr->PlaySound(L"PlayerDash.wav", SOUND_EFFECT, 1.f);
		m_tMovement.fX = 10.f * (m_bLookDir == LOOK_LEFT ? -1.f : 1.f);
		m_dwLastDashTime = GetTickCount();
		m_bCanDash = false;
		m_bDashing = true;
	}

	if (m_bDashing || m_bExDoing) return;

	if (KeyMgr->Key_Pressing(VK_RIGHT))
	{
		m_bLookDir = LOOK_RIGHT;
		m_tMovement.fX = 5.f;
		m_eHoriState = HORI_RUN;
	}
	else if (KeyMgr->Key_Pressing(VK_LEFT))
	{
		m_bLookDir = LOOK_LEFT;
		m_tMovement.fX = -5.f;
		m_eHoriState = HORI_RUN;
	}
	else
	{
		m_tMovement.fX = 0.f;
		m_eHoriState = HORI_STAND;
	}

	if (KeyMgr->Key_Down(VK_SPACE))
	{
		if (m_eVertState == VERT_STAND)
		{
			SoundMgr->PlaySound(L"PlayerJump.wav", SOUND_EFFECT, 1.f);

			m_eVertState = VERT_JUMP;
			m_bCanParry = true;
		}
		else if(m_bCanParry)
		{
			m_bCanParry = false;
			m_bParrying = true;
		}
	}

	if (m_eHoriState == HORI_STAND && m_eVertState == VERT_STAND)
	{
		if (KeyMgr->Key_Pressing(VK_DOWN))
		{
			if (!m_bSneak)
			{
				m_tInfo.fCY = PLAYER_HEIGHT_SNEAK;
				m_tInfo.fY += ((PLAYER_HEIGHT - PLAYER_HEIGHT_SNEAK) * 0.5f);
			}
			m_bSneak = true;
		}
		else 
		{
			if (KeyMgr->Key_Up(VK_DOWN))
			{
				m_tInfo.fCY = PLAYER_HEIGHT;
				m_tInfo.fY -= ((PLAYER_HEIGHT - PLAYER_HEIGHT_SNEAK) * 0.5f);
			}
			m_bSneak = false;
		}
	}
	else
	{
		if (m_bSneak)
		{
			m_tInfo.fCY = PLAYER_HEIGHT;
			m_tInfo.fY -= ((PLAYER_HEIGHT - PLAYER_HEIGHT_SNEAK) * 0.5f);
		}
		m_bSneak = false;
	}

	m_bLookUp = KeyMgr->Key_Pressing(VK_UP);
	if (KeyMgr->Key_Pressing(VK_X))
	{
		m_bShoot = true;

		m_Weapons.front()->Shot(m_tMovement.fX, m_bLookDir, m_bLookUp);
	}
	else
	{
		m_bShoot = false;
	}
}

void CPlayer::Move()
{
	LineMgr->Collision_Line_Wall(m_tInfo, m_tMovement.fX);
	

	if (m_bDashing)
	{
		LineMgr->Collision_Line_Dash(m_tInfo);
	}


	else if (m_eVertState == VERT_JUMP) 
	{
		m_tInfo.fY -= m_fJumpCurveLean * powf((m_fCurJumpTime - m_fJumpTopTime), 2);
		m_fCurJumpTime += m_fJumpTopTime / (m_fJumpTotalTick * 0.5f);

		if (m_fCurJumpTime >= m_fJumpTopTime) 
		{
			m_eVertState = VERT_FALL;
		}
	}


	else if (m_eVertState == VERT_FALL) 
	{
		if (m_fCurJumpTime < m_fJumpTopTime) { m_fCurJumpTime = m_fJumpTopTime; }

		float fMoveY = m_fJumpCurveLean * powf((m_fCurJumpTime - m_fJumpTopTime), 2);
		
		m_fCurJumpTime += m_fJumpTopTime / (m_fJumpTotalTick * 0.5f);

		bool bOnGround = CLineMgr::Get_Instance()->Collision_Line_Vertical(m_tInfo, fMoveY);

		if (bOnGround) 
		{
			SoundMgr->PlaySound(L"PlayerLand.wav", SOUND_EFFECT, 1.f);
			m_fCurJumpTime = 0.f;
			m_eVertState = VERT_STAND;
			m_bCanDash = true;
			m_bParrying = false;
			m_bCanParry = true;
			EffectMgr->Add_Effect(new CEffect(L"Eft_Player_LandDust", { m_tInfo.fX, m_tInfo.fY + m_tInfo.fCY * 0.3f, 100, 50 }));
		}
	}


	else
	{
		bool bOnGround = CLineMgr::Get_Instance()->Collision_Line_Vertical(m_tInfo, GRAVITY);
		if (!bOnGround) 
		{ 
			m_eVertState = VERT_FALL;
		}
	}
}

void CPlayer::Offset()
{
	float	fOffsetminX = 350.f;
	float	fOffsetmaxX = 450.f;

	float	fOffsetminY = 0.f;
	float	fOffsetmaxY = 600.f;

	float fScrollX = CScrollMgr::Get_Instance()->Get_ScrollX();
	float fScrollY = CScrollMgr::Get_Instance()->Get_ScrollY();

	if (m_tInfo.fX + fScrollX < fOffsetminX)
		CScrollMgr::Get_Instance()->Add_ScrollX(max(5, -m_tMovement.fX));

	if (fOffsetmaxX < m_tInfo.fX + fScrollX)
		CScrollMgr::Get_Instance()->Add_ScrollX(min(-5, -m_tMovement.fX));
}

void CPlayer::Parry()
{
	SoundMgr->PlaySound(L"PlayerParry.wav", SOUND_EFFECT, 1.f);
	EffectMgr->Add_Effect(new CEffect(L"Eft_Player_Parry", { m_tInfo.fX, m_tInfo.fY, 100, 100 }));
	Sleep(150);
	Add_Ex(100);
	m_eVertState = VERT_JUMP;
	m_bCanParry = true;
	m_bParrying = false;
	m_fCurJumpTime = m_fJumpTopTime / (m_fJumpTotalTick * 0.5f);
}

void CPlayer::Get_Damaged(const int& _iDamage)
{
	if (m_dwDamagedTime + PLAYER_BASE_IMUNE_TIME > GetTickCount())
		return;
	if (m_bDead)
		return;

	m_iHp -= _iDamage;

	if (m_iHp <= 0)
	{
		SoundMgr->StopAll();
		SoundMgr->PlaySound(L"PlayerDead.mp3", SOUND_EFFECT, 0.3f);
		m_bDead = true;
		m_tMovement.fX = 0.f;
		m_bDamaging = true;
		m_bParrying = false;
		m_bDashing = false;
		m_bExDoing = false;
		m_dwDamagedTime = GetTickCount();
		return;
	}

	SoundMgr->PlaySound(L"PlayerDamaged.wav", SOUND_EFFECT, 1.f);
	EffectMgr->Add_Effect(new CEffect(L"Eft_Player_Damaged", { m_tInfo.fX, m_tInfo.fY, 170, 170 }));
	m_eVertState = VERT_JUMP;
	m_fCurJumpTime = (m_fJumpTopTime / (m_fJumpTotalTick * 0.5f)) * 2.f;

	m_tMovement.fX = 0.f;
	m_bDamaging = true;
	m_bParrying = false;
	m_bDashing = false;
	m_bExDoing = false;
	m_dwDamagedTime = GetTickCount();

}

void CPlayer::Change_AnimState()
{
	if (m_bDead)
	{
		m_eCurState = ANIM_DEAD;
	}
	else
	{
		if (m_bDamaging)
			m_eCurState = ANIM_DAMAGE;
		else if (m_bExDoing)
			m_eCurState = ANIM_EX;
		else if (m_bDashing)
			m_eCurState = ANIM_DASH;
		else
		{
			if (m_eVertState != VERT_STAND)		//공중에 있을 때
			{
				if (m_bParrying)
					m_eCurState = ANIM_PARRY;
				else
					m_eCurState = ANIM_JUMP;
			}
			else								//땅에 있을 때
			{
				if (m_eHoriState == HORI_RUN)	//달리기 상태
				{
					if (m_bShoot)
					{
						if (m_bLookUp)
							m_eCurState = ANIM_RUNUPSHOT;
						else
							m_eCurState = ANIM_RUNSHOT;
					}
					else
						m_eCurState = ANIM_RUN;
				}
				else if (m_bSneak)	//웅크린상태
				{
					if (m_bShoot)
						m_eCurState = ANIM_SNEAKSHOT;
					else
						m_eCurState = ANIM_SNEAKIDLE;
				}
				else
				{
					if (m_bShoot)
					{
						if (m_bLookUp)
							m_eCurState = ANIM_UPSHOT;
						else
							m_eCurState = ANIM_SHOT;
					}
					else
						m_eCurState = ANIM_STAND;
				}
			}
		}
	}
}

void CPlayer::Change_FrameInfo()
{
	if (m_ePreState != m_eCurState)
	{
		m_tFrame.sFrameStart = 0;
		m_tFrame.sMotion = (short)m_eCurState;
		m_tFrame.dwTime = GetTickCount();

		switch (m_eCurState)
		{
		case ANIM_STAND:
			m_tFrame.sFrameEnd = 7;
			m_tFrame.dwSpeed = 60;
			break;
		case ANIM_SHOT:
			m_tFrame.sFrameEnd = 2;
			m_tFrame.dwSpeed = 70;
			break;
		case ANIM_UPSHOT:
			m_tFrame.sFrameEnd = 2;
			m_tFrame.dwSpeed = 70;
			break;
		case ANIM_EX:
			m_tFrame.sFrameEnd = 6;
			m_tFrame.dwSpeed = 60;
			break;
		case ANIM_RUN:
			m_tFrame.sFrameEnd = 15;
			m_tFrame.dwSpeed = 45;
			break;
		case ANIM_RUNSHOT:
			m_tFrame.sFrameEnd = 15;
			m_tFrame.dwSpeed = 45;
			break;
		case ANIM_RUNUPSHOT:
			m_tFrame.sFrameEnd = 15;
			m_tFrame.dwSpeed = 50;
			break;
		case ANIM_DASH:
			m_tFrame.sFrameEnd = 7;
			m_tFrame.dwSpeed = 30;
			break;
		case ANIM_JUMP:
			m_tFrame.sFrameEnd = 7;
			m_tFrame.dwSpeed = 40;
			break;
		case ANIM_PARRY:
			m_tFrame.sFrameEnd = 7;
			m_tFrame.dwSpeed = 30;
			break;
		case ANIM_SNEAKSTART:
			m_tFrame.sFrameEnd = 6;
			m_tFrame.dwSpeed = 50;
			break;
		case ANIM_SNEAKIDLE:
			m_tFrame.sFrameEnd = 7;
			m_tFrame.dwSpeed = 50;
			break;
		case ANIM_SNEAKSHOT:
			m_tFrame.sFrameEnd = 2;
			m_tFrame.dwSpeed = 50;
			break;
		case ANIM_DAMAGE:
			m_tFrame.sFrameEnd = 5;
			m_tFrame.dwSpeed = 50;
			break;
		case ANIM_DEAD:
			m_tFrame.sFrameEnd = 8;
			m_tFrame.dwSpeed = 50;
			break;
		case ANIM_END:					//For Exit Scene
			m_tFrame.sFrameStart = 16;
			m_tFrame.sMotion = ANIM_DEAD;
			m_tFrame.dwTime = 16;
			m_tFrame.sFrameEnd = 8;
			m_tFrame.dwSpeed = 5000;
			break;
		default:
			break;
		}
		m_ePreState = m_eCurState;
	}
}

GHOST CPlayer::Get_GhostInfo()
{
	GHOST ghost = {m_bLookDir, 
		m_tInfo.fX - PLAYER_IMAGE_WIDTH * 0.5f,
		m_tRect.bottom - (PLAYER_HEIGHT * 0.5f) - PLAYER_IMAGE_HEIGHT * 0.5f - 15,
		m_tFrame.sFrameStart, m_tFrame.sMotion
	};

	return ghost;
}

void CPlayer::Set_Weapon(CWeapon* _pFstWeapon, CWeapon* _pSecWeapon)
{
	m_Weapons.push_back(_pFstWeapon);

	if (_pSecWeapon)
	{
		m_Weapons.push_back(_pSecWeapon);
	}

}

void CPlayer::Move_ImageFrame()
{
	if (m_tFrame.dwTime + m_tFrame.dwSpeed < (DWORD)GetTickCount())
	{
		++m_tFrame.sFrameStart;
	
		if (m_tFrame.sFrameStart > m_tFrame.sFrameEnd)
		{
			m_tFrame.sFrameStart = 0;

			switch (m_tFrame.sMotion)
			{
			case ANIM_DAMAGE:
				m_bDamaging = false;
				break;
			case ANIM_DASH:
				m_eVertState = VERT_FALL;
				m_fCurJumpTime = m_fJumpTopTime;
				m_bDashing = false;
				break;
			case ANIM_PARRY:
				m_bParrying = false;
				break;
			case ANIM_EX:
				m_eVertState = VERT_FALL;
				m_fCurJumpTime = m_fJumpTopTime;
				if (m_bDashing) { m_bDashing = false; }
				m_bExDoing = false;
				m_Weapons.front()->Ex(m_bLookDir);
				EffectMgr->Add_Effect(new CEffect(L"Eft_Player_ExDust", { m_tInfo.fX, m_tInfo.fY, 130, 130 }));
				break;
			case ANIM_DEAD:
				m_eCurState = ANIM_END;
				EffectMgr->StageEnding(END_DEAD);
				break;
			default:
				break;
			}
		}

		m_tFrame.dwTime = (DWORD)GetTickCount();
	}
}
