#pragma once
#include "Define.h"
#include "ObjMgr.h"
#include "SceneMgr.h"
#include "PlayerMgr.h"
#include "UIMgr.h"

class CMainGame
{
public:
	CMainGame();
	~CMainGame();

public:
	void Initialize();
	void Update();
	void Late_Update();
	void Render();
	void Release();

private:
	void Load();

private:
	HDC			m_hDC = NULL;

	//For FPS
	DWORD		m_dwTime;
	int			m_iFPS;
	TCHAR		m_szFPS[32];
};

