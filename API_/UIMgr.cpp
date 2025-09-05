#include "stdafx.h"
#include "UIMgr.h"
#include "UI_StagePanel.h"

CUIMgr* CUIMgr::m_pInstance = nullptr;

CUIMgr::CUIMgr()
{
	m_iDynamicUICount = 0;
	m_pSelectedUI = nullptr;
}

CUIMgr::~CUIMgr()
{
	Release();
}

void CUIMgr::Initialize()
{
	BmpMgr->Insert_Bmp(L"../Images/UI/ExCard.bmp", L"UI_ExCard");
	BmpMgr->Insert_Bmp(L"../Images/UI/Health.bmp", L"UI_Health");
	BmpMgr->Insert_Bmp(L"../Images/UI/StagePanel.bmp", L"UI_StagePanel");
	BmpMgr->Insert_Bmp(L"../Images/UI/InvenPanel.bmp", L"UI_InvenPanel");
	BmpMgr->Insert_Bmp(L"../Images/UI/EquipPanel.bmp", L"UI_EquipPanel");
	BmpMgr->Insert_Bmp(L"../Images/UI/Icon.bmp", L"UI_EquipmentIcon");
}

void CUIMgr::Update()
{
	for (auto pUI : m_StaticUIList)
	{
		pUI->Update();
	}

	for (auto pUI : m_DynamicUIList)
	{
		pUI->Update();
		m_RenderList.push_back(pUI);
	}
}

void CUIMgr::Late_Update()
{
	if (!m_DynamicUIList.empty())
	{
		MouseMgr->Update();

		if (KeyMgr->Key_Down('Q'))
		{
			if (m_pSelectedUI == m_DynamicUIList.back())
				m_pSelectedUI = nullptr;
			Safe_Delete<CUI*>(m_DynamicUIList.back());
			m_DynamicUIList.pop_back();

			m_RenderList.clear();
			for (auto pUI : m_DynamicUIList)
			{
				m_RenderList.push_back(pUI);
			}
		}

		if (KeyMgr->Key_Down(VK_LBUTTON))
		{
			RECT rc{};
			CUI* pTopUI = nullptr;
			for (auto pUI : m_DynamicUIList)
			{
				if (PtInRect(&(pUI->Get_Rect()), MouseMgr->Get_MousePoint()))
				{
					if (!pTopUI || (pTopUI->Get_RenderOrder() < pUI->Get_RenderOrder()))
						pTopUI = pUI;
				}
			}

			if (pTopUI)
			{
				pTopUI->Set_RenderOrder(1000);
				if (PtInRect(&(pTopUI->Get_HandleRect()), MouseMgr->Get_MousePoint()))
				{
					m_pSelectedUI = pTopUI;
				}
				else
				{
					pTopUI->Interact();	//버튼이나 다른 자식 UI와 상호작용
				}
			}
		}

		else if (KeyMgr->Key_Up(VK_LBUTTON))
		{
			m_pSelectedUI = nullptr;
		}

		else if (m_pSelectedUI && KeyMgr->Key_Pressing(VK_LBUTTON))
		{
			m_pSelectedUI->Move_Pos(MouseMgr->Get_MouseMovement().x, MouseMgr->Get_MouseMovement().y);
		}
	}
}

void CUIMgr::Render(HDC hDC)
{
	for (auto pUI : m_StaticUIList)
	{
		pUI->Render(hDC);
	}

	m_RenderList.sort([](CUI* pDst, CUI* pSrc)->bool	{ return pDst->Get_RenderOrder() < pSrc->Get_RenderOrder();	});
	int i = 0;
	for (auto pUI : m_RenderList)
	{
		pUI->Render(hDC);
		pUI->Set_RenderOrder(i * 10);
		++i;
	}
	m_RenderList.clear();
}

void CUIMgr::Release()
{
	for (auto pUI : m_StaticUIList)
	{
		Safe_Delete<CUI*>(pUI);
	}
	m_StaticUIList.clear();

	for (auto pUI : m_DynamicUIList)
	{
		Safe_Delete<CUI*>(pUI);
	}
	m_DynamicUIList.clear();
	m_RenderList.clear();
}

void CUIMgr::Add_StaticUI(CUI * _pUI)
{
	m_StaticUIList.push_back(_pUI);
}

void CUIMgr::Add_DynamicUI(CUI* _pUI)
{
	_pUI->Set_RenderOrder(m_iDynamicUICount * 10);
	++m_iDynamicUICount;

	m_DynamicUIList.push_back(_pUI);
}

void CUIMgr::Open_StagePanel(Scene_Id _eId)
{
	CUI* pPanel = new CUI_StagePanel(_eId);
	Add_DynamicUI(pPanel);
}
