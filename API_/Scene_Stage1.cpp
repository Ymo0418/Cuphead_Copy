#include "stdafx.h"
#include "Scene_Stage1.h"
#include "UI_Health.h"
#include "UI_Ex.h"

CScene_Stage1::CScene_Stage1()
{
}

CScene_Stage1::~CScene_Stage1()
{
	Release();
}

void CScene_Stage1::Initialize()
{
	//BGM
	SoundMgr->PlayBGM(L"Stage1_Bgm.mp3", .3f);

	//Scroll
	ScrollMgr->Set_ScrollX(0);
	ScrollMgr->Set_ScrollY(0);
	ScrollMgr->Set_ScrollLock(STAGE1_SCROLL_X, STAGE1_SCROLL_Y);
	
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
	ObjMgr->Add_Object(OBJ_ENEMY_PARRY, CAbstractFactory<CEnemy_Punch>::Create());
	ObjMgr->Add_Object(OBJ_ENEMY, CAbstractFactory<CEnemy_Ballroller>::Create());

	//UI
	CUI* pEx = new CUI_Ex;
	UIMgr->Add_StaticUI(pEx);
	CUI* pHp = new CUI_Health;
	UIMgr->Add_StaticUI(pHp);

	//Effect
	EffectMgr->Add_Effect(new CEffect(L"Eft_Ready", { 400,300, 400,300 })); 
	SoundMgr->PlaySound(L"StageStart.mp3", SOUND_EFFECT, 1.f);

	EffectMgr->Enter_Scene();
	
	Load_Ghost();
}

int CScene_Stage1::Update()
{
	if (!m_bEndTrigger && ObjMgr->Get_Player()->Get_Info().fX + ScrollMgr->Get_ScrollX() > 900)
	{
		m_bEndTrigger = true;
		EffectMgr->StageEnding(END_BRAVO);
		SoundMgr->PlaySound(L"RunNGunEnd.mp3", SOUND_EFFECT, 1.f);
	}

	if (!m_bTentTrigger && ObjMgr->Get_Player()->Get_Info().fX > 1000)
	{
		m_bTentTrigger = true;
		ObjMgr->Add_Object(OBJ_ENEMY_CANTHIT, CAbstractFactory<CEnemy_Fall>::Create());
		ObjMgr->Add_Object(OBJ_ENEMY, CAbstractFactory<CEnemy_Cannon>::Create());
		ObjMgr->Add_Object(OBJ_ENEMY, CAbstractFactory<CEnemy_Cannon>::Create());
		CObj* platform;

		platform = CAbstractFactory<CEnemy_Platform>::Create();
		platform->Set_Pos(1549, 310);
		ObjMgr->Add_Object(OBJ_BULLET_PLAYER, platform);

		platform = CAbstractFactory<CEnemy_Platform>::Create();
		platform->Set_Pos(1766, 205);
		ObjMgr->Add_Object(OBJ_BULLET_PLAYER, platform);

		platform = CAbstractFactory<CEnemy_Platform>::Create();
		platform->Set_Pos(1990, 310);
		ObjMgr->Add_Object(OBJ_BULLET_PLAYER, platform);

		platform = CAbstractFactory<CEnemy_Platform>::Create();
		platform->Set_Pos(2210, 205);
		ObjMgr->Add_Object(OBJ_BULLET_PLAYER, platform);

		platform = CAbstractFactory<CEnemy_Platform>::Create();
		platform->Set_Pos(2430, 310);
		ObjMgr->Add_Object(OBJ_BULLET_PLAYER, platform);
	}

	if (!m_bTentOutTrigger && ScrollMgr->Get_ScrollX() < -1000)
	{
		m_bTentOutTrigger = true;
	}

	if (m_bTentOutTrigger && m_dwBalloonTime + STAGE1_BALLOON_COOLDOWN <= GetTickCount())
	{
		ObjMgr->Add_Object(OBJ_ENEMY, CAbstractFactory<CEnemy_Balloon>::Create());
		m_dwBalloonTime = GetTickCount();
	}

	ObjMgr->Update();
	EffectMgr->Update();
	UIMgr->Update();
	return 0;
}

