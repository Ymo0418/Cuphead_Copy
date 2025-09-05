#include "stdafx.h"
#include "Tile.h"

tagTile::tagTile()
{
	ZeroMemory(this, sizeof(TILE));
}

tagTile::~tagTile()
{
}

tagTile::tagTile(const int& _iX, const int& _iY, const Scene_Id& _eId) : iX(_iX), iY(_iY), eSceneId(_eId)
{
	tRect = { LONG(_iX - TILEX * 0.5f), LONG(_iY - TILEY * 0.5f),
			  LONG(_iX + TILEX * 0.5f), LONG(_iY + TILEY * 0.5f) };
}

tagTile::tagTile(tagTile& _tTile)
{
}

void tagTile::Render(HDC hDC)
{
}
