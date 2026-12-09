// ============================================================================
// Command Admin
// ============================================================================

flags:aduty(ADMIN_HELPER)
CMD:aduty(playerid, params[]) {
	if(!PlayerData[playerid][pLogin]) return 0;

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

flags:a(ADMIN_HELPER)
CMD:a(playerid, params[]) {
	if(!PlayerData[playerid][pLogin]) return 0;
	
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

flags:setadmin(ADMIN_HEAD)
CMD:setadmin(playerid, params[]) {
	if(!PlayerData[playerid][pLogin]) return 0;
	
	new targetid, level;
	if(sscanf(params, "ud", targetid, level))
	    return Usage(playerid, "/setadmin [player/nama] [level 0-5]");
		
	if(!IsPlayerConnected(targetid) || !PlayerData[targetid][pLogin])
        return Error(playerid, "Pemain tersebut tidak online atau belum login.");
		
	if(!PlayerData[playerid][pSpawned] || !PlayerData[targetid][pSpawned]) 
		return Error(playerid, "Player/Target sedang tidak spawn!");
		
    if(level < NONE_ADMIN || level > MAX_ADMIN_LEVEL)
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

flags:goto(ADMIN_MOD)
CMD:goto(playerid, params[]) {
	if(!PlayerData[playerid][pLogin]) return 0;
	
	new targetid;
	if(sscanf(params, "u", targetid))
	    return Usage(playerid, "/goto [player/nama]");
		
	if(!IsPlayerConnected(targetid) || !PlayerData[targetid][pLogin])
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
	PlayerData[playerid][pInterior] = Interior;
	PlayerData[playerid][pVirtualWorld] = World;
	SendClientMessageEx(playerid, COLOR_YELLOW, "Kamu telah teleport ke lokasi %s (%d).", ReturnName(targetid), targetid);
	return 1;
}

flags:gethere(ADMIN_MOD)
CMD:gethere(playerid, params[]) {
	if(!PlayerData[playerid][pLogin]) return 0;
	
	new targetid;
	if(sscanf(params, "u", targetid))
	    return Usage(playerid, "/gethere [player/nama]");
		
	if(!IsPlayerConnected(targetid) || !PlayerData[targetid][pLogin])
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
	PlayerData[targetid][pInterior] = Interior;
	PlayerData[targetid][pVirtualWorld] = World;
	SendClientMessageEx(playerid, COLOR_YELLOW, "Kamu telah menarik %s (%d) ke lokasimu.", ReturnName(targetid), targetid);
	SendClientMessageEx(targetid, COLOR_YELLOW, "Admin %s telah memindahkanmu ke lokasinya.", ReturnName(playerid));
	return 1;
}

flags:kick(ADMIN_MOD)
CMD:kick(playerid, params[]) {
	if(!PlayerData[playerid][pLogin]) return 0;
	
	new targetid, reason[128];
	if(sscanf(params, "us[128]", targetid, reason))
	    return Usage(playerid, "/kick [player/nama] [reason]");
		
	if(!IsPlayerConnected(targetid) || !PlayerData[targetid][pLogin])
        return Error(playerid, "Pemain tersebut tidak online atau belum login.");
		
	if(!PlayerData[playerid][pSpawned] || !PlayerData[targetid][pSpawned])
		return Error(playerid, "Player/Target sedang tidak spawn!");
		
	if(targetid == playerid)
	    return Error(playerid, "Tidak bisa menendang diri sendiri.");
	
	new msg[144];
    format(msg, sizeof(msg), "[ADMIN] %s telah ditendang oleh %s. Reason: %s", ReturnName(targetid), ReturnName(playerid), reason);
    SendClientMessageToAll(0xFF6347FF, msg);
    KickPlayerDelayed(targetid);
	return 1;
}

flags:setmoney(ADMIN_HEAD)
CMD:setmoney(playerid, params[]) {
	new targetid = INVALID_PLAYER_ID, amount;
	if(isnull(params) || sscanf(params, "ud", targetid, amount))
	    return Usage(playerid, "/setmoney [playerid/name] [jumlah]");
		
	if(!CheckTarget(playerid, targetid, 0.0, true))
	    return 1;
	
	ResetPlayerMoneyEx(targetid);
	GivePlayerMoneyEx(targetid, amount);
	Servers(playerid, "Kamu telah mengset uang %s(%d) menjadi %s!", PlayerData[targetid][pUsername], targetid, FormatMoney(amount));
	Servers(targetid, "Admin %s telah mengset uang anda menjadi %s!",PlayerData[playerid][pUsername], FormatMoney(amount));
	return 1;
}

flags:givemoney(ADMIN_SENIOR)
CMD:givemoney(playerid, params[]) {
	new targetid = INVALID_PLAYER_ID, amount;
	if(isnull(params) || sscanf(params, "ud", targetid, amount))
	    return Usage(playerid, "/givemoney [playerid/name] [jumlah]");
	
	if(!CheckTarget(playerid, targetid, 0.0, true))
	    return 1;
	if(amount == 0)
	    return Error(playerid, "Jumlah tidak boleh nol.");
	if(amount < -1000000 || amount > 1000000)
        return Error(playerid, "Jumlah uang harus antara -$1,000,000 hingga $1,000,000.");
	if(amount > 0) {
		if(PlayerData[playerid][pAdmin] < ADMIN_HEAD)
		    return Error(playerid, "Pangkatmun hanya memperbolehkan mengambil uang(Gunakan /givemoney [playerid] [-jumlah])");
		GivePlayerMoneyEx(targetid, amount);
        SendClientMessageEx(playerid, COLOR_GREEN, "Kamu telah memberikan uang sejumlah %s kepada %s.", FormatMoney(amount), ReturnName(targetid));
        if(targetid != playerid)
        {
            SendClientMessageEx(targetid, COLOR_GREEN, "%s %s telah memberikan uang sejumlah %s kepada kamu.", GetAdminRankName(playerid), ReturnName(playerid), FormatMoney(amount));
        }
        printf("[ADMIN-GIVEMONEY] %s (%d) memberikan %s kepada %s (%d).", ReturnName(playerid), playerid, FormatMoney(amount), ReturnName(targetid), targetid);
    } else {
		new absAmount = -amount;
        if(!HasPlayerMoney(targetid, absAmount))
            return Error(playerid, "Uang tunai target tidak mencukupi untuk dikurangi.");
			
		TakePlayerMoneyEx(targetid, absAmount);
        SendClientMessageEx(playerid, COLOR_YELLOW, "Kamu telah mengurangi uang sejumlah %s dari %s.", FormatMoney(absAmount), ReturnName(targetid));
        if(targetid != playerid) {
            SendClientMessageEx(targetid, COLOR_YELLOW, "%s %s telah mengurangi uang sejumlah %s dari kamu.", GetAdminRankName(playerid), ReturnName(playerid), FormatMoney(absAmount));
        }
        printf("[ADMIN-TAKEMONEY] %s (%d) mengurangi %s dari %s (%d).", ReturnName(playerid), playerid, FormatMoney(absAmount), ReturnName(targetid), targetid);
    }
	return 1;
}

flags:veh(ADMIN_HELPER)
CMD:veh(playerid, params[]) {
	new modelid, color1, color2;
	if(isnull(params) || sscanf(params, "k<vehicle>I(1)I(1)", modelid, color1, color2))
		return Usage(playerid, "/veh [id/nama kendaraan] <warna 1> <warna 2>");

	if(modelid < 400 || modelid > 611)
		return Error(playerid, "Model kendaraan tidak valid (400 - 611 atau nama kendaraan).");

	new Float:pos[4],
		interior = GetPlayerInterior(playerid),
		vw = GetPlayerVirtualWorld(playerid);

	GetPlayerPos(playerid, pos[0], pos[1], pos[2]);
	GetPlayerFacingAngle(playerid, pos[3]);

	new vehicleid = CreateVehicle(modelid, pos[0], pos[1], pos[2], pos[3], color1, color2, -1);
	LinkVehicleToInterior(vehicleid, interior);
	SetVehicleVirtualWorld(vehicleid, vw);

	PutPlayerInVehicle(playerid, vehicleid, 0);
	SetVehicleParamsEx(vehicleid, 1, 0, 0, 0, 0, 0, 0);

	AdminCMD(playerid, "Kamu memunculkan %s (ID: %d | Warna: %d, %d).", GetVehicleModelName(modelid), vehicleid, color1, color2);
	return 1;
}

flags:destroyveh(ADMIN_HELPER)
CMD:destroyveh(playerid, params[]) {
	if(!PlayerData[playerid][pLogin]) return 0;
	new vehicleid;
	if(!isnull(params)) {
		if(sscanf(params, "d", vehicleid))
			return Usage(playerid, "/destroyveh <vehicleid (opsional, kosongkan untuk hapus semua)>");

		if(vehicleid < 1 || vehicleid >= MAX_VEHICLES || !IsValidVehicle(vehicleid))
			return Error(playerid, "ID kendaraan tidak valid atau sudah tidak ada.");

		DestroyVehicle(vehicleid);
		AdminCMD(playerid, "Kamu telah menghancurkan kendaraan ID %d.", vehicleid);
		return 1;
	}

	new count = 0;
	for(new i = 1; i < MAX_VEHICLES; i++) {
		if(IsValidVehicle(i)) {
			DestroyVehicle(i);
			count++;
		}
	}

	if(count == 0)
		return Error(playerid, "Tidak ada kendaraan aktif di server saat ini.");
	SendStaffMessage(COLOR_RED, "%s (%d) telah menghancurkan semua kendaraan (%d unit).", ReturnName(playerid), playerid, count);
	return 1;
}


//DOOR 
flags:createdoor(ADMIN_SENIOR)
CMD:createdoor(playerid, params[]) {
	new name[49];
	if(sscanf(params, "s[49]", name))
	    return Usage(playerid, "/createdoor [Name]");
		
	new doorid = Iter_Free(Doors);
	if(doorid == -1)
	    return Error(playerid, "Kapasitas maksimal pintu sudah penuh");

	GetPlayerPos(playerid, DoorData[doorid][dExtPos][0], DoorData[doorid][dExtPos][1], DoorData[doorid][dExtPos][2]);
	GetPlayerFacingAngle(playerid, DoorData[doorid][dExtPos][3]);
	DoorData[doorid][dExtInterior] = GetPlayerInterior(playerid);
	DoorData[doorid][dExtVW] = GetPlayerVirtualWorld(playerid);
	
	format(DoorData[doorid][dName], 49, "%s", name);
	DoorData[doorid][dSubLabel][0] = EOS;
	format(DoorData[doorid][dColour], 10, "F1C40F");
	DoorData[doorid][dPickupModel] = 19135;
	DoorData[doorid][dLockedPickupModel] = 0;
	DoorData[doorid][dMapIcon] = 0;
	DoorData[doorid][dShowStatus] = 1;
	DoorData[doorid][dLocked] = 0;
	DoorData[doorid][dType] = DOOR_TYPE_PUBLIC;
	DoorData[doorid][dFactionID] = 0;
	DoorData[doorid][dAdminLevel] = 0;
	DoorData[doorid][dAllowVehicle] = 0;
	
	DoorData[doorid][dIntPos][0] = 0.0;
	DoorData[doorid][dIntPos][1] = 0.0;
	DoorData[doorid][dIntPos][2] = 0.0;
	DoorData[doorid][dIntPos][3] = 0.0;
	DoorData[doorid][dIntInterior] = 0;
	DoorData[doorid][dIntVW] = 0;
	
	new query[512];
	mysql_format(c_SQL, query, sizeof(query),
		"INSERT INTO `doors` (name, sub_label, color, pickup_model, locked_pickupmodel, map_icon, show_status, locked, type, faction_id, admin_level, allow_vehicle, ext_x, ext_y, ext_z, ext_a, ext_vw, ext_int) VALUES ('%e', '%e', '%e', '%d', '%d', 0, 1, 0, 0, 0, 0, 0, '%.4f', '%.4f', '%.4f', '%.4f', '%d', '%d')",
		DoorData[doorid][dName], DoorData[doorid][dSubLabel], DoorData[doorid][dColour], DoorData[doorid][dPickupModel], DoorData[doorid][dLockedPickupModel],
		DoorData[doorid][dExtPos][0], DoorData[doorid][dExtPos][1], DoorData[doorid][dExtPos][2], DoorData[doorid][dExtPos][3],
		DoorData[doorid][dExtVW], DoorData[doorid][dExtInterior]
	);
	mysql_tquery(c_SQL, query, "OnDoorCreated", "dd", playerid, doorid);
	return 1;
}


flags:editdoor(ADMIN_SENIOR)
CMD:editdoor(playerid, params[]) {
	new doorid = -1;
	if(isnull(params)) {
		new bool:is_exit;
		doorid = GetNearestDoor(playerid, is_exit, 3.0);
		if(doorid == -1)
		    return Error(playerid, "Tidak ada pintu didekatmu. Gunakan /editdoor [doorid]");
	} else {
		if(sscanf(params, "d", doorid))
		    return Usage(playerid, "/editdoor [doorid]"); //tanpa pakai doorid aja bisa kok.
		
		if(!Iter_Contains(Doors, doorid))
		    return Error(playerid, "ID pintu tidak ditemukan");
	}
	PlayerData[playerid][pEditingDoor] = doorid;
	ShowDoorEditMenu(playerid, doorid);
	return 1;
}

flags:deletedoor(ADMIN_SENIOR)
CMD:deletedoor(playerid, params[]) {
	new doorid;
	if(sscanf(params, "d", doorid))
	    return Usage(playerid, "/deletedoor [doorid]");
	if(!Iter_Contains(Doors, doorid))
	    return Error(playerid, "ID pintu tidak ditemukan");
		
	DestroyDoorVisual(doorid);
	new query[96];
	mysql_format(c_SQL, query, sizeof(query), "DELETE FROM `doors` WHERE `id` = '%d' LIMIT 1", DoorData[doorid][dID]);
	mysql_tquery(c_SQL, query);
	Iter_Remove(Doors, doorid);
	foreach(new i : Player) {
		if(PlayerData[i][pEditingDoor] == doorid) {
			PlayerData[i][pEditingDoor] = -1;
			Dialog_Close(i);
			Error(i, "Pintu yang sedang kamu edit/rubah telah di hapus oleh admin lain");
		}
	}
	AdminCMD(playerid, "Pintu '%s' (ID : %d) berhasil dihapus.", DoorData[doorid][dName], doorid);
	//Hapus memori lama
	DoorData[doorid][dID] = 0;
	DoorData[doorid][dName] = EOS;
	DoorData[doorid][dSubLabel] = EOS;
	DoorData[doorid][dIntPos][0] = 0.0;
	DoorData[doorid][dIntPos][1] = 0.0;
	DoorData[doorid][dIntPos][2] = 0.0;
	DoorData[doorid][dIntPos][3] = 0.0;
    return 1;
}