void CScene_Stage1::Late_Update()
{
	ObjMgr->Late_Update();
	LineMgr->Late_Update();
	EffectMgr->Late_Update();
	UIMgr->Late_Update();
}

void CScene_Stage1::Render(HDC hDC)
{
	HDC	hGroundDC = BmpMgr->Find_Img(L"Stage1_Background");

	int		iScrollX = (int)CScrollMgr::Get_Instance()->Get_ScrollX();
	int		iScrollY = (int)CScrollMgr::Get_Instance()->Get_ScrollY();
	
	BitBlt(hDC, iScrollX, iScrollY,	5098, 857, hGroundDC, 0, 200, SRCCOPY);
	
	ObjMgr->Render_Else(hDC);

	m_GhostSaveQueue.push(static_cast<CPlayer*>(ObjMgr->Get_Player())->Get_GhostInfo());
	if (!m_GhostLoadQueue.empty())
	{
		HDC	hGhostDC = BmpMgr->Find_Img(m_GhostLoadQueue.front().bRight ? L"Ghost_Right": L"Ghost_Left");
		
		GdiTransparentBlt(hDC,
			(int)(m_GhostLoadQueue.front().fLeft) + iScrollX,
			(int)(m_GhostLoadQueue.front().fTop) + iScrollY,
			PLAYER_IMAGE_WIDTH,
			PLAYER_IMAGE_HEIGHT,
			hGhostDC,
			m_GhostLoadQueue.front().sFrameStart * 300,
			m_GhostLoadQueue.front().sFrameMotion * 180,
			300,
			180,
			(int)RGB(3, 3, 3));

		m_GhostLoadQueue.pop();
	}

	//LineMgr->Render(hDC);
	ObjMgr->Render_OverGhost(hDC);
	EffectMgr->Render(hDC);
	UIMgr->Render(hDC);
	EffectMgr->ScreenRender(hDC);
}

void CScene_Stage1::Release()
{
	LineMgr->Release();
	ObjMgr->Release();
	EffectMgr->Release();
	UIMgr->Release();
	SoundMgr->StopAll();
	Save_Ghost();
}

void CScene_Stage1::Restart_Scene()
{
}

void CScene_Stage1::Add_Line()
{	
	LineMgr->Add_Line(new LINE({    20,  0 }, {   20,485 }));
	LineMgr->Add_Line(new LINE({    20,485 }, {  375,485 }));
	
	LineMgr->Add_Line(new LINE({  375,485 }, {  375,370 })); //
	LineMgr->Add_Line(new LINE({  375,370 }, {  490,370 })); // Box1
	LineMgr->Add_Line(new LINE({  490,370 }, {  490,485 })); //
	
	LineMgr->Add_Line(new LINE({  490,485 }, {  770,485 }));

	LineMgr->Add_Line(new LINE({  770,485 }, {  770,370 })); //
	LineMgr->Add_Line(new LINE({  770,370 }, {  885,370 })); // Box2
	LineMgr->Add_Line(new LINE({  885,370 }, {  885,485 })); //

	LineMgr->Add_Line(new LINE({  885,485 }, { 1155,485 })); // 
	LineMgr->Add_Line(new LINE({ 1155,485 }, { 1430,420 })); // Tent In
	LineMgr->Add_Line(new LINE({ 1430,425 }, { 1430,900 }));
	LineMgr->Add_Line(new LINE({ 1430,900 }, { 2790,900 })); // Tent Mid
	LineMgr->Add_Line(new LINE({ 2790,900 }, { 2790,425 }));
	LineMgr->Add_Line(new LINE({ 2790,420 }, { 3085,485 })); // Tent Out
	LineMgr->Add_Line(new LINE({ 3085,485 }, { 3425,485 })); // 

	LineMgr->Add_Line(new LINE({ 3425,485 }, { 3425,435 }));

	LineMgr->Add_Line(new LINE({ 3425,435 }, { 3520,435 })); //
	LineMgr->Add_Line(new LINE({ 3520,435 }, { 3520,225 })); // Punch
	LineMgr->Add_Line(new LINE({ 3520,225 }, { 3650,225 })); // Machine
	LineMgr->Add_Line(new LINE({ 3650,225 }, { 3650,485 })); //

	LineMgr->Add_Line(new LINE({ 3650,485 }, { 4090,485 }));
	LineMgr->Add_Line(new LINE({ 4090,485 }, { 4090,425 }));
	LineMgr->Add_Line(new LINE({ 4090,425 }, { 4295,425 }));
	LineMgr->Add_Line(new LINE({ 4295,425 }, { 4295,485 }));
	LineMgr->Add_Line(new LINE({ 4295,485 }, { 6000,485 }));
}

