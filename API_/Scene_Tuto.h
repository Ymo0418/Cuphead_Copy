#pragma once
#include "Scene.h"
#include "Weapon_Spread.h"
#include "Weapon_Basic.h"

#define STAGETUTO_SCROLL_X

class CScene_Tuto : public CScene
{
public:
	CScene_Tuto();
	virtual ~CScene_Tuto();

public:
	virtual void Initialize() override;
	virtual int  Update() override;
	virtual void Late_Update() override;
	virtual void Render(HDC hDC) override;
	virtual void Release() override;
	virtual void Restart_Scene() override;
	virtual void Add_Line() override;

private:
	bool m_bEndTrigger = false;
};
