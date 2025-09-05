#pragma once
#include "Define.h"
#include "BmpMgr.h"
#include "MouseMgr.h"

class CUI_Child
{
public:
	CUI_Child(const IINFO& _tParentIInfo, const TCHAR* _tcImageTag, const IINFO& _tIInfo, const IINFO& _tImageInfo);
	virtual ~CUI_Child();

public:
	virtual void Initiate();
	virtual int  Update();
	virtual void Update_Rect();
	virtual int  Interact() PURE;
	virtual void Render(HDC hDC);
	virtual void Release();
	virtual void Set_ImageInfo(const IINFO& _tInfo) { m_tImageInfo = _tInfo; }

protected:
	IINFO			m_tIInfo;
	IINFO			m_tImageInfo; //이미지의 x,y에서 cx, cy만큼 출력
	RECT			m_tRect;
	const IINFO&	m_tParentIInfo;
	const TCHAR*	m_tcImageTag;
};

