#include "stdafx.h"
#include "Enemy_Vine.h"


CEnemy_Vine::CEnemy_Vine()
{
	m_tInfo.fX = STAGE2_VINE_START_X;
	m_tInfo.fY = 485;
	m_tInfo.fCX = 0;
	m_tInfo.fCY = 50;

	m_bDestroyable = false;
	m_iHp = 10;
	m_tFrame.dwSpeed = 110;
	m_tFrame.dwTime = GetTickCount();
	m_tFrame.sFrameStart = 0;
	m_tFrame.sFrameEnd = 9;
}


CEnemy_Vine::~CEnemy_Vine()
{
}

void CEnemy_Vine::Initialize()
{
}

int CEnemy_Vine::Update()
{
	if (m_bDead)
		return OBJ_DEAD;

	__super::Update_Rect();
	return OBJ_NOEVENT;
}

void CEnemy_Vine::Late_Update()
{
	Move_ImageFrame();
}

void CEnemy_Vine::Render(HDC hDC)
{
	HDC hMemDC = BmpMgr->Find_Img(L"Stage2_Vine");

	//Rectangle(hDC, m_tRect.left, m_tRect.top, m_tRect.right, m_tRect.bottom);
	GdiTransparentBlt(hDC,
		-10, 400,
		540,130,
		hMemDC,
		0, m_tFrame.sFrameStart * 195,
		910, 195,
		(int)RGB(3, 3, 3));
}

void CEnemy_Vine::Release()
{
}

void CEnemy_Vine::Move_ImageFrame()
{
	if (m_tFrame.sFrameStart >= m_tFrame.sFrameEnd)
		return;

	if (m_tFrame.dwTime + m_tFrame.dwSpeed < (DWORD)GetTickCount())
	{
		m_tInfo.fX -= 550 / 18;
		m_tInfo.fCX += 550 / 9;
		++m_tFrame.sFrameStart;
		m_tFrame.dwTime = GetTickCount();
	}
}

void CEnemy_Vine::Change_FrameInfo()
{
}
