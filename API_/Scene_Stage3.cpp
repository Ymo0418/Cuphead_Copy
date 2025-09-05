#include "stdafx.h"
#include "Scene_Stage3.h"
#include "UI_Health.h"
#include "UI_Ex.h"
#include "Weapon_Basic.h"
#include "Weapon_Spread.h"
#include "Weapon_Yasuo.h"


CScene_Stage3::CScene_Stage3()
{
	m_dwMovedTime = GetTickCount();
	m_eStageState = STAGE_STAND;
	m_iBackScroll = 0;
}


CScene_Stage3::~CScene_Stage3()
{
	Release();
}

void CScene_Stage3::Initialize()
{
	ScrollMgr->Set_ScrollX(0);
	ScrollMgr->Set_ScrollY(0);
	ScrollMgr->Set_ScrollLock(STAGE3_SCROLL_X, STAGE3_SCROLL_Y);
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

	m_pBaroness = CAbstractFactory<CEnemy_Baroness>::Create();
	ObjMgr->Add_Object(OBJ_ENEMY, m_pBaroness);
	m_pCastle = new CEnemy_Boss3(m_pBaroness);
	m_pCastle->Initialize();
	ObjMgr->Add_Object(OBJ_ENEMY, m_pCastle);
	
	CUI* pEx = new CUI_Ex;
	UIMgr->Add_StaticUI(pEx);
	CUI* pHp = new CUI_Health;
	UIMgr->Add_StaticUI(pHp);

	//Effect
	EffectMgr->Add_Effect(new CEffect(L"Eft_Ready", { 400,300, 400,300 }));
	SoundMgr->PlaySound(L"StageStart.mp3", SOUND_EFFECT, 1.f);
	EffectMgr->Enter_Scene();
	SoundMgr->PlayBGM(L"Stage3_Bgm.mp3", .3f);
}

int CScene_Stage3::Update()
{
	if (!m_bEndTrigger && m_pCastle->Get_IsDead())
	{
		m_bEndTrigger = true;
		EffectMgr->StageEnding(END_KNACK);
		SoundMgr->StopAll();
		SoundMgr->PlaySound(L"StageWin.mp3", SOUND_EFFECT, 1.f);
		m_eStageState = STAGE_END;
	}

	switch (m_eStageState)
	{
	case STAGE_STAND:
		if (m_dwMovedTime + STAGE3_MOVE_COOLDOWN <= GetTickCount())
		{
			m_eStageState = STAGE_MOVE;
			m_dwMovedTime = GetTickCount();
		}
		break;
	case STAGE_MOVE:
		ObjMgr->Get_Player()->Add_Pos(min(760 - 1 - ObjMgr->Get_Player()->Get_Info().fX, 2), 0);
		m_iBackScroll += 2;
		if (m_iBackScroll >= 1200) m_iBackScroll = 0;
		if (m_dwMovedTime + STAGE3_MOVING_TIME <= GetTickCount())
		{
			m_eStageState = STAGE_STAND;
			m_dwMovedTime = GetTickCount();
		}
		break;
	case STAGE_END:
	default:
		break;
	}
	
	ObjMgr->Update();
	EffectMgr->Update();
	UIMgr->Update();
	return 0;
}

void CScene_Stage3::Late_Update()
{
	ObjMgr->Late_Update();
	LineMgr->Late_Update();
	EffectMgr->Late_Update();
	UIMgr->Late_Update();
}

void CScene_Stage3::Render(HDC hDC)
{
	HDC	hGroundDC = BmpMgr->Find_Img(L"Stage3_Background");

	BitBlt(hDC, 0 + m_iBackScroll, 0, 1200, 600, hGroundDC, 0, 0, SRCCOPY);
	BitBlt(hDC, -1200 + m_iBackScroll, 0,1200, 600, hGroundDC, 0, 0, SRCCOPY);

	//LineMgr->Render(hDC);
	ObjMgr->Render(hDC);
	EffectMgr->Render(hDC);
	UIMgr->Render(hDC);
	EffectMgr->ScreenRender(hDC);
}

void CScene_Stage3::Release()
{
	LineMgr->Release();
	ObjMgr->Release();
	EffectMgr->Release();
	UIMgr->Release();
	SoundMgr->StopAll();
}

void CScene_Stage3::Restart_Scene()
{
}

void CScene_Stage3::Add_Line()
{
	LineMgr->Add_Line(new LINE({ 20,  0 }, { 20,500 }));	// 
	LineMgr->Add_Line(new LINE({ 20,500 }, { 760,500 }));	// Ground
	LineMgr->Add_Line(new LINE({ 760,500 }, { 760,  0 }));	// 
}
