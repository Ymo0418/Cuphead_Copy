#include "stdafx.h"
#include "Scene_World.h"

#include "UI_InventoryPanel.h"
#include "UI_EquipPanel.h"

CScene_World::CScene_World()
{
}

CScene_World::~CScene_World()
{
	Release();
}

void CScene_World::Initialize()
{
	//BGM
	//SoundMgr->PlayBGM(L"StageWorld_Bgm.mp3", .3f);

	//Scroll
	ScrollMgr->Set_ScrollX(float(PlayerMgr->Get_PlayerWorldPos().iX));
	ScrollMgr->Set_ScrollY(float(PlayerMgr->Get_PlayerWorldPos().iY));
	ScrollMgr->Set_ScrollLock(STAGEW_SCROLL_X, STAGEW_SCROLL_Y);

	//Tile
	Add_Line();

	
	//Player
	CObj* pWorldPlayer = CAbstractFactory<CPlayer_World>::Create();
	pWorldPlayer->Set_Pos(float(PlayerMgr->Get_PlayerWorldPos().iX), float(PlayerMgr->Get_PlayerWorldPos().iY));
	ObjMgr->Add_Object(OBJ_PLAYER, pWorldPlayer);

	EffectMgr->Enter_Scene();
}

int CScene_World::Update()
{
	if (KeyMgr->Key_Down('I'))
	{
		CUI* pUI = new CUI_InventoryPanel();
		UIMgr->Add_DynamicUI(pUI);
	}

	if (KeyMgr->Key_Down('E'))
	{
		CUI* pUI = new CUI_EquipPanel();
		UIMgr->Add_DynamicUI(pUI);
	}

	ObjMgr->Update();
	EffectMgr->Update();
	UIMgr->Update();
	return 0;
}

void CScene_World::Late_Update()
{
	ObjMgr->Late_Update();
	EffectMgr->Late_Update();
	UIMgr->Late_Update();
}

void CScene_World::Render(HDC hDC)
{
	HDC	hGroundDC = BmpMgr->Find_Img(L"StageW_Background");

	BitBlt(hDC, 0, 0, 800, 600, hGroundDC,
		(int)(-ScrollMgr->Get_ScrollX()),
		(int)(-ScrollMgr->Get_ScrollY()), SRCCOPY);

	TileMgr->Render(hDC);
	ObjMgr->Render(hDC);
	EffectMgr->Render(hDC);
	UIMgr->Render(hDC);
	EffectMgr->ScreenRender(hDC);
}

void CScene_World::Release()
{
	TileMgr->Release();
	ObjMgr->Release();
	EffectMgr->Release();
	UIMgr->Release();
	SoundMgr->StopAll();
}

void CScene_World::Restart_Scene()
{
}

void CScene_World::Add_Line()
{
	TileMgr->Load_Tiles();
}
