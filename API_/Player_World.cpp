#include "stdafx.h"
#include "Player_World.h"


CPlayer_World::CPlayer_World()
{
	m_tInfo.fCX = PLAYER_BASE_WORLD_SIZEX;
	m_tInfo.fCY = PLAYER_BASE_WORLD_SIZEY;
	m_ePreState = ANIM_END;
	m_eCurState = ANIM_D;
}

CPlayer_World::~CPlayer_World()
{
}

void CPlayer_World::Initialize()
{
}

int CPlayer_World::Update()
{
	Get_Key();
	Move();

	__super::Update_Rect();
	return OBJ_NOEVENT;
}

void CPlayer_World::Late_Update()
{
	Change_AnimState();
	Move_ImageFrame();
	Change_FrameInfo();
	Offset();
}

void CPlayer_World::Render(HDC hDC)
{
	HDC hMemDC = CBmpMgr::Get_Instance()->Find_Img(L"Player_World");

	//Rectangle(hDC,  m_tRect.left	+ (int)ScrollMgr->Get_ScrollX(), 
	//				m_tRect.top		+ (int)ScrollMgr->Get_ScrollY(), 
	//				m_tRect.right	+ (int)ScrollMgr->Get_ScrollX(), 
	//				m_tRect.bottom	+ (int)ScrollMgr->Get_ScrollY());
	
	GdiTransparentBlt(hDC,
		(int)(m_tInfo.fX - 25) + (int)ScrollMgr->Get_ScrollX(),
		(int)(m_tInfo.fY - 25) + (int)ScrollMgr->Get_ScrollY(),
		50,
		50,
		hMemDC,
		m_tFrame.sFrameStart * 79,
		m_tFrame.sMotion * 87,
		79,
		87,
		(int)RGB(99, 92, 99));
		
}

void CPlayer_World::Release()
{
}

void CPlayer_World::Get_Key()
{
	if (KeyMgr->Key_Pressing(VK_RIGHT))
	{
		m_tMovement.iX = PLAYER_BASE_WORLD_SPEED;
	}
	else if (KeyMgr->Key_Pressing(VK_LEFT))
	{
		m_tMovement.iX = -PLAYER_BASE_WORLD_SPEED;
	}
	else
	{
		m_tMovement.iX = 0;
	}

	if (KeyMgr->Key_Pressing(VK_DOWN))
	{
		m_tMovement.iY = PLAYER_BASE_WORLD_SPEED;
	}
	else if (KeyMgr->Key_Pressing(VK_UP))
	{
		m_tMovement.iY = -PLAYER_BASE_WORLD_SPEED;
	}
	else
	{
		m_tMovement.iY = 0;
	}
}

void CPlayer_World::Move()
{
	TileMgr->Collision_Tile(m_tInfo, m_tMovement.iX, m_tMovement.iY);
}

void CPlayer_World::Offset()
{
	const float  fOffsetX = 400.f;
	const float  fOffsetY = 300.f;
	const float& fScrollX = CScrollMgr::Get_Instance()->Get_ScrollX();
	const float& fScrollY = CScrollMgr::Get_Instance()->Get_ScrollY();
	const float& fDiffX = (m_tInfo.fX + fScrollX) - fOffsetX;
	const float& fDiffY = (m_tInfo.fY + fScrollY) - fOffsetY;

	if (fDiffX)
		CScrollMgr::Get_Instance()->Add_ScrollX(-fDiffX);

	if (fDiffY)
		CScrollMgr::Get_Instance()->Add_ScrollY(-fDiffY);
}

void CPlayer_World::Move_ImageFrame()
{
	if (m_tMovement.iX == 0 && m_tMovement.iY == 0)
	{
		m_tFrame.sFrameStart = 0;
		return;
	}

	if (m_tFrame.dwTime + m_tFrame.dwSpeed < (DWORD)GetTickCount())
	{
		++m_tFrame.sFrameStart;

		if (m_tFrame.sFrameStart > m_tFrame.sFrameEnd)
		{
			m_tFrame.sFrameStart = 1;
		}

		m_tFrame.dwTime = (DWORD)GetTickCount();
	}
}

void CPlayer_World::Change_AnimState()
{
	if (!m_tMovement.iX && !m_tMovement.iY)
		return;

	if (m_tMovement.iX > 0)
		if (m_tMovement.iY > 0)
			m_eCurState = ANIM_RD;
		else if(m_tMovement.iY < 0)
			m_eCurState = ANIM_RU;
		else
			m_eCurState = ANIM_R;

	else if (m_tMovement.iX < 0)
		if (m_tMovement.iY > 0)
			m_eCurState = ANIM_LD;
		else if (m_tMovement.iY < 0)
			m_eCurState = ANIM_LU;
		else
			m_eCurState = ANIM_L;

	else
		if (m_tMovement.iY > 0)
			m_eCurState = ANIM_D;
		else
			m_eCurState = ANIM_U;
}

void CPlayer_World::Change_FrameInfo()
{
	if (m_ePreState != m_eCurState)
	{
		m_tFrame.sMotion = (short)m_eCurState;
		m_tFrame.dwTime = GetTickCount();

		m_tFrame.sFrameEnd = 11;
		m_tFrame.dwSpeed = 70;

		m_ePreState = m_eCurState;
	}
}
