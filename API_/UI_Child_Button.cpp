#include "stdafx.h"
#include "UI_Child_Button.h"

CUI_Child_Button::CUI_Child_Button(const IINFO& _tParentIInfo, const TCHAR* _tcImageTag, const IINFO& _tIInfo, const IINFO& _tImageInfo)
	: CUI_Child(_tParentIInfo, _tcImageTag, _tIInfo, _tImageInfo)
{
}

CUI_Child_Button::~CUI_Child_Button()
{
	Release();
}

int CUI_Child_Button::Interact()
{
	if (PtInRect(&m_tRect, MouseMgr->Get_MousePoint()))
	{
		return OBJ_EVENT;
	}

	return OBJ_NOEVENT;
}
