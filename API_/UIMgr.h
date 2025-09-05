#pragma once
#include "Define.h"
#include "PlayerMgr.h"
#include "UI.h"
#include "CollisionMgr.h"

#define UIMgr CUIMgr::Get_Instance()

class CUIMgr
{
private:
	CUIMgr();
	virtual ~CUIMgr();

public:
	static CUIMgr*		Get_Instance() { if (!m_pInstance) { m_pInstance = new CUIMgr; } return m_pInstance; }
	static void			Destroy_Instance() { if (m_pInstance) { delete m_pInstance;	m_pInstance = nullptr; } }
	void				Initialize();
	void				Update();
	void				Late_Update();
	void				Render(HDC hDC);
	void				Release();

public:
	void				Add_StaticUI(CUI* _pUI);
	void				Add_DynamicUI(CUI* _pUI);
	void				Open_StagePanel(Scene_Id _eId);

private:
	bool				m_bActiveDynamicUI[UI_END - 1];
	int					m_iDynamicUICount;
	CUI*				m_pSelectedUI;

	list<CUI*>			m_StaticUIList;
	list<CUI*>			m_DynamicUIList;
	list<CUI*>			m_RenderList;
	
	static CUIMgr*		m_pInstance;
};

