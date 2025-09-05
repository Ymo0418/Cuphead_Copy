#pragma once
#include "Define.h"
#include "BmpMgr.h"
#include "ScrollMgr.h"

class CEffect
{
public:
	CEffect(const TCHAR* _tcName, const INFO& _tInfo);
	virtual ~CEffect();

public:
	virtual int		Update();	//Update_Rect()
	virtual void	Late_Update();
	virtual void	Render(HDC hDC);
	void	Release();
	const bool& Get_IsDead() { return m_bDead; }

protected:
	const TCHAR* m_tcName;
	bool		 m_bDead;
	FRAME		 m_tFrame;
	IMAGEINFO*  m_pEffectInfo;
	INFO		 m_tInfo;
};

