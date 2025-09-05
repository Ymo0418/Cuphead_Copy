#pragma once
#include "Scene.h"

class CScene_Logo : public CScene
{
public:
	CScene_Logo();
	virtual ~CScene_Logo();

public:
	virtual void	Initialize()		override;
	virtual int		Update()			override;
	virtual void	Late_Update()		override;
	virtual void	Render(HDC hDC)		override;
	virtual void	Release()			override;
	virtual void	Restart_Scene() override;
	virtual void	Add_Line() override {};

	FRAME m_tFrame;
	bool m_bReverse = false;
};

