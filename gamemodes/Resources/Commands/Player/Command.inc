CMD:stats(playerid, params[]) {
	new stats[512];
	format(stats, sizeof(stats), "ID: %d\nName: %s\nMoney: %d\nLevel: %d\nSkin: %d\nInterior: %d\nVW: %d",
	    playerid, PlayerData[playerid][pUsername], PlayerData[playerid][pMoney], PlayerData[playerid][pLevel], PlayerData[playerid][pSkin], GetPlayerInterior(playerid), GetPlayerVirtualWorld(playerid));
	Dialog_Show(playerid, DialogStats, DIALOG_STYLE_MSGBOX, "Stats", stats, "Tutup", "");
	return 1;
}

CMD:me(playerid, params[]) {
	if(isnull(params))
	    return Usage(playerid, "/me [aksi]");
	
	if(strlen(params) > 64) {
		SendNearbyMessage(playerid, 20.0, COLOR_PURPLE, "* %s %.64s ..", ReturnName(playerid), params);
		SendNearbyMessage(playerid, 20.0, COLOR_PURPLE, ".. %s", params[64]);
	} else {
		SendNearbyMessage(playerid, 20.0, COLOR_PURPLE, "* %s %s", ReturnName(playerid), params);
	}
	printf("[ME] %s(%d) : %s", PlayerData[playerid][pUsername], playerid, params);
	return 1;
}

CMD:do(playerid, params[]) {
	if(isnull(params))
	    return Usage(playerid, "/do [deskripsi]");
	
	if(strlen(params) > 64) {
		SendNearbyMessage(playerid, 20.0, COLOR_PURPLE, "* %.64s ..", params);
		SendNearbyMessage(playerid, 20.0, COLOR_PURPLE, ".. %s (( %s ))", params[64], ReturnName(playerid));
	} else {
		SendNearbyMessage(playerid, 20.0, COLOR_PURPLE, "* %s (( %s ))", params, ReturnName(playerid));
	}
	printf("[DO] %s(%d) : %s", PlayerData[playerid][pUsername], playerid, params);
	return 1;
}

alias:l("low")
CMD:l(playerid, params[]) {
	if(isnull(params))
	    return Usage(playerid, "/l(ow) [teks berbisik]");
	
	if(IsPlayerInAnyVehicle(playerid)) {
		foreach(new i : Player) {
			if(IsPlayerInAnyVehicle(i) && GetPlayerVehicleID(i) == GetPlayerVehicleID(playerid)) {
				if(strlen(params) > 64) {
					SendClientMessageEx(i, COLOR_WHITE, "[car] %s says: %.64s ..", ReturnName(playerid), params);
					SendClientMessageEx(i, COLOR_WHITE, "...%s", params[64]);
				} else {
					SendClientMessageEx(i, COLOR_WHITE, "[car] %s says: %s", ReturnName(playerid), params);
				}
			}
		}
		printf("[CAR] %s(%d) : %s", PlayerData[playerid][pUsername], playerid, params);
	} else {
		if(strlen(params) > 64) {
			SendNearbyMessage(playerid, 5.0, COLOR_WHITE, "[low] %s says: %.64s ..", ReturnName(playerid), params);
			SendNearbyMessage(playerid, 5.0, COLOR_WHITE, "...%s", params[64]);
		} else {
			SendNearbyMessage(playerid, 5.0, COLOR_WHITE, "[low] %s says: %s", ReturnName(playerid), params);
		}
		printf("[LOW] %s(%d) : %s", PlayerData[playerid][pUsername], playerid, params);
	}
	return 1;
}

alias:s("shout")
CMD:s(playerid, params[]) {
	if(isnull(params))
	    return Usage(playerid, "/s(hout) [teks teriak]");
	
	if(strlen(params) > 64) {
		SendNearbyMessage(playerid, 35.0, COLOR_WHITE, "%s shouts: %.64s ..", ReturnName(playerid), params);
		SendNearbyMessage(playerid, 35.0, COLOR_WHITE, "...%s!", params[64]);
	} else {
		SendNearbyMessage(playerid, 35.0, COLOR_WHITE, "%s shouts: %s!", ReturnName(playerid), params);
	}
	new teriak[128];
	format(teriak, sizeof(teriak), "%s!", params);
	SetPlayerChatBubble(playerid, teriak, COLOR_WHITE, 25.0, 5000);
	printf("[SHOUTS] %s(%d): %s!", PlayerData[playerid][pUsername], playerid, params);
	return 1;
}

alias:b("ooc")
CMD:b(playerid, params[]) {
	if(isnull(params))
	    return Usage(playerid, "/b [local OOC]");
	
	if(strlen(params) > 64) {
		SendNearbyMessage(playerid, 20.0, COLOR_WHITE, "%s:"WHITE_E" (( %.64s ..", ReturnName(playerid), params);
		SendNearbyMessage(playerid, 20.0, COLOR_WHITE, ".. %s ))", params[64]);
	} else {
		SendNearbyMessage(playerid, 20.0, COLOR_WHITE, "%s:"WHITE_E" (( %s ))", ReturnName(playerid), params);
	}
	printf("[OOC] %s(%d) : %s", PlayerData[playerid][pUsername], playerid, params);
	return 1;
}