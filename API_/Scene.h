#pragma once
#include "Define.h"
#include "ObjMgr.h"
#include "AbstractFactory.h"
#include "EffectMgr.h"
#include "ScrollMgr.h"
#include "UIMgr.h"
#include "SoundMgr.h"

class CScene 
{
public:
	CScene() {};
	virtual ~CScene() {};

public:
	virtual void	Initialize()		PURE;
	virtual int		Update()			PURE;
	virtual void	Late_Update()		PURE;
	virtual void	Render(HDC hDC)		PURE;
	virtual void	Release()			PURE;

	virtual void	Restart_Scene()		PURE;
	virtual void	Add_Line()			PURE;
};