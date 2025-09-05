#pragma once
#include "UI.h"

#define UI_INVENTORY_SIZEX		250
#define UI_INVENTORY_SIZEY		300
#define UI_INVENTORY_BOUNDARY  10
#define UI_INVENTORY_ICON_SIZE 50
#define UI_INVENTORY_WEAPON_Y  -30
#define UI_INVENTORY_ITEM_Y    30

class CUI_InventoryPanel : public CUI
{
public:
	CUI_InventoryPanel();
	virtual ~CUI_InventoryPanel();

public:
	virtual void Initiate() {};
	virtual void Interact();
	virtual int	 Update();

private:
	const EQUIPS& m_OwnWeapons;
	const EQUIPS& m_OwnItems;
};

