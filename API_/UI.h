#pragma once
#include "Define.h"
#include "UI_Child.h"

#define	UI_HANDLE_HEIGHT 15;

class CUI
{
public:
	CUI(const TCHAR* _tcImageTag);
	CUI(const TCHAR* _tcImageTag, const IINFO& _tIInfo, const IINFO& _tImageInfo);
	virtual ~CUI();

public:
	virtual void Initiate();
	virtual int  Update();
	virtual void Interact();
	virtual void Render(HDC hDC);			//For Test
	virtual void Release();
	virtual void Update_Rect();

	const IINFO&	Get_Info()								 { return m_tIInfo; }
	void			Set_Info(const IINFO& _tIInfo)			 { m_tIInfo = _tIInfo; }
	void			Move_Pos(const int& _iX, const int& _iY) { m_tIInfo.iX += _iX; m_tIInfo.iY += _iY; }
	const RECT&		Get_Rect()								 { return m_tRect;}
	const RECT&		Get_HandleRect()				{ return m_tHandleRect; }
	const int&		Get_RenderOrder()				{ return m_iRenderOrder; }

	void			Set_RenderOrder(const int& _iOrder) { m_iRenderOrder = _iOrder; }

	void			Add_Child(CUI_Child* _pChild);

protected:
	IINFO				m_tIInfo;
	IINFO				m_tImageInfo;	//이미지의 x,y에서 cx, cy만큼 출력
	RECT				m_tRect;
	RECT				m_tHandleRect;
	int					m_iRenderOrder;
	vector<CUI_Child*>	m_vecChild;
	const TCHAR*		m_tcImageTag;
};

