#include "stdafx.h"
#include "EffectMgr.h"
#include "SceneMgr.h"

CEffectMgr* CEffectMgr::m_pInstance = nullptr;

CEffectMgr::CEffectMgr()
{
	m_pStageEndingEffect = nullptr;
	m_pSceneExitEffect = nullptr;
	m_pSceneEnterEffect = nullptr;
	m_bSceneTrigger = false;
}

CEffectMgr::~CEffectMgr()
{
	Release();
}

void CEffectMgr::Add_Effect(CEffect * _pEffect)
{
	if (_pEffect)
	{
		m_EffectList.push_back(_pEffect);
	}
}

void CEffectMgr::Update()
{
	for (auto it = m_EffectList.begin(); it != m_EffectList.end();)
	{
		if ((*it)->Update() == OBJ_DEAD)
		{
			Safe_Delete((*it));
			it = m_EffectList.erase(it);
		}
		else
		{
			++it;
		}
	}

	if (m_pStageEndingEffect)
	{
		if (m_pStageEndingEffect->Update() == OBJ_DEAD)
		{
			Safe_Delete(m_pStageEndingEffect);
			Exit_Scene(SCENE_WORLD);
		}
	}
	
	if (m_pSceneExitEffect)
		m_pSceneExitEffect->Update();
	if (m_pSceneEnterEffect)
		if (m_pSceneEnterEffect->Update() == OBJ_DEAD)
			Safe_Delete(m_pSceneEnterEffect);
	
}

void CEffectMgr::Late_Update()
{
	for (auto pEffect : m_EffectList)
	{
		pEffect->Late_Update();
	}

	if (m_pStageEndingEffect)
		m_pStageEndingEffect->Late_Update();

	if (m_pSceneExitEffect)
	{
		if (m_pSceneExitEffect->Get_IsDead())
		{
			Sleep(2000);
			SceneMgr->Scene_Change(m_eAfterScene);
		}
		else
			m_pSceneExitEffect->Late_Update();
	}

	if (m_pSceneEnterEffect)
		m_pSceneEnterEffect->Late_Update();
}

void CEffectMgr::Render(HDC hDC)
{
	for (auto pEffect : m_EffectList)
	{
		pEffect->Render(hDC);
	}

	if(m_pStageEndingEffect)
		m_pStageEndingEffect->Render(hDC);
}

void CEffectMgr::ScreenRender(HDC hDC)
{
	if (m_pSceneExitEffect)
		m_pSceneExitEffect->Render(hDC);

	if (m_pSceneEnterEffect)
		m_pSceneEnterEffect->Render(hDC);
}

void CEffectMgr::Release()
{
	for_each(m_EffectList.begin(), m_EffectList.end(), Safe_Delete<CEffect*>);
	m_EffectList.clear();
	Safe_Delete(m_pSceneExitEffect);
}

void CEffectMgr::StageEnding(const EndingType& _eEnd)
{
	switch (_eEnd)
	{
	case END_DEAD:
		m_pStageEndingEffect = new CEffect_Const(L"Eft_Dead", { 400, 200, 300, 100 });
		break;
	case END_BRAVO:
		m_pStageEndingEffect = new CEffect_Const(L"Eft_Bravo", { 400, 200, 300, 200 });
		break;
	case END_KNACK:
		m_pStageEndingEffect = new CEffect_Const(L"Eft_Knackout", { 400, 200, 300, 200 });
		break;
	default:
		break;
	}
}

void CEffectMgr::Enter_Scene()
{
	m_pSceneEnterEffect = new CEffect_Const(L"Eft_Opening", { 400, 300, 800, 600 });
}

void CEffectMgr::Exit_Scene(const Scene_Id& _eAfterScene)
{
	m_eAfterScene = _eAfterScene;
	m_pSceneExitEffect = new CEffect_Const(L"Eft_Closing", { 400, 300, 800, 600 });
}
