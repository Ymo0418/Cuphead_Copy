#include "stdafx.h"
#include "Enemy.h"


CEnemy::CEnemy()
{
}


CEnemy::~CEnemy()
{
}

void CEnemy::Initialize()
{
}

int CEnemy::Update()
{
	__super::Update_Rect();
	return OBJ_NOEVENT;
}

void CEnemy::Late_Update()
{
}

void CEnemy::Render(HDC hDC)
{
	//Rectangle(hDC, m_tRect.left, m_tRect.top, m_tRect.right, m_tRect.bottom);
}

void CEnemy::Release()
{
}

void CEnemy::Move_ImageFrame()
{
}

void CEnemy::Change_FrameInfo()
{
}
