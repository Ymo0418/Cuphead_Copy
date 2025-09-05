#pragma once
#include "Tile.h"
#include "Define.h"
#include "ScrollMgr.h"
#include "CollisionMgr.h"
#include "SceneMgr.h"
#include "UIMgr.h"
#include "KeyMgr.h"

#define TileMgr CTileMgr::Get_Instance()

class CTileMgr
{
private:
	CTileMgr();
	virtual ~CTileMgr();

public:
	static CTileMgr* Get_Instance() { if (!m_pInstance) { m_pInstance = new CTileMgr; } return m_pInstance; }
	static void		Destroy_Instance() { if (m_pInstance) { delete m_pInstance;	m_pInstance = nullptr; } }

public:
	void	Initialize();
	void	Update();
	void	Late_Update();
	void	Render(HDC hDC);
	void	Release();

	void	Load_Tiles();
	void	Collision_Tile(INFO& _tInfo, const int& _iMoveX, const int& _iMoveY);
	void	Collision_Stage(const INFO& _tInfo);

private:
	static CTileMgr*  m_pInstance;
	vector<TILE*>		m_vecTile;
	vector<TILE*>		m_vecStageTile;
};

