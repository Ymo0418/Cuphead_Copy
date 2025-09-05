#include "stdafx.h"
#include "TileMgr.h"

CTileMgr* CTileMgr::m_pInstance = nullptr;

CTileMgr::CTileMgr()
{
}

CTileMgr::~CTileMgr()
{
}

void CTileMgr::Initialize()
{
}

void CTileMgr::Update()
{
}

void CTileMgr::Late_Update()
{
}

void CTileMgr::Render(HDC hDC)
{
	return;

	int	iCullX = abs((int)ScrollMgr->Get_ScrollX() / TILEX);
	int	iCullY = abs((int)ScrollMgr->Get_ScrollY() / TILEY);

	int	iMaxX = iCullX + WINCX / TILEX + 2;
	int	iMaxY = iCullY + WINCY / TILEY + 2;
	
	for (auto pTile : m_vecTile)
	{
		Rectangle(hDC,	pTile->tRect.left 	 +	(int)ScrollMgr->Get_ScrollX(), 
						pTile->tRect.top	 +	(int)ScrollMgr->Get_ScrollY(),
						pTile->tRect.right  +	(int)ScrollMgr->Get_ScrollX(),
						pTile->tRect.bottom +	(int)ScrollMgr->Get_ScrollY());
	}
}

void CTileMgr::Release()
{
	for_each(m_vecTile.begin(), m_vecTile.end(), Safe_Delete<TILE*>);
	m_vecTile.clear();
	for_each(m_vecStageTile.begin(), m_vecStageTile.end(), Safe_Delete<TILE*>);
	m_vecStageTile.clear();
}

void CTileMgr::Load_Tiles()
{
	Release();

	HANDLE		hFile = CreateFile(L"../Data/Tile.dat",		// 파일의 경로와 이름
		GENERIC_READ,			// 파일 접근 모드(GENERIC_WRITE : 쓰기(저장), GENERIC_READ : 읽기(불러오기)) 
		NULL,					// 공유 방식, 파일이 열려있는 상태에서 다른 프로세스가 오픈할 때 허가 할 것인가, NULL인 경우 공유하지 않음
		NULL,					// 보안 속성, NULL인 경우 기본 값
		OPEN_EXISTING,			// 생성 방식, CREATE_ALWAYS(쓰기), OPEN_EXISTING(읽기 : 있을 때만 열기)
		FILE_ATTRIBUTE_NORMAL,	// 파일 속성, FILE_ATTRIBUTE_NORMAL 아무런 속성 없는 파일 생성
		NULL);					// 생성될 파일의 속성을 제공할 템플릿 파일, NULL이면 사용하지 않음

	if (INVALID_HANDLE_VALUE == hFile)	// 개방 실패 시
	{
		MessageBox(g_hWnd, _T("Load File"), L"Fail", MB_OKCANCEL);
		return;
	}

	DWORD	dwByte(0);
	int		iDrawID(0), iOption(0);
	int		iX(0), iY(0);

	while (true)
	{
		ReadFile(hFile, &iX, sizeof(int), &dwByte, nullptr);
		ReadFile(hFile, &iY, sizeof(int), &dwByte, nullptr);

		if (0 == dwByte)
			break;

		TILE* pTile = new TILE(iX, iY);

		m_vecTile.push_back(pTile);

	}

	CloseHandle(hFile);

	#pragma region STAGE_TILE
	m_vecTile.push_back(new TILE(1824, 608, SCENE_SHOP));
	m_vecTile.push_back(new TILE(1440, 480, SCENE_STAGE1));
	m_vecTile.push_back(new TILE(1248, 1056, SCENE_STAGE2));
	m_vecTile.push_back(new TILE(1696, 1056, SCENE_STAGE3));
	#pragma endregion
	//MessageBox(g_hWnd, _T("Load 완료"), L"Success", MB_OKCANCEL);
}

void CTileMgr::Collision_Tile(INFO& _tInfo, const int& _iMoveX, const int& _iMoveY)
{
	bool bCollisionX = false;
	RECT rc{};
	const RECT& tRect = { LONG(_tInfo.fX - _tInfo.fCX * 0.5f), LONG(_tInfo.fY - _tInfo.fCY * 0.5f),
						  LONG(_tInfo.fX + _tInfo.fCX * 0.5f), LONG(_tInfo.fY + _tInfo.fCY * 0.5f) };

	const RECT& MoveRect1 = { tRect.left + _iMoveX, tRect.top, tRect.right + _iMoveX, tRect.bottom };

	for (auto pTile : m_vecTile)
	{
		if(IntersectRect(&rc, &(pTile->tRect), &MoveRect1))
		{
			if (pTile->eSceneId == SCENE_END)
			{
				_tInfo.fX += _iMoveX - (rc.right - rc.left) * (_iMoveX > 0 ? 1.f : -1.f);
				bCollisionX = true;
			}
			else if(!IntersectRect(&rc, &(pTile->tRect), &tRect))
			{
				UIMgr->Open_StagePanel(pTile->eSceneId);
			}
			break;
		}
	}

	if (bCollisionX == false)
		_tInfo.fX += _iMoveX;
	

	bool bCollisionY = false;
	rc = {};
	const RECT& MoveRect2 = { tRect.left, tRect.top + _iMoveY, tRect.right, tRect.bottom + _iMoveY };
	
	for (auto pTile : m_vecTile)
	{
		if (IntersectRect(&rc, &(pTile->tRect), &MoveRect2))
		{
			if (pTile->eSceneId == SCENE_END)
			{
				_tInfo.fY += _iMoveY - (rc.bottom - rc.top) * (_iMoveY > 0 ? 1.f : -1.f);
				bCollisionY = true;
			}
			else if (!IntersectRect(&rc, &(pTile->tRect), &tRect))
			{
				UIMgr->Open_StagePanel(pTile->eSceneId);
			}

			break;
		}
	}

	if (bCollisionY == false)
		_tInfo.fY += _iMoveY;
}

void CTileMgr::Collision_Stage(const INFO& _tInfo)
{
}
