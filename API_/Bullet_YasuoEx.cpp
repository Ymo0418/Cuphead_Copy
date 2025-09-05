#include "stdafx.h"
#include "Bullet_YasuoEx.h"

CBullet_YasuoEx::CBullet_YasuoEx()
{
}

CBullet_YasuoEx::~CBullet_YasuoEx()
{
}

void CBullet_YasuoEx::Initialize()
{
	m_iHp = 7;
	m_iDamage = 15;
	Set_Size(40, 70);
	m_tFrame.dwSpeed = 80;
	m_tFrame.sFrameEnd = 15;
}

int CBullet_YasuoEx::Update()
{
	if (m_bDead)
	{
		return OBJ_DEAD;
	}

	m_tInfo.fX += cos(m_fRadian) * PLAYER_BULLET_SPEED * 0.3f;
	m_tInfo.fY += sin(m_fRadian) * PLAYER_BULLET_SPEED * 0.3f;

	if (m_tInfo.fX + ScrollMgr->Get_ScrollX() < -100 ||
		m_tInfo.fX + ScrollMgr->Get_ScrollX() > WINCX + 100 ||
		m_tInfo.fY + ScrollMgr->Get_ScrollY() < -100 ||
		m_tInfo.fY + ScrollMgr->Get_ScrollY() > WINCY + 100)
	{
		return OBJ_DEAD;
	}

	__super::Update_Rect();
	return OBJ_NOEVENT;
}

void CBullet_YasuoEx::Late_Update()
{
	Move_ImageFrame();
}

void CBullet_YasuoEx::Render(HDC hDC)
{	
	HDC	hEffectDC = BmpMgr->Find_Img(L"Weapon_Yasuo_ExBullet");
	BLENDFUNCTION _bf = { };
	_bf.BlendOp = AC_SRC_OVER;
	_bf.BlendFlags = 0;
	_bf.AlphaFormat = AC_SRC_ALPHA;
	_bf.SourceConstantAlpha = 200;

	GdiAlphaBlend(hDC,
		(int)(m_tInfo.fX - 40) + (int)ScrollMgr->Get_ScrollX(),
		(int)(m_tInfo.fY - 70),
		80, 140, 
		hEffectDC, 
		m_tFrame.sFrameStart * 190, 0, 190, 238, _bf);
	//Rectangle(hDC, m_tRect.left, m_tRect.top, m_tRect.right, m_tRect.bottom);
}

void CBullet_YasuoEx::Release()
{
	CEffect* pEft = new CEffect_Alpha((L"Eft_Weapon_Yasuo_ExDead"), { m_tInfo.fX, m_tInfo.fY, 180, 140 });
	EffectMgr->Add_Effect(pEft);
}

void CBullet_YasuoEx::Move_ImageFrame()
{
	if (m_tFrame.dwTime + m_tFrame.dwSpeed < (DWORD)GetTickCount())
	{
		++m_tFrame.sFrameStart;

		if (m_tFrame.sFrameStart > m_tFrame.sFrameEnd)
		{
			m_tFrame.sFrameStart = 0;
		}
		m_tFrame.dwTime = (DWORD)GetTickCount();
	}
}

void CBullet_YasuoEx::Change_FrameInfo()
{
}
