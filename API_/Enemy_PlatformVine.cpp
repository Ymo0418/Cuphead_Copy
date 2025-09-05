#include "stdafx.h"
#include "Enemy_PlatformVine.h"


CEnemy_PlatformVine::CEnemy_PlatformVine(const int& _iOption)
{
	switch (_iOption)
	{
	case VINE_LEFT:
		m_tInfo.fX = 120;
		break;
	case VINE_MID:
		m_tInfo.fX = 275;
		break;
	case VINE_RIGHT:
		m_tInfo.fX = 430;
		break;
	}

	m_bDestroyable = false;
	m_ePreState = VINE_END;
	m_eCurState = VINE_READY;

	m_iHp = 1;
	m_tInfo.fY = 470;
	m_tInfo.fCX = 70;
	m_tInfo.fCY = 150;

	m_tFrame.dwSpeed = 110;
	m_tFrame.dwTime = GetTickCount();
	m_tFrame.sFrameStart = 0;
	m_tFrame.sFrameEnd = 17;
}

CEnemy_PlatformVine::~CEnemy_PlatformVine()
{
}

void CEnemy_PlatformVine::Initialize()
{
}

int CEnemy_PlatformVine::Update()
{
	if (m_bDead)
		return OBJ_DEAD;

	__super::Update_Rect();
	return OBJ_NOEVENT;
}

void CEnemy_PlatformVine::Late_Update()
{
	Move_ImageFrame();
	Change_FrameInfo();
}

void CEnemy_PlatformVine::Render(HDC hDC)
{
	HDC hMemDC = BmpMgr->Find_Img(L"Stage2_PlatformVine");

	//Rectangle(hDC, m_tRect.left, m_tRect.top, m_tRect.right, m_tRect.bottom);
	GdiTransparentBlt(hDC,
		(int)m_tInfo.fX -50, 230,
		100, 320,
		hMemDC,
		int(170 * (m_tFrame.sFrameStart > 8 ? 
				8 - m_tFrame.sFrameStart % 9 : 
				m_tFrame.sFrameStart)),
		0,
		170,
		500,
		(int)RGB(3, 3, 3));
}

void CEnemy_PlatformVine::Release()
{
}

void CEnemy_PlatformVine::Move_ImageFrame()
{

	if (m_tFrame.dwTime + m_tFrame.dwSpeed <= (DWORD)GetTickCount())
	{
		++m_tFrame.sFrameStart;

		switch (m_eCurState)
		{
		case VINE_READY:
			if (m_tFrame.sFrameStart == 4)
			{
				m_eCurState = VINE_WAIT;
				--m_tFrame.sFrameStart;
			}
			break;
		case VINE_WAIT:
			m_eCurState = VINE_ATTACK;
			--m_tFrame.sFrameStart;
 			break;
		case VINE_ATTACK:
			m_tInfo.fY -= 17;
			m_tInfo.fCY += 2 * 13;
			if (m_tFrame.sFrameStart == 8)
			{
				m_eCurState = VINE_DONE;
				--m_tFrame.sFrameStart;
			}
			break;
		case VINE_DONE:
			m_tInfo.fY += 13;
			m_tInfo.fCY -= 2 * 10;
			if (m_tFrame.sFrameStart == 17)
			{
				m_bDead = true;
				return;
			}
			break;
		}

		m_tFrame.dwTime = GetTickCount();
	}
}

void CEnemy_PlatformVine::Change_FrameInfo()
{
	if (m_ePreState != m_eCurState)
	{
		m_tFrame.dwTime = GetTickCount();

		switch (m_eCurState)
		{
		case VINE_WAIT:
			m_tFrame.dwSpeed = STAGE2_PLATFORMVINE_WAIT;
			break;
		case VINE_DONE:
			m_tFrame.dwSpeed = 80;

		default:
			m_tFrame.dwSpeed = 110;
			break;
		}
		m_ePreState = m_eCurState;
	}
}
