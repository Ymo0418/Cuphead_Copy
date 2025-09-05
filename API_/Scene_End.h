#pragma once
#include "Scene.h"

#define THANKYOU_TIME 1000

class CScene_End : public CScene
{
public:
	CScene_End();
	virtual ~CScene_End();

public:
	virtual void Initialize() override;
	virtual int  Update() override;
	virtual void Late_Update() override;
	virtual void Render(HDC hDC) override;
	virtual void Release() override;
	virtual void Restart_Scene() override;
	virtual void Add_Line() override;

private:
	DWORD m_dwTime;
	bool  m_bTrigger = false;
};