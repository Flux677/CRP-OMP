// ============================================================================
// Command Admin
// ============================================================================

CMD:aduty(playerid, params[]) {
	if(!PlayerData[playerid][pLogin]) return 0;
	if(!IsPlayerAdmin(playerid) && PlayerData[playerid][pAdmin] < ADMIN_HELPER)
	    return PermissionError(playerid);
	
	PlayerData[playerid][pAdminDuty] = !PlayerData[playerid][pAdminDuty];
	if(PlayerData[playerid][pAdminDuty]) {
		SetPlayerColor(playerid, COLOR_RED);
		SendStaffMessage(COLOR_YELLOW, "%s %s (%d) Sekarang sedang On-Duty.", GetAdminRankName(playerid), ReturnName(playerid), playerid);
	} else {
		SetPlayerColor(playerid, COLOR_WHITE);
		SendStaffMessage(COLOR_YELLOW, "%s %s (%d) Sekarang Off-Duty.", GetAdminRankName(playerid), ReturnName(playerid), playerid);
	}
	return 1;
}

CMD:a(playerid, params[]) {
	if(!PlayerData[playerid][pLogin]) return 0;
	if(!IsPlayerAdmin(playerid) && PlayerData[playerid][pAdmin] < ADMIN_HELPER)
	    return PermissionError(playerid);
	
	if(isnull(params))
	    return Usage(playerid, "/a [pesan]");
		
	if(strlen(params) > 64) {
		SendStaffMessage(COLOR_YELLOW, "%s %s (%d): "WHITE_E"%.64s ..", GetAdminRankName(playerid), ReturnName(playerid), playerid, params);
		SendStaffMessage(COLOR_YELLOW, ".. "WHITE_E"%s", params[64]);
	} else {
		SendStaffMessage(COLOR_YELLOW, "%s %s (%d): "WHITE_E"%s", GetAdminRankName(playerid), ReturnName(playerid), playerid, params);
	}
	return 1;
}

CMD:setadmin(playerid, params[]) {
	if(!PlayerData[playerid][pLogin]) return 0;
	if(!IsPlayerAdmin(playerid) && PlayerData[playerid][pAdmin] < ADMIN_HEAD)
	    return PermissionError(playerid);
	
	new targetid, level;
	if(sscanf(params, "ud", targetid, level))
	    return Usage(playerid, "/setadmin [player/nama] [level 0-5]");
		
	if (!IsPlayerConnected(targetid) || !PlayerData[targetid][pLogin])
        return Error(playerid, "Pemain tersebut tidak online atau belum login.");
		
	if(!PlayerData[playerid][pSpawned] || !PlayerData[targetid][pSpawned]) 
		return Error(playerid, "Player/Target sedang tidak spawn!");
		
    if (level < NONE_ADMIN || level > MAX_ADMIN_LEVEL)
	    return Error(playerid, "Level admin tidak valid (0 - 5).");
	
	PlayerData[targetid][pAdmin] = level;
	if(level == NONE_ADMIN) {
		PlayerData[targetid][pAdminDuty] = false;
		SetPlayerColor(targetid, COLOR_WHITE);
	}
	
    SendClientMessageEx(targetid, COLOR_YELLOW, "Admin %s telah mengatur level admin kamu menjadi %s (%d).", ReturnName(playerid), GetAdminRankName(targetid), level);
    SendAdminMessage(COLOR_YELLOW, "%s mengatur level admin %s (%d) menjadi %s (%d).", ReturnName(playerid), ReturnName(targetid), targetid, GetAdminRankName(targetid), level);
    SavePlayerData(targetid);
	return 1;
}