void CScene_Stage1::Save_Ghost()
{
	HANDLE		hFile = CreateFile(L"../Data/Ghost.dat",		// 파일의 경로와 이름
		GENERIC_WRITE,			// 파일 접근 모드(GENERIC_WRITE : 쓰기(저장), GENERIC_READ : 읽기(불러오기)) 
		NULL,					// 공유 방식, 파일이 열려있는 상태에서 다른 프로세스가 오픈할 때 허가 할 것인가, NULL인 경우 공유하지 않음
		NULL,					// 보안 속성, NULL인 경우 기본 값
		CREATE_ALWAYS,			// 생성 방식, CREATE_ALWAYS(쓰기), OPEN_EXISTING(읽기 : 있을 때만 열기)
		FILE_ATTRIBUTE_NORMAL,	// 파일 속성, FILE_ATTRIBUTE_NORMAL 아무런 속성 없는 파일 생성
		NULL);					// 생성될 파일의 속성을 제공할 템플릿 파일, NULL이면 사용하지 않음

	if (INVALID_HANDLE_VALUE == hFile)	// 개방 실패 시
	{
		//MessageBox(g_hWnd, _T("Save File"), L"Fail", MB_OKCANCEL);
		return;
	}

	DWORD	dwByte(0);
	GHOST	tGhost;

	while(!m_GhostSaveQueue.empty())
	{
		tGhost = m_GhostSaveQueue.front();
		WriteFile(hFile, &tGhost, sizeof(GHOST), &dwByte, nullptr);
		m_GhostSaveQueue.pop();
	}

	CloseHandle(hFile);
}

void CScene_Stage1::Load_Ghost()
{

	HANDLE		hFile = CreateFile(L"../Data/Ghost.dat",		// 파일의 경로와 이름
		GENERIC_READ,			// 파일 접근 모드(GENERIC_WRITE : 쓰기(저장), GENERIC_READ : 읽기(불러오기)) 
		NULL,					// 공유 방식, 파일이 열려있는 상태에서 다른 프로세스가 오픈할 때 허가 할 것인가, NULL인 경우 공유하지 않음
		NULL,					// 보안 속성, NULL인 경우 기본 값
		OPEN_EXISTING,			// 생성 방식, CREATE_ALWAYS(쓰기), OPEN_EXISTING(읽기 : 있을 때만 열기)
		FILE_ATTRIBUTE_NORMAL,	// 파일 속성, FILE_ATTRIBUTE_NORMAL 아무런 속성 없는 파일 생성
		NULL);					// 생성될 파일의 속성을 제공할 템플릿 파일, NULL이면 사용하지 않음

	if (INVALID_HANDLE_VALUE == hFile)	// 개방 실패 시
	{
		//MessageBox(g_hWnd, _T("Load File"), L"Fail", MB_OKCANCEL);
		return;
	}

	DWORD	dwByte(0);
	GHOST tGhost;

	while (true)
	{
		ReadFile(hFile, &tGhost, sizeof(GHOST), &dwByte, nullptr);

		if (0 == dwByte)
			break;

		m_GhostLoadQueue.push(tGhost);
	}

	CloseHandle(hFile);
}
