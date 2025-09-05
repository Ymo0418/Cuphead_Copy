#include "stdafx.h"
#include "MouseMgr.h"

CMouseMgr* CMouseMgr::m_pInstance = nullptr;

CMouseMgr::CMouseMgr()
{
	ZeroMemory(&m_tPrePoint, sizeof(POINT));
	ZeroMemory(&m_tCurPoint, sizeof(POINT));
	ZeroMemory(&m_tMouseMovement, sizeof(POINT));
}

CMouseMgr::~CMouseMgr()
{
}

void CMouseMgr::Update()
{
	if(m_tPrePoint.x != m_tCurPoint.x || m_tPrePoint.y != m_tCurPoint.y)
		m_tPrePoint = m_tCurPoint;

	GetCursorPos(&m_tCurPoint);
	ScreenToClient(g_hWnd, &m_tCurPoint);
	m_tMouseMovement = { m_tCurPoint.x - m_tPrePoint.x, m_tCurPoint.y - m_tPrePoint.y };

	//m_tMouseRect = { m_tCurPoint.x - MOUSE_RECT_SIZE,
	//				 m_tCurPoint.y - MOUSE_RECT_SIZE,
	//				 m_tCurPoint.x + MOUSE_RECT_SIZE,
	//				 m_tCurPoint.y + MOUSE_RECT_SIZE };
}