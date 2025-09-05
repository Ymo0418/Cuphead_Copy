#pragma once
#include "UI.h"

class CUI_StagePanel : public CUI
{
public:
	CUI_StagePanel(Scene_Id _eId);
	virtual ~CUI_StagePanel();

public:
	virtual void Initiate() {};
	virtual void Interact();

private:
	Scene_Id	m_eId;
};

