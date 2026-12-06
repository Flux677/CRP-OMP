#include <open.mp>
#undef MAX_PLAYERS
#define MAX_PLAYERS 5
#include <a_mysql>
#include <samp_bcrypt>
#include <YSI_Data\y_iterate>
#include <easyDialog>
#include <sscanf2>
#include <Pawn.CMD>
#include <streamer>

main() {
	printf("Gamemode Develompent.");
}

#include "Resources\Handle"

public OnGameModeInit() {
	if(DBConnect()) {
		ServerInit();
		SetTimer("OnAutoSaveAccounts", 300000, true);
	} else 
	{
		printf("Server gagal berjalan!.");
		return 0;
	}
	return 1;
}

public OnGameModeExit() {
	for(new i = 0; i < MAX_PLAYERS; i++) {
		if(IsPlayerConnected(i) && PlayerData[i][pLogin]) {
			SavePlayerData(i);
		}
	}
	DBDisconnect();
	return 1;
}

public OnIncomingConnection(playerid, ip_address[], port) {
	
	return 1;
}

public OnPlayerConnect(playerid) {
	if(IsPlayerNPC(playerid)) return 1;
	ResetPlayerData(playerid);
	c_RaceCheck[playerid]++;
	GetPlayerName(playerid, PlayerData[playerid][pUsername], MAX_PLAYER_NAME + 1);
	TogglePlayerSpectating(playerid, true);
	if(!IsValidRoleplayName(PlayerData[playerid][pUsername])) {
		SendClientMessage(playerid, -1, "Nama kamu tidak mendukung roleplay(Wajib Depan_Belakang)");
		KickPlayerDelayed(playerid);
		return 1;
	}
	
	GetPlayerIp(playerid, PlayerData[playerid][pIP], 16);
	gpci(playerid, PlayerData[playerid][pSerial], 40+1);
	new query[128];
	mysql_format(c_SQL, query, sizeof(query), "SELECT * FROM `accounts` WHERE username = '%e' LIMIT 1", PlayerData[playerid][pUsername]);
	mysql_tquery(c_SQL, query, "OnAccountCheck", "dd", playerid, c_RaceCheck[playerid]);
	return 1;
}

public OnPlayerDisconnect(playerid, reason) {
	SavePlayerData(playerid);
	ResetPlayerData(playerid);
	c_RaceCheck[playerid]++;
	return 1;
}

public OnPlayerSpawn(playerid)
{
    if (!PlayerData[playerid][pLogin])
    {
        KickPlayerDelayed(playerid);
        return 1;
    }
    SetPlayerSkin(playerid, PlayerData[playerid][pSkin]);
    SetPlayerInterior(playerid, PlayerData[playerid][pInterior]);
    SetPlayerVirtualWorld(playerid, PlayerData[playerid][pVirtualWorld]);
    SetPlayerScore(playerid, PlayerData[playerid][pLevel]);
    ResetPlayerMoney(playerid);
    GivePlayerMoney(playerid, PlayerData[playerid][pMoney]);
    SetPlayerHealth(playerid, PlayerData[playerid][pHealth]);
    SetPlayerArmour(playerid, PlayerData[playerid][pArmour]);
    PlayerData[playerid][pSpawned] = true;
    return 1;
}

public OnPlayerDeath(playerid, killerid, WEAPON:reason)
{
    return 1;
}


public OnPlayerRequestSpawn(playerid) {
	if (!PlayerData[playerid][pLogin])
        return 0;
    return 1;
}

public OnPlayerText(playerid, text[])
{
	if(!PlayerData[playerid][pLogin] || !PlayerData[playerid][pSpawned])
	{
		Error(playerid, "You must be spawned or logged in to use chat.");
		return 0;
	}

	new lstr[144];
	format(lstr, sizeof(lstr), "%s says: %s", ReturnName(playerid), text);
	ProxDetector(25.0, playerid, lstr, 0xE6E6E6E6, 0xC8C8C8C8, 0xAAAAAAAA, 0x8C8C8C8C, 0x6E6E6E6E);

	SetPlayerChatBubble(playerid, text, COLOR_WHITE, 10.0, 3000);
	ApplyAnimation(playerid, "PED", "IDLE_CHAT", 4.1, false, false, false, false, 0);
	return 0;
}


public OnQueryError(errorid, const error[], const callback[], const query[], MySQL:handle)
{
  printf("[MySQL] %s (Public-Function: %s) (#%d)", error, callback, errorid);
  return 1;
}