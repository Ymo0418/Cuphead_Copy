#include "stdafx.h"
#include "MainGame.h"

CMainGame::CMainGame()
{
	m_hDC = NULL;
	PlayerMgr;

	m_iFPS = 0;
	m_dwTime = GetTickCount();
	ZeroMemory(m_szFPS, sizeof(m_szFPS));
}

CMainGame::~CMainGame()
{
	this->Release();
}

void CMainGame::Initialize()
{
	m_hDC = GetDC(g_hWnd);
	srand(unsigned(time(NULL)));

	SoundMgr->Initialize();
	UIMgr->Initialize();

	BmpMgr->Insert_Bmp(L"../Images/Stage/Back.bmp", L"Back");
	Load();
	SceneMgr->Scene_Change(SCENE_TUTO);
}

void CMainGame::Update()
{
	SceneMgr->Update();
}

void CMainGame::Late_Update()
{
	SceneMgr->Late_Update();
	KeyMgr->Key_Update();
	ScrollMgr->Scroll_Lock();
}

void CMainGame::Render()
{
	//++m_iFPS;
	//if (m_dwTime + 1000 < GetTickCount()) {
	//	swprintf_s(m_szFPS, L"FPS : %d   %d", m_iFPS, ObjMgr->Get_Player()->Get_Info().fX);
	//	SetWindowText(g_hWnd, m_szFPS);
	//	m_iFPS = 0;
	//	m_dwTime = GetTickCount();
	//}

	//swprintf_s(m_szFPS, L"%d", ObjMgr->Get_Player()->Get_Info().fX);
	//SetWindowText(g_hWnd, m_szFPS);
	
	HDC hMemDC = CBmpMgr::Get_Instance()->Find_Img(L"Back");
	
	SceneMgr->Render(hMemDC);

	BitBlt(m_hDC, 
		0, 0, WINCX, WINCY, 
		hMemDC, 
		0, 
		0, 
		SRCCOPY);	//메모리DC를 윈도우 DC로 고속 복사	
}

void CMainGame::Release()
{
	ReleaseDC(g_hWnd, m_hDC);

	// 싱글톤 할당 해제
	BmpMgr->Destroy_Instance();
	ScrollMgr->Destroy_Instance();
	KeyMgr->Destroy_Instance();
	LineMgr->Destroy_Instance();
	SceneMgr->Destroy_Instance();
	ObjMgr->Destroy_Instance();
	PlayerMgr->Destroy_Instance();
	EffectMgr->Destroy_Instance();
	MouseMgr->Destroy_Instance();
	SoundMgr->Destroy_Instance();
	UIMgr->Destroy_Instance();
	TileMgr->Destroy_Instance();
}

