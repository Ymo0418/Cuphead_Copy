#pragma once
#include "ScrollMgr.h"
#include "Define.h"

#define TILEX 64
#define TILEY 64

typedef struct tagTile
{
	tagTile();
	tagTile(const int& _iX, const int& _iY, const Scene_Id& _eId = SCENE_END);
	tagTile(tagTile& _tTile);
	~tagTile();

	void Render(HDC hDC);

	int		 iX, iY;
	Scene_Id eSceneId;
	RECT	 tRect;

}TILE;

