#include "stdafx.h"
#include "UI_EquipPanel.h"
#include "UI_Child_Button.h"
#include "PlayerMgr.h"

CUI_EquipPanel::CUI_EquipPanel()
	: CUI(L"UI_EquipPanel", { WINCX >> 1, WINCY >> 1, UI_EQUIP_SIZEX, UI_EQUIP_SIZEY }, { 0,0,588,667 }),
	m_EquipWeapons(PlayerMgr->Get_EquipWeapons()), m_EquipItem(PlayerMgr->Get_EquipItem())
{
	CUI_Child_Button* pButton = nullptr;

	for (int i = -1; i < 2; i++)
	{
		pButton = new CUI_Child_Button(m_tIInfo, L"UI_EquipmentIcon",
		{ 60 * i , 80, UI_EQUIP_ICON_SIZE, UI_EQUIP_ICON_SIZE },
		{});
		Add_Child(pButton);
	}
}


CUI_EquipPanel::~CUI_EquipPanel()
{
}

void CUI_EquipPanel::Interact()
{
	for (int i = 0; i < 2; i++)
	{
		if (m_vecChild[i]->Interact() == OBJ_EVENT)
		{
			SoundMgr->PlaySound(L"MenuClick.wav", SOUND_EFFECT, 1.f);
			PlayerMgr->Dequip_Weapon(i + 1);
		}
	}

	//Item dequip();
}

int CUI_EquipPanel::Update()
{
	auto it = m_vecChild.begin();

	//#. 1번째 무기
	(*it)->Set_ImageInfo({180, m_EquipWeapons.front() * 90, 90, 90 });
	++it;

	//#. 2번째 무기
	if (m_EquipWeapons.size() == 2)
	{
		(*it)->Set_ImageInfo({ 180, m_EquipWeapons.back() * 90, 90, 90 });
	}
	else
	{
		(*it)->Set_ImageInfo({ 0, 0, 90, 90 });
	}
	++it;

	//#. 아이템
	//(*it)->Set_ImageInfo({ (int)(m_OwnWeapons[i]) * 90, i * 90, 90, 90 });
	



	for (auto pChild : m_vecChild)
	{
		pChild->Update();
	}
	__super::Update_Rect();
	return OBJ_NOEVENT;
}
