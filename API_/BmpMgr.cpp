#include "stdafx.h"
#include "BmpMgr.h"

CBmpMgr* CBmpMgr::m_pInstance = nullptr;

CBmpMgr::CBmpMgr()
{
}

CBmpMgr::~CBmpMgr()
{
	Release();
}

void CBmpMgr::Insert_Bmp(const TCHAR* pFilePath, const TCHAR* pImgKey)
{
	auto iter = find_if(m_mapBit.begin(), m_mapBit.end(), [&](auto& MyPair)->bool { if (!lstrcmp(MyPair.first, pImgKey)) { return true; } return false; });

	if (iter == m_mapBit.end()) 
	{
		CBmp* pBmp = new CBmp;
		pBmp->Load_Bmp(pFilePath);
		m_mapBit.insert({ pImgKey, pBmp });
	}
}

HDC CBmpMgr::Find_Img(const TCHAR* pImgKey)
{
	auto iter = find_if(m_mapBit.begin(), m_mapBit.end(), CTagFinder(pImgKey));

	if (iter == m_mapBit.end()) { return nullptr; }

	return iter->second->Get_MemDC();
}

void CBmpMgr::Insert_Effect(const TCHAR* pFilePath, const TCHAR* pEftKey, const IMAGEINFO& _tInfo)
{
	auto iter = find_if(m_mapBit.begin(), m_mapBit.end(), [&](auto& MyPair)->bool { if (!lstrcmp(MyPair.first, pEftKey)) { return true; } return false; });

	if (iter == m_mapBit.end())
	{
		CBmp* pBmp = new CBmp;
		pBmp->Load_Bmp(pFilePath);
		m_mapEffect.insert({ pEftKey, {pBmp, _tInfo } });
	}
}

HDC CBmpMgr::Find_Eft(const TCHAR* pImgKey)
{
	auto iter = find_if(m_mapEffect.begin(), m_mapEffect.end(), CTagFinder(pImgKey));

	if (iter == m_mapEffect.end()) { return nullptr; }

	return (iter->second).first->Get_MemDC();
}

IMAGEINFO* CBmpMgr::Find_EftInfo(const TCHAR* pImgKey)
{
	auto it = find_if(m_mapEffect.begin(), m_mapEffect.end(), CTagFinder(pImgKey));

	if (it == m_mapEffect.end()) { return nullptr; }

	return &((it->second).second);
}

void CBmpMgr::Release()
{
	for_each(m_mapBit.begin(), m_mapBit.end(), [](auto& MyPair) { if (MyPair.second) { delete MyPair.second; MyPair.second = nullptr; }});
	m_mapBit.clear();

	for (auto it = m_mapEffect.begin(); it != m_mapEffect.end(); ++it)
	{
		if ((*it).second.first != nullptr)
		{
			delete ((*it).second.first);
			(*it).second.first = nullptr;
		}
	}
	m_mapEffect.clear();
}
