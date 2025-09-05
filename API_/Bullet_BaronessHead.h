#pragma once
#include "Bullet.h"
#include "ObjMgr.h"

#define STAGE3_BARONESSHEAD_SPEED 10

class CBullet_BaronessHead : public CBullet
{
	enum State { STATE_GO, STATE_STOP, STATE_END };
public:
	CBullet_BaronessHead();
	virtual ~CBullet_BaronessHead();

public:
	virtual void	Initialize();
	virtual int		Update();				//Update_Rect()
	virtual void	Late_Update();			//Move_Frame()
	virtual void	Render(HDC hDC);
	virtual void	Release();
	virtual void	Get_Damaged(const int& _iDamage) {};

private:
	float x, y, len;
	DWORD m_dwSpawnTime, m_dwLastCheckTime;
	State m_eState = STATE_STOP;
	INFO	m_tTargetInfo;
	INFO	m_tFromInfo;
	int m_iCurPos = 0;
};