#include "stdafx.h"
#include "PlayerMgr.h"

CPlayerMgr* CPlayerMgr::m_pInstance = nullptr;

CPlayerMgr::CPlayerMgr()
{
	m_tPlayerWorldPos = { PLAYER_BASE_POSX, PLAYER_BASE_POSY };
	m_tPlayerWorldPos = { 650, 790 };
	m_vecClearStage.assign(3, false);

	m_EquipWeapons.push_back(WEAPON_BASIC);
	m_EquipItem = ITEM_END;

	m_vecOwnWeapons.assign(WEAPON_END, EQUIP_NOTHAVE);
	m_vecOwnItems.assign(ITEM_END, EQUIP_NOTHAVE);

	m_vecOwnWeapons[WEAPON_BASIC] = EQUIP_EQUIPED;
	m_vecOwnWeapons[WEAPON_SPREAD] = EQUIP_NOTHAVE;
	m_vecOwnWeapons[WEAPON_YASUO] = EQUIP_NOTHAVE;
}

CPlayerMgr::~CPlayerMgr()
{
	Release();
}

void CPlayerMgr::Release()
{
}

const int CPlayerMgr::Get_PlayerTotalHp()
{
	switch (m_EquipItem)
	{
	case ITEM_HEART:
		return PLAYER_BASE_HP + 1;
		break;
	case ITEM_TWINHEART:
		return PLAYER_BASE_HP + 2;
		break;
	default:
		return PLAYER_BASE_HP;
		break;
	}
}

void CPlayerMgr::Equip_Weapon(const WeaponType& _eWeapon)
{
	if (m_vecOwnWeapons[_eWeapon] == EQUIP_NOTHAVE)
		return;

	//#. 1번째에 장착중인 무기 장착 시도
	if (m_EquipWeapons.front() == _eWeapon)
	{
		return;
	}
	
	//#. 2번째에 장착중인 무기 장착 시도
	else if (m_EquipWeapons.back() == _eWeapon)
	{
		m_EquipWeapons.reverse();
	}

	//#. 새로운 무기 장착 시도
	else
	{
		//#. 기존 2번째에 장착중인 무기 장착 해제
		if (m_EquipWeapons.size() == 2)
		{
			m_vecOwnWeapons[m_EquipWeapons.back()] = EQUIP_UNEQUIPED;
			m_EquipWeapons.pop_back();
		}

		//#. 새로운 무기를 2번째에 장착
		m_vecOwnWeapons[_eWeapon] = EQUIP_EQUIPED;
		m_EquipWeapons.push_back(_eWeapon);
	}
	
}

void CPlayerMgr::Dequip_Weapon(const int& iNum)
{
	if (m_EquipWeapons.size() == 1)
		return;

	switch (iNum)
	{
	case 1:
		m_vecOwnWeapons[m_EquipWeapons.front()] = EQUIP_UNEQUIPED;
		m_EquipWeapons.pop_front();
		break;
	case 2:
	default:
		m_vecOwnWeapons[m_EquipWeapons.back()] = EQUIP_UNEQUIPED;
		m_EquipWeapons.pop_back();
		break;
	}
}
