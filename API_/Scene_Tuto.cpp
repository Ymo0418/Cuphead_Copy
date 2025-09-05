#include "stdafx.h"
#include "Scene_Tuto.h"
#include "UI_Health.h"
#include "UI_Ex.h"
#include "Enemy.h"

CScene_Tuto::CScene_Tuto()
{
}

CScene_Tuto::~CScene_Tuto()
{
	Release();
}

void CScene_Tuto::Initialize()
{
	//BGM
	SoundMgr->PlayBGM(L"Tutorial.wav", .7f);
	//Scroll
	ScrollMgr->Set_ScrollX(0);
	ScrollMgr->Set_ScrollY(0);
	ScrollMgr->Set_ScrollLock(1500, 600);
	//Ground
	Add_Line();

	//Player
	CObj* pPlayer = CAbstractFactory<CPlayer>::Create();
	pPlayer->Set_Pos(100, 455);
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
		//Weapons.front() = new CWeapon_Homing(pPlayer->Get_Info());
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
			//Weapons.back() = new CWeapon_Homing(pPlayer->Get_Info());
			break;
		}
		Weapons.back()->Initialize();
	}
	static_cast<CPlayer*>(pPlayer)->Set_Weapon(Weapons.front(), Weapons.back());
	ObjMgr->Add_Object(OBJ_PLAYER, pPlayer);

	//UI
	CUI* pEx = new CUI_Ex;
	UIMgr->Add_StaticUI(pEx);
	CUI* pHp = new CUI_Health;
	UIMgr->Add_StaticUI(pHp);

	EffectMgr->Enter_Scene();

	//Obj
	CObj* pPink = CAbstractFactory<CEnemy>::Create();
	pPink->Set_Destroyable(false);
	pPink->Set_Pos(700, 350);
	pPink->Set_Size(30, 30);
	ObjMgr->Add_Object(OBJ_ENEMY_PARRY, pPink);
}

int CScene_Tuto::Update()
{
	if (!m_bEndTrigger && ObjMgr->Get_Player()->Get_Info().fX + ScrollMgr->Get_ScrollX() > 900)
	{
		m_bEndTrigger = true;
		EffectMgr->Exit_Scene(SCENE_WORLD);
	}

	ObjMgr->Update();
	EffectMgr->Update();
	UIMgr->Update();
	return 0;
}

void CScene_Tuto::Late_Update()
{
	ObjMgr->Late_Update();
	LineMgr->Late_Update();
	EffectMgr->Late_Update();
	UIMgr->Late_Update();
}

void CScene_Tuto::Render(HDC hDC)
{
	int		iScrollX = (int)CScrollMgr::Get_Instance()->Get_ScrollX();
	int		iScrollY = (int)CScrollMgr::Get_Instance()->Get_ScrollY();

#pragma region Background
	HDC	hBackDC = BmpMgr->Find_Img(L"StageT_Background");

	GdiTransparentBlt(hDC,
		0, 0,
		800, 600,
		hBackDC,
		0, 0,
		1024, 576,
		(int)RGB(1, 1, 1));
#pragma endregion
	
	HDC	hTriangleDC = BmpMgr->Find_Img(L"StageT_Triangle");
	GdiTransparentBlt(hDC,
		400 + iScrollX, 410 + iScrollY,
		210, 100,
		hTriangleDC,
		0, 0,
		226, 190,
		(int)RGB(3, 3, 3));

	HDC	hBoxDC = BmpMgr->Find_Img(L"StageT_Long");
	GdiTransparentBlt(hDC,
		745 + iScrollX, 280 + iScrollY,
		170, 230,
		hBoxDC,
		0, 0,
		224, 393,
		(int)RGB(3, 3, 3));

	HDC	hPinkDC = BmpMgr->Find_Img(L"StageT_PinkBall");
	GdiTransparentBlt(hDC,
		680 + iScrollX, 330 + iScrollY,
		40, 40,
		hPinkDC,
		0, 0,
		73, 71,
		(int)RGB(3, 3, 3));

	//LineMgr->Render(hDC);
	ObjMgr->Render(hDC);
	EffectMgr->Render(hDC);
#pragma region Frontground
	HDC	hFrontDC = BmpMgr->Find_Img(L"StageT_Frontground");
	GdiTransparentBlt(hDC,
		0, 0,
		800, 600,
		hFrontDC,
		0, 0,
		1024, 576,
		(int)RGB(1, 1, 1));
#pragma endregion
	
	UIMgr->Render(hDC);
	EffectMgr->ScreenRender(hDC);
}

void CScene_Tuto::Release()
{
	LineMgr->Release();
	ObjMgr->Release();
	EffectMgr->Release();
	UIMgr->Release();
	SoundMgr->StopAll();
}

void CScene_Tuto::Restart_Scene()
{
}

void CScene_Tuto::Add_Line()
{
	LineMgr->Add_Line(new LINE({ 60 ,0 }, { 60,485 }));
	LineMgr->Add_Line(new LINE({ 60 ,485 },  { 400,485 }));
	LineMgr->Add_Line(new LINE({ 400 ,485 }, { 500,435 }));
	LineMgr->Add_Line(new LINE({ 500 ,435 }, { 600,485 }));
	LineMgr->Add_Line(new LINE({ 600 ,485 }, { 750,485 }));

	LineMgr->Add_Line(new LINE({ 750 ,485 }, { 750,300 }));
	LineMgr->Add_Line(new LINE({ 750 ,300 }, { 900,300 }));
	LineMgr->Add_Line(new LINE({ 900 ,300 }, { 900,485 }));
	LineMgr->Add_Line(new LINE({ 900 ,485 }, { 1500,485 }));
}
