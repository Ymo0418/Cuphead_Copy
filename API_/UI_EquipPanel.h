#pragma once
#include "UI.h"

#define UI_EQUIP_SIZEX		250
#define UI_EQUIP_SIZEY		300
#define UI_EQUIP_ICON_SIZE 50

class CUI_EquipPanel : public CUI
{
public:
	CUI_EquipPanel();
	virtual ~CUI_EquipPanel();

public:
	virtual void Initiate() {};
	virtual void Interact();
	virtual int	 Update();

private:
	const list<WeaponType>&	m_EquipWeapons;
	const ItemType&			m_EquipItem;
};

