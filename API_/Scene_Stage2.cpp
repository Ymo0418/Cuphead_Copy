#include "stdafx.h"
#include "Scene_Stage2.h"
#include "UI_Health.h"
#include "UI_Ex.h"

CScene_Stage2::CScene_Stage2()
{
}

CScene_Stage2::~CScene_Stage2()
{
	Release();
}

void CScene_Stage2::Initialize()
{
	//BGM
	SoundMgr->PlayBGM(L"Stage2_Bgm.mp3", .3f);
	
	//Scroll
	ScrollMgr->Set_ScrollX(0);
	ScrollMgr->Set_ScrollY(0);
	ScrollMgr->Set_ScrollLock(STAGE2_SCROLL_X, STAGE2_SCROLL_Y);

	//Ground
	Add_Line();


	//Player
	CObj* pPlayer = CAbstractFactory<CPlayer>::Create();
	pPlayer->Set_Health(PlayerMgr->Get_PlayerTotalHp());
	list<CWeapon*> Weapons;
	Weapons.assign(2, nullptr);

	const list<WeaponType>& EquipWeapons = PlayerMgr->Get_EquipWeapons();
	switch (EquipWeapons.front())
	{
	case WEAPON_BASIC:
		Weapons.front() = new CWeapon_Basic(pPlayer->Get_Info());
		break;
	case WEAPON_SPREAD:
		Weapons.front() = new CWeapon_Spread(pPlayer->Get_Info());
		break;
	case WEAPON_YASUO:
		Weapons.front() = new CWeapon_Yasuo(pPlayer->Get_Info());
		break;
	}
	Weapons.front()->Initialize();

	if (EquipWeapons.size() > 1)
	{
		switch (EquipWeapons.back())
		{
		case WEAPON_BASIC:
			Weapons.back() = new CWeapon_Basic(pPlayer->Get_Info());
			break;
		case WEAPON_SPREAD:
			Weapons.back() = new CWeapon_Spread(pPlayer->Get_Info());
			break;
		case WEAPON_YASUO:
			Weapons.back() = new CWeapon_Yasuo(pPlayer->Get_Info());
			break;
		}
		Weapons.back()->Initialize();
	}
	static_cast<CPlayer*>(pPlayer)->Set_Weapon(Weapons.front(), Weapons.back());
	ObjMgr->Add_Object(OBJ_PLAYER, pPlayer);

	//Enemy
	ObjMgr->Add_Object(OBJ_ENEMY, CAbstractFactory<CEnemy_Boss2>::Create());

	//UI
	CUI* pEx = new CUI_Ex;
	UIMgr->Add_StaticUI(pEx);
	CUI* pHp = new CUI_Health;
	UIMgr->Add_StaticUI(pHp);

	//Effect
	EffectMgr->Add_Effect(new CEffect(L"Eft_Ready", { 400,300, 400,300 }));
	SoundMgr->PlaySound(L"StageStart.mp3", SOUND_EFFECT, 1.f);
	EffectMgr->Enter_Scene();
}

int CScene_Stage2::Update()
{
	if (KeyMgr->Key_Down('S'))
	{
		SoundMgr->StopAll();
	}
	ObjMgr->Update();
	EffectMgr->Update();
	UIMgr->Update();
	return 0;
}

void CScene_Stage2::Late_Update()
{
	ObjMgr->Late_Update();
	LineMgr->Late_Update();
	EffectMgr->Late_Update();	
	UIMgr->Late_Update();
}

void CScene_Stage2::Render(HDC hDC)
{
	HDC	hGroundDC = BmpMgr->Find_Img(L"Stage2_Background");

	BitBlt(hDC, 0, 0, 800, 600,	hGroundDC, 400, 50,	SRCCOPY);

	#pragma region Render_Platform
	HDC hPlatforDC = BmpMgr->Find_Img(L"Stage2_Platform");
	GdiTransparentBlt(hDC,
		70, 370, 100, 70, hPlatforDC,
		(rand() % 4) * 160, 0,
		160, 120, (int)RGB(3, 3, 3));
	GdiTransparentBlt(hDC,
		225,370, 100,70, hPlatforDC, 
		(rand()%4) * 160,0,
		160,120,	(int)RGB(3, 3, 3));
	GdiTransparentBlt(hDC,
		380, 370, 100, 70, hPlatforDC,
		(rand() % 4) * 160, 0,
		160, 120, (int)RGB(3, 3, 3));
	#pragma endregion

	//LineMgr->Render(hDC);
	ObjMgr->Render(hDC);
	EffectMgr->Render(hDC);
	UIMgr->Render(hDC);
	EffectMgr->ScreenRender(hDC);
}

void CScene_Stage2::Release()
{
	LineMgr->Release();
	ObjMgr->Release();
	EffectMgr->Release();
	UIMgr->Release();
	SoundMgr->StopAll();
}

void CScene_Stage2::Restart_Scene()
{
}

void CScene_Stage2::Add_Line()
{
	LineMgr->Add_Line(new LINE({  20,  0 }, {  20,485 }));	// 
	LineMgr->Add_Line(new LINE({  20,485 }, { 760,485 }));	// Ground
	LineMgr->Add_Line(new LINE({ 760,485 }, { 760,  0 }));	// 

	LineMgr->Add_Line(new LINE({ 70,385 }, { 170,385 }));	//
	LineMgr->Add_Line(new LINE({ 225,385 }, { 325,385 }));	// Platform
	LineMgr->Add_Line(new LINE({ 380,385 }, { 480,385 }));	//
}
