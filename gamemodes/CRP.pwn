#include <open.mp>
#undef MAX_PLAYERS
#define MAX_PLAYERS 5
#include <a_mysql>
#include <samp_bcrypt>
#include <streamer>
#include <foreach>
#include <easyDialog>
#include <sscanf2>
#include <Pawn.CMD>
#include <crashdetect>

main() {
	printf("Gamemode Development.");
}

#include "Resources\Handle"

public OnGameModeInit() {
	if(DBConnect()) {
		ServerInit();
		SetTimer("OnAutoSaveAccounts", 300000, true);
		LoadDoors();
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
	PlayerData[playerid][pHashRace] = 0;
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

public OnPlayerSpawn(playerid) {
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
    SetPlayerMoneyEx(playerid, PlayerData[playerid][pMoney]);
    SetPlayerHealthEx(playerid, PlayerData[playerid][pHealth]);
    SetPlayerArmourEx(playerid, PlayerData[playerid][pArmour]);
    PlayerData[playerid][pSpawned] = true;
    return 1;
}

public OnPlayerDeath(playerid, killerid, WEAPON:reason) {
	PlayerData[playerid][pHealth] = 100.0;
	PlayerData[playerid][pArmour] = 0.0;
	return 1;
}

public OnPlayerRequestSpawn(playerid) {
	if (!PlayerData[playerid][pLogin] || !PlayerData[playerid][pSpawned])
        return 0;
    return 1;
}

public OnPlayerText(playerid, text[]) {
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

public OnPlayerClickMap(playerid, Float:fX, Float:fY, Float:fZ) {
	if(!PlayerData[playerid][pLogin]) return 0;
	if(!IsPlayerAdmin(playerid) && PlayerData[playerid][pAdmin] < ADMIN_MOD)
	    return PermissionError(playerid);
		
	if(IsPlayerInAnyVehicle(playerid) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER) {
		new vehicleid = GetPlayerVehicleID(playerid);
		SetVehiclePos(vehicleid, fX, fY, fZ + 1.0);
		LinkVehicleToInterior(vehicleid, 0);
		SetVehicleVirtualWorld(vehicleid, 0);
	} else {
		SetPlayerPosFindZ(playerid, fX, fY, fZ);
	}
	SetPlayerInterior(playerid, 0);
	SetPlayerVirtualWorld(playerid, 0);
	PlayerData[playerid][pInterior] = 0;
	PlayerData[playerid][pVirtualWorld] = 0;
	SendClientMessage(playerid, COLOR_YELLOW, "Berhasil berpindah ke lokasi waypoint.");
	return 1;
}

public OnPlayerCommandReceived(playerid, cmd[], params[], flags) {
	if(!IsPlayerConnected(playerid) || IsPlayerNPC(playerid))
		return 0;
	if(!PlayerData[playerid][pLogin] || !PlayerData[playerid][pSpawned]) {
		Error(playerid, "Kamu harus login dan spawn terlebih dahulu.");
		return 0;
	}
	if(flags > 0 && PlayerData[playerid][pAdmin] < flags) {
		PermissionError(playerid);
		return 0;
	}
	return 1;
}

public OnPlayerKeyStateChange(playerid, KEY:newkeys, KEY:oldkeys) {
	if(!PlayerData[playerid][pLogin] || !PlayerData[playerid][pSpawned])
	    return 1;
	new PLAYER_STATE:state1 = GetPlayerState(playerid);
	if(state1 == PLAYER_STATE_ONFOOT) {
		if((newkeys & KEY_SECONDARY_ATTACK) && !(oldkeys & KEY_SECONDARY_ATTACK)) {
			HandleDoorTransition(playerid);
		}
	} else if(state1 == PLAYER_STATE_DRIVER) {
		if((newkeys & KEY_CROUCH) && !(oldkeys & KEY_CROUCH)) {
			HandleDoorTransition(playerid);
		}
	}
	return 1;
}

public OnQueryError(errorid, const error[], const callback[], const query[], MySQL:handle)
{
  printf("[MySQL] %s (Public-Function: %s) (#%d)", error, callback, errorid);
  return 1;
}