#pragma once
#include "Define.h"
#include "Player.h"

class CCollisionMgr
{
public:
	CCollisionMgr();
	~CCollisionMgr();

public:
	static void Collision_Rect(list<CObj*> _Dst, list<CObj*> _Src);
	static void Collision_Parry(list<CObj*> _pPlayer, list<CObj*> _Src);
	static bool Check_RectCollision(CObj* _Dst, CObj* _Src);
	static bool Check_RectRectCollision(const RECT& _Dst, const RECT& _Src);
};

