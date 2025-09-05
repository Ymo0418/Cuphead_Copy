#include "stdafx.h"
#include "Weapon_Yasuo.h"

void CWeapon_Yasuo::Initialize()
{
}

void CWeapon_Yasuo::Shot(const float& _fMove, const bool& _bDir, const bool& _bUp)
{
	if (m_dwLastShotTime + WEAPON_YASUO_SHOT_COOLDOWN > GetTickCount())
		return;

	CObj* pBullet = nullptr;
	m_eDir = (_bDir ? DIR_R : DIR_L);
	float fX = m_tPlayerInfo.fX + 100 * (_bDir ? 1.f : -1.f);
	pBullet = CAbstractFactory<CBullet_Yasuo>::Create();
	pBullet->Set_Pos(fX, m_tPlayerInfo.fY);
	static_cast<CBullet_Yasuo*>(pBullet)->Set_Bullet_Dir(m_eDir);
	ObjMgr->Add_Object(OBJ_BULLET_PLAYER, pBullet);
	CEffect* pEft = new CEffect_Alpha(L"Eft_Weapon_Yasuo_Shot", { fX, m_tPlayerInfo.fY, 200, 30 });
	EffectMgr->Add_Effect(pEft);

	m_dwLastShotTime = GetTickCount();
}

void CWeapon_Yasuo::Ex(const bool& _bDir)
{

	//SoundMgr->PlaySound(L"PlayerEx.wav", SOUND_EFFECT, 1.f);
	CObj* pBullet = CAbstractFactory<CBullet_YasuoEx>::Create();
	pBullet->Set_Pos(m_tPlayerInfo.fX, m_tPlayerInfo.fY);
	pBullet->Set_Radian((_bDir ? 0.f : PI));
	ObjMgr->Add_Object(OBJ_BULLET_PLAYER, pBullet);
	
	SoundMgr->PlaySound((rand() % 2 == 0 ? L"YasuoHasegi.mp3" : L"YasuoSol.mp3"), SOUND_WEAPON, 1.f);

	//HDC	hEffectDC = BmpMgr->Find_Img(L"Weapon_Yasuo_ExBullet");
	//BLENDFUNCTION _bf = {};
	//_bf.BlendOp = AC_SRC_OVER;
	//_bf.BlendFlags = 0;
	//_bf.AlphaFormat = AC_SRC_ALPHA;
	//_bf.SourceConstantAlpha = 200;

	//GdiAlphaBlend(hDC, 0, 0, 200, 200, hEffectDC, 0, 0, 200, 200, _bf);


}
