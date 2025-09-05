#include "stdafx.h"
#include "Scene_Shop.h"
#include "PlayerMgr.h"

CScene_Shop::CScene_Shop()
{
}

CScene_Shop::~CScene_Shop()
{
	Release();
}

void CScene_Shop::Initialize()
{
	SoundMgr->PlayBGM(L"StageShop_Bgm.mp3", 1.f);
	SoundMgr->PlaySound(L"Store_Enter.mp3", SOUND_EFFECT, 1.f);
	ScrollMgr->Set_ScrollX(0);
	ScrollMgr->Set_ScrollY(0);
	ScrollMgr->Set_ScrollLock(STAGESHOP_SCROLL_X, STAGESHOP_SCROLL_Y);

	EffectMgr->Enter_Scene();

}

int CScene_Shop::Update()
{
	if (KeyMgr->Key_Down('Q'))
	{
		SoundMgr->PlaySound(L"Store_Out.mp3", SOUND_EFFECT, 1.f);
		EffectMgr->Exit_Scene(SCENE_WORLD);
	}

	if (KeyMgr->Key_Down('1'))
	{
		SoundMgr->PlaySound(L"Store_Purchase.mp3", SOUND_EFFECT, .7f);
		PlayerMgr->Purchase_Weapon(WEAPON_SPREAD);
		EffectMgr->Add_Effect(new CEffect(L"Eft_Player_ExDust", { 200, 375, 150,150 }));
	}
	if (KeyMgr->Key_Down('2'))
	{
		SoundMgr->PlaySound(L"Store_Purchase.mp3", SOUND_EFFECT, .7f);
		PlayerMgr->Purchase_Weapon(WEAPON_YASUO);
		EffectMgr->Add_Effect(new CEffect(L"Eft_Player_ExDust", { 600, 375, 150,150 }));
	}

	ObjMgr->Update();
	EffectMgr->Update();
	UIMgr->Update();
	return 0;
}

void CScene_Shop::Late_Update()
{
	ObjMgr->Late_Update();
	EffectMgr->Late_Update();
	UIMgr->Late_Update();
}

void CScene_Shop::Render(HDC hDC)
{
	HDC	hGroundDC = BmpMgr->Find_Img(L"StageShop_Background");

	BitBlt(hDC, 0, 0, 800, 600, hGroundDC,
		200,0, SRCCOPY);

	EQUIPS owns = PlayerMgr->Get_OwnWeapons();

	if (owns[WEAPON_SPREAD] == EQUIP_NOTHAVE)
	{
		HDC hMemDC = BmpMgr->Find_Img(L"StageShop_Items");

		GdiTransparentBlt(hDC,
			100, 275,
			200,200,
			hMemDC,
			0, 0,
			180, 230,
			(int)RGB(3, 3, 3));
	}

	if (owns[WEAPON_YASUO] == EQUIP_NOTHAVE)
	{
		HDC hMemDC = BmpMgr->Find_Img(L"StageShop_Items");

		GdiTransparentBlt(hDC,
			500, 275,
			200, 200,
			hMemDC,
			180, 0,
			180, 230,
			(int)RGB(3, 3, 3));
	}


	ObjMgr->Render(hDC);
	EffectMgr->Render(hDC);
	UIMgr->Render(hDC);
	EffectMgr->ScreenRender(hDC);
}

void CScene_Shop::Release()
{
	ObjMgr->Release();
	EffectMgr->Release();
	UIMgr->Release();
	SoundMgr->StopAll();
}

void CScene_Shop::Restart_Scene()
{
}

void CScene_Shop::Add_Line()
{
}
