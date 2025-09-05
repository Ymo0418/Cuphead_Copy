#include "stdafx.h"
#include "KeyMgr.h"

CKeyMgr* CKeyMgr::m_pInstance = nullptr;

CKeyMgr::CKeyMgr()
{
	ZeroMemory(m_bKeyStates, sizeof(m_bKeyStates));
}

CKeyMgr::~CKeyMgr()
{
}

// 누르고 있는 경우
bool CKeyMgr::Key_Pressing(int _iKey)
{
	if (GetAsyncKeyState(_iKey) & 0x8000) { return true; }
	return false;
}

// 누른 경우
bool CKeyMgr::Key_Down(int _iKey)
{
	if (!m_bKeyStates[_iKey] && (GetAsyncKeyState(_iKey) & 0x8000))
	{
		m_bKeyStates[_iKey] = !m_bKeyStates[_iKey];
		return true;
	}

	return false;
}

// 땐 경우
bool CKeyMgr::Key_Up(int _iKey)
{
	if (m_bKeyStates[_iKey] && !(GetAsyncKeyState(_iKey) & 0x8000)) 
	{
		m_bKeyStates[_iKey] = !m_bKeyStates[_iKey];
		return true;
	}

	return false;
}

void CKeyMgr::Key_Update()
{
	for (int i = 0; i < VK_MAX; ++i)
	{
		if (m_bKeyStates[i] && !(GetAsyncKeyState(i) & 0x8000))
		{
			m_bKeyStates[i] = !m_bKeyStates[i];
		}

		if (!m_bKeyStates[i] && (GetAsyncKeyState(i) & 0x8000))
		{
			m_bKeyStates[i] = !m_bKeyStates[i];
		}
	}
}