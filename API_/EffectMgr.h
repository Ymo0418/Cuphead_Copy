#pragma once
#include "Define.h"
#include "Effect_Const.h"

#define EffectMgr CEffectMgr::Get_Instance()

class CEffectMgr
{
private:
	CEffectMgr();
	virtual ~CEffectMgr();

public:
	static CEffectMgr* Get_Instance() { if (!m_pInstance) { m_pInstance = new CEffectMgr; } return m_pInstance; }
	static void		Destroy_Instance() { if (m_pInstance) { delete m_pInstance;	m_pInstance = nullptr; } }

public:
	void	Add_Effect(CEffect* _pEffect);
	void	Update();
	void	Late_Update();
	void	Render(HDC hDC);
	void	ScreenRender(HDC hDC);
	void	Release();

	void	StageEnding(const EndingType& _eEnd);
	void	Enter_Scene();
	void	Exit_Scene(const Scene_Id& _eAfterScene);

private:
	static CEffectMgr*  m_pInstance;
	list<CEffect*>		m_EffectList;
	CEffect*			m_pStageEndingEffect;
	CEffect*			m_pSceneExitEffect;
	CEffect*			m_pSceneEnterEffect;
	bool				m_bSceneTrigger;
	Scene_Id			m_eAfterScene;
};

