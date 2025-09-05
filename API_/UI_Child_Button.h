#pragma once
#include "UI_Child.h"
#include "SceneMgr.h"

class CUI_Child_Button : public CUI_Child
{
public:
	CUI_Child_Button(const IINFO& _tParentIInfo, const TCHAR* _tcImageTag, const IINFO& _tIInfo, const IINFO& _tImageInfo);
	virtual ~CUI_Child_Button();

public:
	//virtual void Initiate();
	//virtual int  Update();
	//virtual void Update_Rect();
	virtual int Interact();
	//virtual void Render(HDC hDC);
	//virtual void Release();
};

