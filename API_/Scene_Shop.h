#pragma once
#include "Scene.h"

#define STAGESHOP_SCROLL_X 800
#define STAGESHOP_SCROLL_Y 600

class CScene_Shop : public CScene
{
public:
	CScene_Shop();
	virtual ~CScene_Shop();

public:
	virtual void Initialize() override;
	virtual int  Update() override;
	virtual void Late_Update() override;
	virtual void Render(HDC hDC) override;
	virtual void Release() override;
	virtual void Restart_Scene() override;
	virtual void Add_Line() override;
};