#pragma once
#include "Scene.h"
#include "Weapon_Yasuo.h"
#include "Weapon_Spread.h"
#include "Weapon_Basic.h"
#include "Enemy_Punch.h"
#include "Enemy_Fall.h"
#include "Enemy_Balloon.h"
#include "Enemy_Ballroller.h"
#include "Enemy_Cannon.h"
#include "Enemy_Platform.h"

#define STAGE1_SCROLL_X 5100.f
#define STAGE1_SCROLL_Y 1280.f
#define STAGE1_BALLOON_COOLDOWN 1000

class CScene_Stage1 : public CScene
{
public:
	CScene_Stage1();
	virtual ~CScene_Stage1();

public:
	virtual void Initialize() override;
	virtual int  Update() override;
	virtual void Late_Update() override;
	virtual void Render(HDC hDC) override;
	virtual void Release() override;
	virtual void Restart_Scene() override;
	virtual void Add_Line() override;

	void		 Save_Ghost();
	void		 Load_Ghost();
private:
	DWORD m_dwBalloonTime = 0;

	bool	m_bTentTrigger = false;
	bool	m_bTentOutTrigger = false;
	bool	m_bEndTrigger = false;

	queue<GHOST>	m_GhostSaveQueue;
	queue<GHOST>	m_GhostLoadQueue;
};

