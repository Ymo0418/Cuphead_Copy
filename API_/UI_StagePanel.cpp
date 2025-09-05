#include "stdafx.h"
#include "UI_StagePanel.h"
#include "UI_Child_Button.h"

CUI_StagePanel::CUI_StagePanel(Scene_Id _eId)
	: CUI(L"UI_StagePanel", { WINCX >> 1, WINCY >> 1, 300, 200 }, { 763 * (int(_eId) - 2) ,0, 763 ,552 }), m_eId(_eId)
{
	CUI_Child_Button* pButton = new CUI_Child_Button(m_tIInfo, nullptr, { 0, 65, 65, 20 }, {});
	Add_Child(pButton);
}

CUI_StagePanel::~CUI_StagePanel()
{
	Release();
}

void CUI_StagePanel::Interact()
{
	RECT rc{};
	if (m_vecChild.front()->Interact() == OBJ_EVENT)
	{
		if (m_eId != SCENE_WORLD)
			PlayerMgr->Set_PlayerWorldPos(int(ObjMgr->Get_Player()->Get_Info().fX), 
										  int(ObjMgr->Get_Player()->Get_Info().fY));

		EffectMgr->Exit_Scene(m_eId);
		SoundMgr->PlaySound(L"StageEnter.wav", SOUND_EFFECT, 1.f);
		//SceneMgr->Scene_Change(m_eId);
	}
}