CMD:goto(playerid, params[]) {
	if(!PlayerData[playerid][pLogin]) return 0;
	if(!IsPlayerAdmin(playerid) && PlayerData[playerid][pAdmin] < ADMIN_MOD)
	    return PermissionError(playerid);
	
	new targetid;
	if(sscanf(params, "u", targetid))
	    return Usage(playerid, "/goto [player/nama]");
		
	if (!IsPlayerConnected(targetid) || !PlayerData[targetid][pLogin])
        return Error(playerid, "Pemain tersebut tidak online atau belum login.");
		
	if(!PlayerData[playerid][pSpawned] || !PlayerData[targetid][pSpawned])
		return Error(playerid, "Player/Target sedang tidak spawn!");
		
	if(targetid == playerid)
	    return Error(playerid, "Tidak bisa berpindah ke diri sendiri.");
		
	new Float:x, Float:y, Float:z,
	    Interior = GetPlayerInterior(targetid),
		World = GetPlayerVirtualWorld(targetid);
	GetPlayerPos(targetid, x, y, z);
	if(IsPlayerInAnyVehicle(playerid) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER) {
	    new vehicleid = GetPlayerVehicleID(playerid);
	    SetVehiclePos(vehicleid, x + 2.0, y, z);
		LinkVehicleToInterior(vehicleid, Interior);
		SetVehicleVirtualWorld(vehicleid, World);
	} else {
		SetPlayerPos(playerid, x + 1.0, y, z);
	}
	SetPlayerInterior(playerid, Interior);
	SetPlayerVirtualWorld(playerid, World);
	SendClientMessageEx(playerid, COLOR_YELLOW, "Kamu telah teleport ke lokasi %s (%d).", ReturnName(targetid), targetid);
	return 1;
}

CMD:gethere(playerid, params[]) {
	if(!PlayerData[playerid][pLogin]) return 0;
	if(!IsPlayerAdmin(playerid) && PlayerData[playerid][pAdmin] < ADMIN_MOD)
	    return PermissionError(playerid);
	
	new targetid;
	if(sscanf(params, "u", targetid))
	    return Usage(playerid, "/gethere [player/nama]");
		
	if (!IsPlayerConnected(targetid) || !PlayerData[targetid][pLogin])
        return Error(playerid, "Pemain tersebut tidak online atau belum login.");
	
    if(!PlayerData[playerid][pSpawned] || !PlayerData[targetid][pSpawned])
		return Error(playerid, "Player/Target sedang tidak spawn!");
		
	if(targetid == playerid)
	    return Error(playerid, "Tidak bisa menarik diri sendiri.");
		
	new Float:x, Float:y, Float:z,
	    Interior = GetPlayerInterior(playerid),
		World = GetPlayerVirtualWorld(playerid);
	GetPlayerPos(playerid, x, y, z);
	if(IsPlayerInAnyVehicle(targetid) && GetPlayerState(targetid) == PLAYER_STATE_DRIVER) {
	    new vehicleid = GetPlayerVehicleID(targetid);
	    SetVehiclePos(vehicleid, x + 2.0, y, z);
		LinkVehicleToInterior(vehicleid, Interior);
		SetVehicleVirtualWorld(vehicleid, World);
	} else {
		SetPlayerPos(targetid, x + 1.0, y, z);
	}
	SetPlayerInterior(targetid, Interior);
	SetPlayerVirtualWorld(targetid, World);
	SendClientMessageEx(playerid, COLOR_YELLOW, "Kamu telah menarik %s (%d) ke lokasimu.", ReturnName(targetid), targetid);
	SendClientMessageEx(targetid, COLOR_YELLOW, "Admin %s telah memindahkanmu ke lokasinya.", ReturnName(playerid));
	return 1;
}

CMD:kick(playerid, params[]) {
	if(!PlayerData[playerid][pLogin]) return 0;
	if(!IsPlayerAdmin(playerid) && PlayerData[playerid][pAdmin] < ADMIN_MOD)
	    return PermissionError(playerid);
	
	new targetid, reason[128];
	if(sscanf(params, "us[128]", targetid, reason))
	    return Usage(playerid, "/kick [player/nama] [reason]");
		
	if (!IsPlayerConnected(targetid) || !PlayerData[targetid][pLogin])
        return Error(playerid, "Pemain tersebut tidak online atau belum login.");
		
	if(!PlayerData[playerid][pSpawned] || !PlayerData[targetid][pSpawned])
		return Error(playerid, "Player/Target sedang tidak spawn!");
		
	if(targetid == playerid)
	    return Error(playerid, "Tidak bisa menendang diri sendiri.");
	
	format(reason, sizeof(reason), "[ADMIN] %s telah di tendang oleh %s. Reason: %s", ReturnName(targetid), ReturnName(playerid), reason);
	SendClientMessageToAllEx(0xFF6347FF, reason);
	KickDelayed(playerid);
	return 1;
}