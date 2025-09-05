#pragma once
#include "Scene.h"
#include "Weapon_Spread.h"
#include "Weapon_Yasuo.h"
#include "Weapon_Basic.h"
#include "Enemy_Boss2.h"
#include "Enemy_Rain.h"
#include "Enemy_Vine.h"
#include "Enemy_PlatformVine.h"

#define STAGE2_SCROLL_X 800.f
#define STAGE2_SCROLL_Y 600.f

class CScene_Stage2 : public CScene
{
public:
	CScene_Stage2();
	virtual ~CScene_Stage2();

public:
	virtual void Initialize() override;
	virtual int  Update() override;
	virtual void Late_Update() override;
	virtual void Render(HDC hDC) override;
	virtual void Release() override;
	virtual void Restart_Scene() override;
	virtual void Add_Line() override;
};

