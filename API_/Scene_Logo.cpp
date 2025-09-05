#include "stdafx.h"
#include "Scene_Logo.h"
#include "UI_StagePanel.h"

CScene_Logo::CScene_Logo()
{
	CUI* pPanel = new CUI_StagePanel(SCENE_WORLD);
	UIMgr->Add_DynamicUI(pPanel);
	SoundMgr->PlayBGM(L"Title.wav", 1.f);
	EffectMgr->Enter_Scene();
	ZeroMemory(&m_tFrame, sizeof(FRAME));	
	m_tFrame.dwSpeed = 80;
	m_tFrame.dwTime = 0;
	m_tFrame.sFrameEnd = 19;
}

CScene_Logo::~CScene_Logo()
{
	Release();
}

void CScene_Logo::Initialize()
{
}

int CScene_Logo::Update()
{
	if (KeyMgr->Key_Down('S'))
	{
		SoundMgr->StopAll();
	}
	EffectMgr->Update();
	UIMgr->Update();
	return 0;
}

void CScene_Logo::Late_Update()
{
	EffectMgr->Late_Update();
	UIMgr->Late_Update();

	if (!m_bReverse)
	{
		if (m_tFrame.dwTime + m_tFrame.dwSpeed < GetTickCount())
		{
			++m_tFrame.sFrameStart;

			if (m_tFrame.sFrameStart > m_tFrame.sFrameEnd)
			{
				--m_tFrame.sFrameStart;
				m_bReverse = true;
			}

			m_tFrame.dwTime = GetTickCount();
		}
	}
	else
	{
		if (m_tFrame.dwTime + m_tFrame.dwSpeed < GetTickCount())
		{
			--m_tFrame.sFrameStart;

			if (m_tFrame.sFrameStart < 0)
			{
				++m_tFrame.sFrameStart;
				m_bReverse = false;
			}

			m_tFrame.dwTime = GetTickCount();
		}
	}
}

void CScene_Logo::Render(HDC hDC)
{
	HDC	hGroundDC = BmpMgr->Find_Img(L"StageL_Background");	
	GdiTransparentBlt(hDC,
		0, 0,
		800, 600,
		hGroundDC,
		0, 0,
		1200, 800,
		(int)RGB(1, 1, 1));

	HDC hMemDC = BmpMgr->Find_Img(L"StageL_Cupheads");
	GdiTransparentBlt(hDC,
		100, 150,
		600, 450,
		hMemDC,
		m_tFrame.sFrameStart * 1100, 0,
		1100, 620,
		(int)RGB(1, 1, 1));

	EffectMgr->Render(hDC);
	EffectMgr->ScreenRender(hDC);
}

void CScene_Logo::Release()
{
	EffectMgr->Release();
	UIMgr->Release();
	SoundMgr->StopAll();
}

void CScene_Logo::Restart_Scene()
{
}
