#include "stdafx.h"
#include "CollisionMgr.h"

CCollisionMgr::CCollisionMgr()
{
}

CCollisionMgr::~CCollisionMgr()
{
}

void CCollisionMgr::Collision_Rect(list<CObj*> _Dst, list<CObj*> _Src)
{
	RECT	rc{};

	for (auto& Dst : _Dst)
	{
		for (auto& Src : _Src)
		{
			if (IntersectRect(&rc, &(Dst->Get_Rect()), &(Src->Get_Rect())))
			{
				Dst->Get_Damaged(Src->Get_Damage());
				Src->Get_Damaged(Dst->Get_Damage());
			}
		}
	}
}

void CCollisionMgr::Collision_Parry(list<CObj*> _pPlayer, list<CObj*> _Src)
{
	RECT	rc{};
	
	CPlayer* pPlayer = static_cast<CPlayer*>(_pPlayer.front());

	for (auto& Src : _Src)
	{
		if (Check_RectCollision(pPlayer, Src))
		{
			if (pPlayer->Get_IsParrying())
				pPlayer->Parry();
			else
				pPlayer->Get_Damaged(1);
		
			Src->Get_Damaged();
		}
	
	}
}

/*
void CCollisionMgr::Collision_RectEx(list<CObj*> _Dst, list<CObj*> _Src)
{
	float fX(0.f), fY(0.f);

	for (auto& Dst : _Dst)
	{
		for (auto& Src : _Src)
		{
			if (Check_RectCollision(Dst, Src, &fX, &fY))
			{
				// 상, 하 충돌
				if (fX > fY)
				{
					// 상 충돌
					if (Dst->Get_Info().fY < Src->Get_Info().fY)
					{
						Dst->Set_PosY(-fY);
					}
					// 하 충돌
					else
					{
						Dst->Set_PosY(fY);
					}
				}

				else // 좌, 우 충돌
				{
					// 좌 충돌
					if (Dst->Get_Info().fX < Src->Get_Info().fX)
					{
						Dst->Set_PosX(-fX);
					}
					// 우 충돌
					else
					{
						Dst->Set_PosX(fX);
					}
				}
			}
		}
	}
}
*/

/*
void CCollisionMgr::Collision_Circle(list<CObj*> _Dst, list<CObj*> _Src)
{
	for (auto& Dst : _Dst)
	{
		for (auto& Src : _Src)
		{
			if (Check_Circle(Dst, Src))
			{
				Dst->Set_Dead();
				Src->Set_Dead();
			}
		}
	}
}
*/

/*
bool CCollisionMgr::Check_Circle(CObj * _Dst, CObj * _Src)
{
	// abs : 절대값을 만들어주는 함수

	float	fWidth = fabs(_Dst->Get_Info().fX - _Src->Get_Info().fX);
	float	fHeight = fabs(_Dst->Get_Info().fY - _Src->Get_Info().fY);

	float	fDiagonal = sqrt(fWidth * fWidth + fHeight * fHeight);
	float	fRadius = (_Dst->Get_Info().fCX + _Src->Get_Info().fCX) * 0.5f;

	return fRadius >= fDiagonal;
}
*/

bool CCollisionMgr::Check_RectCollision(CObj* _Dst, CObj* _Src)
{
	const float& fWidth  = fabs(_Dst->Get_Info().fX - _Src->Get_Info().fX);
	const float& fRadiusX = (_Dst->Get_Info().fCX + _Src->Get_Info().fCX) * 0.5f;
	
	if (fRadiusX < fWidth) { return false; }

	const float& fHeight = fabs(_Dst->Get_Info().fY - _Src->Get_Info().fY);
	const float& fRadiusY = (_Dst->Get_Info().fCY + _Src->Get_Info().fCY) * 0.5f;

	if (fRadiusY < fHeight) { return false; }

	return true;
}

bool CCollisionMgr::Check_RectRectCollision(const RECT& _Dst, const RECT& _Src)
{
	RECT rc{};

	return (IntersectRect(&rc, &_Dst, &_Src) != 0);
}
