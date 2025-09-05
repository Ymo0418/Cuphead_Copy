#include "stdafx.h"
#include "UI_InventoryPanel.h"
#include "UI_Child_Button.h"
#include "PlayerMgr.h"

CUI_InventoryPanel::CUI_InventoryPanel()
	: CUI(L"UI_InvenPanel", { WINCX >> 1, WINCY >> 1, UI_INVENTORY_SIZEX, UI_INVENTORY_SIZEY }, { 0,0,592,666 }), 
							m_OwnWeapons(PlayerMgr->Get_OwnWeapons()), m_OwnItems(PlayerMgr->Get_OwnItems())
{
	CUI_Child_Button* pButton = nullptr;
	
	int leftX = UI_INVENTORY_BOUNDARY - (UI_INVENTORY_SIZEX >> 1);

	for (int i = 0; i < WEAPON_END; i++)
	{
		pButton = new CUI_Child_Button(m_tIInfo, L"UI_EquipmentIcon",
				{ leftX + ((UI_INVENTORY_SIZEX - (UI_INVENTORY_BOUNDARY << 1)) / ((int)WEAPON_END + 1)) * (i+1), UI_INVENTORY_WEAPON_Y, UI_INVENTORY_ICON_SIZE, UI_INVENTORY_ICON_SIZE },
				{});//{ (int)(m_OwnWeapons[i]) * 90, i * 90,90,90 });
		Add_Child(pButton);
	}
}


CUI_InventoryPanel::~CUI_InventoryPanel()
{
}

void CUI_InventoryPanel::Interact()
{
	int i;
	for (i = 0; i < WEAPON_END; ++i)
	{
		if (m_vecChild[i]->Interact() == OBJ_EVENT)
		{
			SoundMgr->PlaySound(L"MenuClick.wav", SOUND_EFFECT, 1.f);
			PlayerMgr->Equip_Weapon(WeaponType(i));
		}
	}

	for (i; i - WEAPON_END < ITEM_END; ++i)
	{
		//m_vecChild[i]->Set_ImageInfo({ (int)(m_OwnWeapons[i]) * 90, i * 90, 90, 90 });
	}
}

int CUI_InventoryPanel::Update()
{
	int i;
	for (i = 0; i < WEAPON_END; ++i)
	{
		m_vecChild[i]->Set_ImageInfo({(int)(m_OwnWeapons[i]) * 90, i * 90, 90, 90 });
	}

	for (i; i - WEAPON_END < ITEM_END; ++i)
	{
		//m_vecChild[i]->Set_ImageInfo({ (int)(m_OwnWeapons[i]) * 90, i * 90, 90, 90 });
	}




	for (auto pChild : m_vecChild)
	{
		pChild->Update();
	}
	__super::Update_Rect();
	return OBJ_NOEVENT;
}
