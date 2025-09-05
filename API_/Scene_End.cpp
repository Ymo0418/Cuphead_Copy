#include "stdafx.h"
#include "Scene_End.h"

CScene_End::CScene_End()
{
	m_dwTime = GetTickCount();
	ScrollMgr->Set_ScrollX(0);
	ScrollMgr->Set_ScrollY(0);
	ScrollMgr->Set_ScrollLock(1500, 600);
	EffectMgr->Enter_Scene();
}

CScene_End::~CScene_End()
{
}

void CScene_End::Initialize()
{
}

int CScene_End::Update()
{
	if (!m_bTrigger && m_dwTime + THANKYOU_TIME <= GetTickCount())
	{
		SoundMgr->PlaySound(L"ThankYou.mp3", SOUND_EFFECT, 0.5f);
		m_bTrigger = true;
	}

	EffectMgr->Update();
	return 0;
}

void CScene_End::Late_Update()
{
	EffectMgr->Late_Update();
}

void CScene_End::Render(HDC hDC)
{
	HDC	hGroundDC = BmpMgr->Find_Img(L"StageEnd_Background");
	GdiTransparentBlt(hDC,
		0, 0,
		785, 580,
		hGroundDC,
		0, 0,
		1280, 720,
		(int)RGB(0, 0, 0));

	EffectMgr->Render(hDC);
	EffectMgr->ScreenRender(hDC);
}

void CScene_End::Release()
{
	EffectMgr->Release();
	SoundMgr->StopAll();
}

void CScene_End::Restart_Scene()
{
}

void CScene_End::Add_Line()
{
}
