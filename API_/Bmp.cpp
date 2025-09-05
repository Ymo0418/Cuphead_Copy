#include "stdafx.h"
#include "Bmp.h"

CBmp::CBmp()
{
}

CBmp::~CBmp()
{
	Release();
}

void CBmp::Release()
{
	SelectObject(m_hMemDC, m_hOldmap);
	DeleteObject(m_hBitmap);
	DeleteDC(m_hMemDC);
}

void CBmp::Load_Bmp(const TCHAR* pFilePath)
{
	HDC hDC = GetDC(g_hWnd);			//최종적으로 그릴 윈도우의 DC정보를 복사해서 가져오고

	m_hMemDC = CreateCompatibleDC(hDC);	//윈도우DC기반의 새로운 메모리상 복사본을 만듬
	
	ReleaseDC(g_hWnd, hDC);				//처음에 복사한 복사본을 삭제

	m_hBitmap = (HBITMAP)LoadImage(NULL, pFilePath, IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE | LR_CREATEDIBSECTION);
	m_hOldmap = (HBITMAP)SelectObject(m_hMemDC, m_hBitmap);

	// 메모리DC를 윈도우 DC로 고속 복사
	// 이 함수를 Main마지막에 호출하여 한프레임동안 그려진걸 복사해서 메인DC에 그려주는 것 (아마)
	//BitBlt(m_hDC, 0, 0, WINCX, WINCY, hMemDC, 0, 0, SRCCOPY);	
}