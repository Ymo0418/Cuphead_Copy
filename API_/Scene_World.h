#pragma once
#include "Scene.h"
#include "Player_World.h"
#include "TileMgr.h"

#define STAGEW_SCROLL_X 2769
#define STAGEW_SCROLL_Y 1536

class CScene_World : public CScene
{
public:
	CScene_World();
	virtual ~CScene_World();

public:
	virtual void Initialize() override;
	virtual int  Update() override;
	virtual void Late_Update() override;
	virtual void Render(HDC hDC) override;
	virtual void Release() override;
	virtual void Restart_Scene() override;
	virtual void Add_Line() override;
};

