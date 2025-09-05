#pragma once
#include "Bmp.h"

#define BmpMgr CBmpMgr::Get_Instance()

class CBmpMgr 
{
private:
	CBmpMgr();
	~CBmpMgr();

public:
	static CBmpMgr*		Get_Instance() { if (!m_pInstance) { m_pInstance = new CBmpMgr; } return m_pInstance; }
	static void			Destroy_Instance() { if (m_pInstance) { delete m_pInstance;	m_pInstance = nullptr; } }

public:
	void		Insert_Bmp(const TCHAR* pFilePath, const TCHAR* pImgKey);
	HDC			Find_Img(const TCHAR* pImgKey);

	void		Insert_Effect(const TCHAR* pFilePath, const TCHAR* pEftKey, const IMAGEINFO& _tInfo);
	HDC			Find_Eft(const TCHAR* pImgKey);
	IMAGEINFO*	Find_EftInfo(const TCHAR* pImgKey);

	void		Release();

private:
	static CBmpMgr*				m_pInstance;
	map<const TCHAR*, CBmp*>	m_mapBit;
	map<const TCHAR*, pair<CBmp*, IMAGEINFO>> m_mapEffect;
};