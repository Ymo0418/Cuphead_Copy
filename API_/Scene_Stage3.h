#pragma once
#include "Scene.h"
#include "Enemy_Boss3.h"
#include "Enemy_Waffle.h"
#include "Enemy_Baroness.h"

#define STAGE3_SCROLL_X 800
#define STAGE3_SCROLL_Y 600
#define STAGE3_MOVING_TIME 270
#define STAGE3_MOVE_COOLDOWN 500

class CScene_Stage3 : public CScene
{
	enum StageState { STAGE_STAND, STAGE_MOVE, STAGE_END };
public:
	CScene_Stage3();
	virtual ~CScene_Stage3();

public:
	virtual void Initialize() override;
	virtual int  Update() override;
	virtual void Late_Update() override;
	virtual void Render(HDC hDC) override;
	virtual void Release() override;
	virtual void Restart_Scene() override;
	virtual void Add_Line() override;

protected:
	int			m_iBackScroll;
	DWORD		m_dwMovedTime;
	StageState	m_eStageState;
	bool		m_bEndTrigger = false;
	CObj*		m_pBaroness;
	CObj*		m_pCastle;
};

