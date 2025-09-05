#pragma once

#define WINCX		800
#define WINCY		600
#define PI			3.14159265358979f
#define GRAVITY		9.8f

#define PURE			= 0
#define OBJ_NOEVENT		0
#define OBJ_DEAD		1
#define OBJ_EVENT		2

#define OBJ_SCENECHANGE 2

#define LOOK_RIGHT				true
#define LOOK_LEFT				false

enum Obj_Id
{
	OBJ_START,
	OBJ_NOTHING,
	OBJ_ENEMY,			// 총알 맞음, 플레이어 피격
	OBJ_ENEMY_CANTHIT,  // 총알 통과, 플레이어 피격
	OBJ_ENEMY_PARRY,	// 총알 통과, 플레이어 피격
	OBJ_BULLET_PLAYER,
	OBJ_BACK,
	OBJ_PLAYER,
	OBJ_EFFECT,
	OBJ_UI,
	OBJ_MOUSE,
	OBJ_END
};

enum Bullet_Dir
{
	DIR_R,
	DIR_RU,
	DIR_U,
	DIR_LU,
	DIR_L,
	DIR_LD,
	DIR_D,
	DIR_RD
};

enum CHANNELID
{
	SOUND_BGM,
	SOUND_EFFECT,
	SOUND_VERTICAL,
	SOUND_HORIZONTAL,
	SOUND_HIT,
	SOUND_WEAPON,
	MAXCHANNEL
};

enum TileType { TILE_NONE, TILE_BLOCK, TILE_ENTER, TILE_END };
enum WeaponType { WEAPON_BASIC, WEAPON_SPREAD, WEAPON_YASUO, WEAPON_END };
enum ItemType	{ ITEM_HEART, ITEM_TWINHEART, ITEM_COFFEE, ITEM_END};
enum EquipmentState { EQUIP_NOTHAVE, EQUIP_UNEQUIPED, EQUIP_EQUIPED, EQUIP_END };
typedef vector<EquipmentState> EQUIPS;
enum Scene_Id {	SCENE_LOGO,	SCENE_WORLD, SCENE_STAGE1, SCENE_STAGE2, SCENE_STAGE3, SCENE_SHOP, SCENE_TUTO, SCENE_ENDING, SCENE_END };
enum UIType { UI_STAGE, UI_INVENTORY, UI_EQUIP, UI_END };
enum EndingType { END_DEAD, END_BRAVO, END_KNACK, END_END };

typedef struct tagInfo  { float fX, fY, fCX, fCY; }INFO;
typedef struct tagIInfo { int iX, iY, iCX, iCY; }IINFO;
typedef struct tagFrame { short sFrameStart, sFrameEnd, sMotion; DWORD dwSpeed, dwTime; }FRAME;
typedef struct tagGhost { bool bRight; float fLeft, fTop; short sFrameStart, sFrameMotion; }GHOST;

typedef struct tagIPoint
{
	int iX, iY;
	tagIPoint() { ZeroMemory(this, sizeof(tagIPoint)); }
	tagIPoint(const int& _iX, const int& _iY) { iX = _iX; iY = _iY; }
}IPOINT;

typedef struct tagFPoint 
{ 
	float fX, fY;
	tagFPoint() { ZeroMemory(this, sizeof(tagFPoint)); }
	tagFPoint(const float& _fX, const float& _fY) { fX = _fX; fY = _fY; }
}FPOINT;

#pragma region KeyMgr
#define VK_ESC	0x1B
#define VK_Z	0x5A
#define VK_X	0x58
#define VK_C	0x43
#define VK_V	0x56
#define VK_MAX	0xff
#pragma endregion

#pragma region BmpMgr
class CTagFinder 
{
public:
	CTagFinder(const TCHAR* pKey) : m_pKey(pKey) {}

public:
	template<typename T>
	bool operator()(T& MyPair) 
	{
		if (!lstrcmp(MyPair.first, m_pKey)) { return true; }

		return false;
	}

private:
	const TCHAR* m_pKey;
};

typedef struct tagImageInfo
{
	int		 FrameW, FrameH;
	short	 sFrameEnd;
	DWORD	 dwFrameSpeed;
	COLORREF dwBackColor;
}IMAGEINFO;

#pragma endregion

template<typename T>
void Safe_Delete(T& p) { if (p) { delete p; p = nullptr; } }

extern HWND g_hWnd;