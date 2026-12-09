enum E_DIALOG_STATE
{
	DIALOG_NONE,
	DIALOG_LOGIN,
	DIALOG_REGISTER
}

enum E_ACCOUNT_DATA
{
	pID,
	pUsername[MAX_PLAYER_NAME + 1],
	pPassword[65],
	pAdmin,
	pIP[16], 
	pSerial[40+1],
	pLevel,
	pMoney,
	pSkin,
	Float:pHealth,
	Float:pArmour,
	Float:pPos[4],
	pInterior,
	pVirtualWorld,
	
	pLoginTimer,
	pHashRace,
	pLoginAttempts,
	pEditingDoor,
	pDoorCooldown,
	E_DIALOG_STATE:pDialogState,
	bool:pAdminDuty,
	//bool:pSPY,
	bool:pSpawned,
	bool:pLogin,
	bool:pProcessing
}
new PlayerData[MAX_PLAYERS][E_ACCOUNT_DATA];
new c_RaceCheck[MAX_PLAYERS];

// ============================================================================
// ADMIN RANKS & CONSTANTS
// ============================================================================

enum
{
	NONE_ADMIN,
	ADMIN_HELPER,
	ADMIN_MOD,
    ADMIN_GENERAL,
	ADMIN_SENIOR,
	ADMIN_HEAD
}
#define MAX_ADMIN_LEVEL 5