#pragma once
#include "Define.h"

#define KeyMgr CKeyMgr::Get_Instance()

class CKeyMgr
{
private:
	CKeyMgr();
	~CKeyMgr();

public:
	static CKeyMgr* Get_Instance()		{ if (!m_pInstance) { m_pInstance = new CKeyMgr; } return m_pInstance; }
	static void		Destroy_Instance()	{ if (m_pInstance) { delete m_pInstance;	m_pInstance = nullptr; } }

public:
	void Key_Update();
	bool Key_Pressing(int _iKey);
	bool Key_Down(int _iKey);
	bool Key_Up(int _iKey);

private:
	static CKeyMgr* m_pInstance;
	bool			m_bKeyStates[VK_MAX];
};