void CMainGame::Load()
{
	#pragma region Player
	BmpMgr->Insert_Effect(L"../Images/Player/Effect/Parry.bmp",		L"Eft_Player_Parry",
		{ 200,200,7,50,RGB(3,3,3) });
	BmpMgr->Insert_Effect(L"../Images/Player/Effect/Damaged.bmp",	L"Eft_Player_Damaged",
		{ 680,726,9,50,RGB(1,1,1) });
	BmpMgr->Insert_Effect(L"../Images/Player/Effect/LandDust.bmp",	L"Eft_Player_LandDust",
		{ 280,160,12,30,RGB(1,1,1) });
	BmpMgr->Insert_Effect(L"../Images/Player/Effect/ExDust.bmp",	L"Eft_Player_ExDust",
		{ 400,400,13,20,RGB(3,3,3) });
	BmpMgr->Insert_Effect(L"../Images/Player/Effect/Dead.bmp",		L"Eft_Player_Dead",
		{ 300,150,6,20,RGB(3,3,3) });

	BmpMgr->Insert_Bmp(L"../Images/Player/GhostRight.bmp",			L"Ghost_Right");
	BmpMgr->Insert_Bmp(L"../Images/Player/GhostLeft.bmp",			L"Ghost_Left");
	BmpMgr->Insert_Bmp(L"../Images/Player/PlayerWorld.bmp",			L"Player_World");
	BmpMgr->Insert_Bmp(L"../Images/Player/PlayerLeft.bmp",			L"Player_Left");
	BmpMgr->Insert_Bmp(L"../Images/Player/PlayerRight.bmp",			L"Player_Right");
	#pragma endregion

	#pragma region Weapon_Basic
	BmpMgr->Insert_Effect(L"../Images/Weapon/Basic/Shot.bmp", L"Eft_Weapon_Basic_Shot",
		{ 100,100,3,30,RGB(3,3,3) });
	BmpMgr->Insert_Effect(L"../Images/Weapon/Basic/BulletDead.bmp", L"Eft_Weapon_Basic_Dead",
		{ 260,260,4,30,RGB(1,1,1) });
	BmpMgr->Insert_Effect(L"../Images/Weapon/Basic/ExBulletDead.bmp", L"Eft_Weapon_Basic_ExDead",
		{ 500,500,8,40,RGB(3,3,3) });

	BmpMgr->Insert_Bmp(L"../Images/Weapon/Basic/Bullet.bmp", L"Weapon_Basic_Bullet");
	BmpMgr->Insert_Bmp(L"../Images/Weapon/Basic/ExBullet.bmp", L"Weapon_Basic_ExBullet");
	#pragma endregion
	
	#pragma region Weapon_Spread
	BmpMgr->Insert_Effect(L"../Images/Weapon/Spread/Shot.bmp", L"Eft_Weapon_Spread_Shot",
		{ 100,100,3,30,RGB(3,3,3) });
	BmpMgr->Insert_Effect(L"../Images/Weapon/Spread/BulletDead.bmp", L"Eft_Weapon_Spread_Dead",
		{ 110,110,4,40,RGB(3,3,3) });
	BmpMgr->Insert_Effect(L"../Images/Weapon/Spread/ExBulletDead.bmp", L"Eft_Weapon_Spread_ExDead",
		{ 200,200,4,40,RGB(3,3,3) });

	BmpMgr->Insert_Bmp(L"../Images/Weapon/Spread/Bullet.bmp", L"Weapon_Spread_Bullet");
	BmpMgr->Insert_Bmp(L"../Images/Weapon/Spread/ExBullet.bmp", L"Weapon_Spread_ExBullet");
	#pragma endregion

	#pragma region Weapon_Yasuo
	BmpMgr->Insert_Effect(L"../Images/Weapon/Yasuo/Shot.bmp", L"Eft_Weapon_Yasuo_Shot",
	{ 110, 40, 2, 20, RGB(0,0,0) });
	BmpMgr->Insert_Effect(L"../Images/Weapon/Yasuo/BulletDead.bmp", L"Eft_Weapon_Yasuo_Dead",
	{ 300,300,4,40,RGB(0,0,0) });
	BmpMgr->Insert_Effect(L"../Images/Weapon/Yasuo/ExDead.bmp", L"Eft_Weapon_Yasuo_ExDead",
	{ 332,245,11,40,RGB(3,3,3) });

	BmpMgr->Insert_Bmp(L"../Images/Weapon/Yasuo/ExBullet.bmp", L"Weapon_Yasuo_ExBullet");
	#pragma endregion

	#pragma region Stage_Logo
	BmpMgr->Insert_Bmp(L"../Images/Stage/Logo/title_cuphead.bmp",			L"StageL_Cupheads");
	BmpMgr->Insert_Bmp(L"../Images/Stage/Logo/title_screen_background.bmp", L"StageL_Background");
	#pragma endregion

	#pragma region Stage_Tutorial
	BmpMgr->Insert_Bmp(L"../Images/Stage/Tutorial/Background.bmp", L"StageT_Background");
	BmpMgr->Insert_Bmp(L"../Images/Stage/Tutorial/Frontground.bmp", L"StageT_Frontground");
	BmpMgr->Insert_Bmp(L"../Images/Stage/Tutorial/Triangle.bmp", L"StageT_Triangle");
	BmpMgr->Insert_Bmp(L"../Images/Stage/Tutorial/Long.bmp", L"StageT_Long");
	BmpMgr->Insert_Bmp(L"../Images/Stage/Tutorial/PinkBall.bmp", L"StageT_PinkBall");
	#pragma endregion

	#pragma region Stage_World
	BmpMgr->Insert_Bmp(L"../Images/Stage/World/Background.bmp",		L"StageW_Background");
	#pragma endregion

	#pragma region Stage_Ending
	BmpMgr->Insert_Bmp(L"../Images/Stage/End/Background.bmp",		L"StageEnd_Background");
	#pragma endregion

	#pragma region Stage_1
	BmpMgr->Insert_Effect(L"../Images/Stage/Stage1/BalloonDead.bmp", L"Eft_BalloonDead",
		{ 300,400,4,40,RGB(26,26,26) });
	BmpMgr->Insert_Effect(L"../Images/Stage/Stage1/PlatformHit.bmp", L"Eft_Stage1_PlatformHit",
		{ 330,330,5,20,RGB(3,3,3) });

	BmpMgr->Insert_Bmp(L"../Images/Stage/Stage1/Background.bmp",	L"Stage1_Background");
	BmpMgr->Insert_Bmp(L"../Images/Stage/Stage1/Punch.bmp",			L"Stage1_Punch");
	BmpMgr->Insert_Bmp(L"../Images/Stage/Stage1/Ballroller.bmp",	L"Stage1_Ballroller");
	BmpMgr->Insert_Bmp(L"../Images/Stage/Stage1/Cannon.bmp",		L"Stage1_Cannon");
	BmpMgr->Insert_Bmp(L"../Images/Stage/Stage1/Cannonball.bmp",	L"Stage1_CannonBall");
	BmpMgr->Insert_Bmp(L"../Images/Stage/Stage1/Balloon.bmp",		L"Stage1_Balloon");
	BmpMgr->Insert_Bmp(L"../Images/Stage/Stage1/Platform.bmp",		L"Stage1_Platform");
	#pragma endregion

	#pragma region Stage_2
	BmpMgr->Insert_Bmp(L"../Images/Stage/Stage2/Background.bmp",	L"Stage2_Background");
	BmpMgr->Insert_Bmp(L"../Images/Stage/Stage2/Boss.bmp",			L"Stage2_Boss");
	BmpMgr->Insert_Bmp(L"../Images/Stage/Stage2/Boomerang.bmp",		L"Stage2_Boomerang");
	BmpMgr->Insert_Bmp(L"../Images/Stage/Stage2/Rain.bmp",			L"Stage2_Rain");
	BmpMgr->Insert_Bmp(L"../Images/Stage/Stage2/Vine.bmp",			L"Stage2_Vine");
	BmpMgr->Insert_Bmp(L"../Images/Stage/Stage2/Platform.bmp",		L"Stage2_Platform");
	BmpMgr->Insert_Bmp(L"../Images/Stage/Stage2/PlatformVine.bmp",	L"Stage2_PlatformVine");
	BmpMgr->Insert_Bmp(L"../Images/Stage/Stage2/Petal.bmp",			L"Stage2_Petal");
	#pragma endregion

	#pragma region Stage_3
	BmpMgr->Insert_Bmp(L"../Images/Stage/Stage3/Background.bmp",		L"Stage3_Background");
	BmpMgr->Insert_Bmp(L"../Images/Stage/Stage3/Boss.bmp",				L"Stage3_Boss");
	BmpMgr->Insert_Bmp(L"../Images/Stage/Stage3/Hand.bmp",				L"Stage3_Hand");
	BmpMgr->Insert_Bmp(L"../Images/Stage/Stage3/Waffle.bmp",			L"Stage3_Waffle");
	BmpMgr->Insert_Bmp(L"../Images/Stage/Stage3/WaffleBullet.bmp",		L"Stage3_WaffleBullet");
	BmpMgr->Insert_Bmp(L"../Images/Stage/Stage3/CandyPlatform.bmp",		L"Stage3_CandyPlatform");
	BmpMgr->Insert_Bmp(L"../Images/Stage/Stage3/Baroness.bmp",			L"Stage3_Baroness");
	BmpMgr->Insert_Bmp(L"../Images/Stage/Stage3/BaronessBullet.bmp",	L"Stage3_BaronessBullet");
	BmpMgr->Insert_Bmp(L"../Images/Stage/Stage3/BaronessHead.bmp",		L"Stage3_BaronessHead");
	#pragma endregion

	#pragma region Stage_Shop
	BmpMgr->Insert_Bmp(L"../Images/Stage/Shop/Background.bmp",	L"StageShop_Background");
	BmpMgr->Insert_Bmp(L"../Images/Stage/Shop/Items.bmp",		L"StageShop_Items");
	#pragma endregion

	#pragma region Etc	
	BmpMgr->Insert_Effect(L"../Images/Scene/Opening.bmp",	L"Eft_Opening",
		{ 400,300,10,50,RGB(3,3,3) });
	BmpMgr->Insert_Effect(L"../Images/Scene/Closing.bmp",	L"Eft_Closing",
		{ 400,300,9,50,RGB(3,3,3) });
	BmpMgr->Insert_Effect(L"../Images/Scene/Knackout.bmp",	L"Eft_Knackout",
		{ 512,288,26,40,RGB(255,0,255) });
	BmpMgr->Insert_Effect(L"../Images/Scene/Dead.bmp",		L"Eft_Dead",
		{ 1080,235,0,1200,RGB(255,255,255) });
	BmpMgr->Insert_Effect(L"../Images/Scene/Bravo.bmp",		L"Eft_Bravo",
		{ 512,288,26,40,RGB(141,0,141) });
	BmpMgr->Insert_Effect(L"../Images/Scene/Ready.bmp",		L"Eft_Ready",
		{ 512,288,22,40,RGB(255,255,255) });

	BmpMgr->Insert_Bmp(L"../Images/UI/StagePanel.bmp",		L"UI_Panel");
	#pragma endregion
}
