#pragma once
#include "Enemy.h"
#include "SoundMgr.h"

#define VINE_LEFT  1
#define VINE_MID   2
#define VINE_RIGHT 3

#define STAGE2_PLATFORMVINE_TIME 1000
#define STAGE2_PLATFORMVINE_WAIT 2000

class CEnemy_PlatformVine : public CEnemy
{
	enum VineState { VINE_READY, VINE_WAIT, VINE_ATTACK, VINE_DONE, VINE_END };

public:
	CEnemy_PlatformVine(const int& _iOption);
	virtual ~CEnemy_PlatformVine();

public:
	virtual void	Initialize();
	virtual int		Update();		//Update_Rect()
	virtual void	Late_Update();	//Move_Frame()
	virtual void	Render(HDC hDC);
	virtual void	Release();
	virtual void	Move_ImageFrame();
	virtual void	Change_FrameInfo();

private:
	VineState		m_ePreState;
	VineState		m_eCurState;
	DWORD			m_dwVineTime;
	bool			m_bDown;
	DWORD			m_dwCheckedTime;
};

