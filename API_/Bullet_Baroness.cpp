#include "stdafx.h"
#include "Bullet_Baroness.h"

CBullet_Baroness::CBullet_Baroness()
{
	m_tInfo = { 600, 250, 30, 30 };
	__super::Update_Rect();
	INFO playerInfo = ObjMgr->Get_Player()->Get_Info();
	m_tFrame.dwSpeed = 80;
	m_tFrame.sFrameEnd = 2;

	x = playerInfo.fX - m_tInfo.fX;
	y = playerInfo.fY - m_tInfo.fY;
	float len = sqrt(powf(x, 2) + powf(y, 2));
	x /= len;
	y /= len;
}

CBullet_Baroness::~CBullet_Baroness()
{
}

void CBullet_Baroness::Initialize()
{
}

int CBullet_Baroness::Update()
{
	if (m_tInfo.fX <= -100 || m_tInfo.fY >= 700 || m_bDead)
		return OBJ_DEAD;

	m_tInfo.fX += x* STAGE3_BARONESSBULLET_SPEED;
	m_tInfo.fY += y* STAGE3_BARONESSBULLET_SPEED;
	
	__super::Update_Rect();
	return OBJ_NOEVENT;
}

void CBullet_Baroness::Late_Update()
{
	CObj::Move_ImageFrame();
}

void CBullet_Baroness::Render(HDC hDC)
{
  	HDC hMemDC = CBmpMgr::Get_Instance()->Find_Img(L"Stage3_BaronessBullet");

	//Rectangle(hDC, m_tRect.left, m_tRect.top, m_tRect.right, m_tRect.bottom);
	GdiTransparentBlt(hDC,
		m_tRect.left - 25,
		m_tRect.top - 25,
		90,
		90,
		hMemDC,
		m_tFrame.sFrameStart * 90, 0,
		90,
		90,
		(int)RGB(3, 3, 3));
}

void CBullet_Baroness::Release()
{
	if (m_tInfo.fX <= -100 || m_tInfo.fY >= 700)
		return;
	SoundMgr->PlaySound(L"Pop.wav", SOUND_EFFECT, 1.f);
	EffectMgr->Add_Effect(new CEffect(L"Eft_Player_ExDust", { m_tInfo.fX, m_tInfo.fY, 80, 80 }));
}

void CBullet_Baroness::Get_Damaged(const int & _iDamage)
{
	m_bDead = true;
}
