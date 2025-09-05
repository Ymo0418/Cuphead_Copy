#pragma once
#include "Define.h"
#include "AbstractFactory.h"
#include "ObjMgr.h"
#include "Weapon.h"

#define PLAYER_BASE_POSX 600
#define PLAYER_BASE_POSY 600
#define PLAYER_BASE_HP 3

#define PlayerMgr CPlayerMgr::Get_Instance()

class CPlayerMgr
{
private:
	CPlayerMgr();
	virtual ~CPlayerMgr();

public:
	static CPlayerMgr*	Get_Instance() { if (!m_pInstance) { m_pInstance = new CPlayerMgr; } return m_pInstance; }
	static void			Destroy_Instance() { if (m_pInstance) { delete m_pInstance;	m_pInstance = nullptr; } }
	void				Release();
	
	const IPOINT&		Get_PlayerWorldPos() { return m_tPlayerWorldPos; }
	void				Set_PlayerWorldPos(const int& _iX, const int& _iY) { m_tPlayerWorldPos = { _iX, _iY }; }
	const int			Get_PlayerTotalHp();

	const list<WeaponType>&	Get_EquipWeapons()	{ return m_EquipWeapons; }
	const ItemType&			Get_EquipItem()		{ return m_EquipItem; }
	const EQUIPS&			Get_OwnWeapons()	{ return m_vecOwnWeapons; }
	const EQUIPS&			Get_OwnItems()		{ return m_vecOwnItems; }
	const vector<bool>&		Get_ClearStages()	{ return m_vecClearStage; }
	void					Purchase_Weapon(const WeaponType& _eWeapon) { m_vecOwnWeapons[_eWeapon] = EQUIP_UNEQUIPED; }

	void				Equip_Weapon(const WeaponType& _eWeapon);
	void				Dequip_Weapon(const int& iNum);

private:
	static CPlayerMgr*	m_pInstance;
	IPOINT				m_tPlayerWorldPos;
	vector<bool>		m_vecClearStage;
	
	list<WeaponType>	m_EquipWeapons;
	ItemType			m_EquipItem;

	EQUIPS				m_vecOwnWeapons;
	EQUIPS				m_vecOwnItems;
};

