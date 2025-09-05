#include "stdafx.h"
#include "Enemy_Fall.h"

CEnemy_Fall::CEnemy_Fall()
{
	m_bDestroyable = false;
	m_tInfo = { 2110, 900, 1360,10 };
	m_iDamage = 10000;
}

CEnemy_Fall::~CEnemy_Fall()
{
}