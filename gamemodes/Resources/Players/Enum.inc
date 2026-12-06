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
	E_DIALOG_STATE:pDialogState,
	pLoginAttempts,
	bool:pSPY,
	bool:pSpawned,
	bool:pLogin,
	bool:pProcessing
}
new PlayerData[MAX_PLAYERS][E_ACCOUNT_DATA];
new c_RaceCheck[MAX_PLAYERS];