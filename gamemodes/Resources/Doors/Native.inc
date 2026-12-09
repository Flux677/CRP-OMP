#define DOOR_LOCKED_PICKUP (19134) //Pickup kondisi pintu terkunci
stock DestroyDoorVisual(doorid) {
	if(IsValidDynamicPickup(DoorData[doorid][dExtPickup])) {
		DestroyDynamicPickup(DoorData[doorid][dExtPickup]);
		DoorData[doorid][dExtPickup] = STREAMER_TAG_PICKUP:INVALID_STREAMER_ID;
	}
	if(IsValidDynamicPickup(DoorData[doorid][dIntPickup])) {
		DestroyDynamicPickup(DoorData[doorid][dIntPickup]);
		DoorData[doorid][dIntPickup] = STREAMER_TAG_PICKUP:INVALID_STREAMER_ID;
	}
	if(IsValidDynamic3DTextLabel(DoorData[doorid][dExtLabel])) {
		DestroyDynamic3DTextLabel(DoorData[doorid][dExtLabel]);
		DoorData[doorid][dExtLabel] = STREAMER_TAG_3D_TEXT_LABEL:INVALID_STREAMER_ID;
	}
	if(IsValidDynamic3DTextLabel(DoorData[doorid][dIntLabel])) {
		DestroyDynamic3DTextLabel(DoorData[doorid][dIntLabel]);
		DoorData[doorid][dIntLabel] = STREAMER_TAG_3D_TEXT_LABEL:INVALID_STREAMER_ID;
	}
	if(IsValidDynamicMapIcon(DoorData[doorid][dExtMapIcon])) {
		DestroyDynamicMapIcon(DoorData[doorid][dExtMapIcon]);
		DoorData[doorid][dExtMapIcon] = STREAMER_TAG_MAP_ICON:INVALID_STREAMER_ID;
	}
	return 1;
}

stock RefreshDoorVisual(doorid) {
	if(doorid < 0 || doorid >= MAX_DOORS) return 0;
	DestroyDoorVisual(doorid);
	new bool:is_locked = (DoorData[doorid][dLocked] != 0);
	new active_pickup = DoorData[doorid][dPickupModel];
	if(is_locked) {
		active_pickup = (DoorData[doorid][dLockedPickupModel] > 0) ? DoorData[doorid][dLockedPickupModel] : DOOR_LOCKED_PICKUP;
	}
	new ext_label[280], temp_str[96];
	format(ext_label, sizeof(ext_label), "{%s}[ID: %d] %s", DoorData[doorid][dColour], doorid, DoorData[doorid][dName]);
	if(DoorData[doorid][dSubLabel][0] != '\0') {
		format(temp_str, sizeof(temp_str), "\n"WHITEP_E"%s", DoorData[doorid][dSubLabel]);
		strcat(ext_label, temp_str);
	}
	if(DoorData[doorid][dShowStatus]) {
		strcat(ext_label, is_locked ? ("\n"RED_E"[ TERKUNCI ]") : ("\n"GREEN_E"[ TERBUKA ]"));
	}
	if(is_locked) {
		strcat(ext_label, "\n"LIME_E"Pintu terkunci rapat");
	}
	else {
		strcat(ext_label, DoorData[doorid][dAllowVehicle]
			? ("\n"WHITE_E"Tekan "YELLOW_E"[F] "WHITE_E"atau "YELLOW_E"[H] Klakson "WHITE_E"untuk masuk")
			: ("\n"WHITE_E"Tekan "YELLOW_E"[F] "WHITE_E"untuk masuk"));
	}
	DoorData[doorid][dExtLabel] = CreateDynamic3DTextLabel(
		ext_label, -1,
		DoorData[doorid][dExtPos][0], DoorData[doorid][dExtPos][1], DoorData[doorid][dExtPos][2],
		15.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1,
		DoorData[doorid][dExtVW], DoorData[doorid][dExtInterior]
	);
	if(DoorData[doorid][dPickupModel] > 0) {
		DoorData[doorid][dExtPickup] = CreateDynamicPickup(
			active_pickup, 1,
			DoorData[doorid][dExtPos][0], DoorData[doorid][dExtPos][1], DoorData[doorid][dExtPos][2],
			DoorData[doorid][dExtVW], DoorData[doorid][dExtInterior]
		);
	}
	if(DoorData[doorid][dMapIcon] > 0) {
		new active_icon = DoorData[doorid][dMapIcon];
		if(is_locked && active_icon == 31) active_icon = 32;

		DoorData[doorid][dExtMapIcon] = CreateDynamicMapIcon(
			DoorData[doorid][dExtPos][0], DoorData[doorid][dExtPos][1], DoorData[doorid][dExtPos][2],
			active_icon, 0,
			DoorData[doorid][dExtVW], DoorData[doorid][dExtInterior],
			-1, 250.0, MAPICON_LOCAL
		);
	}
	if(floatabs(DoorData[doorid][dIntPos][0]) > 1.0 || floatabs(DoorData[doorid][dIntPos][1]) > 1.0) {
		new int_label[192];
		if(is_locked) {
			format(int_label, sizeof(int_label), "{%s}[EXIT] %s\n"RED_E"[ TERKUNCI ]\n"LIME_E"Pintu terkunci dari dalam/luar",
				DoorData[doorid][dColour], DoorData[doorid][dName]);
		} else {
			format(int_label, sizeof(int_label), "{%s}[EXIT] %s\n"WHITE_E"Tekan %s "WHITE_E"untuk keluar",
				DoorData[doorid][dColour], DoorData[doorid][dName],
				DoorData[doorid][dAllowVehicle] ? (YELLOW_E"[F] / [H] Klakson") : (YELLOW_E"[F]"));
		}

		DoorData[doorid][dIntLabel] = CreateDynamic3DTextLabel(
			int_label, -1,
			DoorData[doorid][dIntPos][0], DoorData[doorid][dIntPos][1], DoorData[doorid][dIntPos][2],
			15.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1,
			DoorData[doorid][dIntVW], DoorData[doorid][dIntInterior]
		);

		if(DoorData[doorid][dPickupModel] > 0) {
			DoorData[doorid][dIntPickup] = CreateDynamicPickup(
				active_pickup, 1,
				DoorData[doorid][dIntPos][0], DoorData[doorid][dIntPos][1], DoorData[doorid][dIntPos][2],
				DoorData[doorid][dIntVW], DoorData[doorid][dIntInterior]
			);
		}
	}
	return 1;
}

stock LoadDoors() {
	mysql_tquery(c_SQL, "SELECT * FROM `doors` ORDER BY  `id` ASC", "OnDoorsLoaded");
	return 1;
}

Function:OnDoorsLoaded() {
	new rows = cache_num_rows();
	if(rows) {
		for(new i = 0; i < rows && i < MAX_DOORS; i++) {
			cache_get_value_name_int(i, "id", DoorData[i][dID]);
			cache_get_value_name(i, "name", DoorData[i][dName], 49);
			cache_get_value_name(i, "sub_label", DoorData[i][dSubLabel], 65);
			cache_get_value_name(i, "color", DoorData[i][dColour], 10);
			cache_get_value_name_int(i, "pickup_model", DoorData[i][dPickupModel]);
			cache_get_value_name_int(i, "locked_pickupmodel", DoorData[i][dLockedPickupModel]);
			cache_get_value_name_int(i, "map_icon", DoorData[i][dMapIcon]);
			cache_get_value_name_int(i, "show_status", DoorData[i][dShowStatus]);
			cache_get_value_name_int(i, "locked", DoorData[i][dLocked]);
			cache_get_value_name_int(i, "type", DoorData[i][dType]);
			cache_get_value_name_int(i, "faction_id", DoorData[i][dFactionID]);
			cache_get_value_name_int(i, "admin_level", DoorData[i][dAdminLevel]);
			cache_get_value_name_int(i, "allow_vehicle", DoorData[i][dAllowVehicle]);
			cache_get_value_name_float(i, "ext_x", DoorData[i][dExtPos][0]);
			cache_get_value_name_float(i, "ext_y", DoorData[i][dExtPos][1]);
			cache_get_value_name_float(i, "ext_z", DoorData[i][dExtPos][2]);
			cache_get_value_name_float(i, "ext_a", DoorData[i][dExtPos][3]);
			cache_get_value_name_int(i, "ext_vw", DoorData[i][dExtVW]);
			cache_get_value_name_int(i, "ext_int", DoorData[i][dExtInterior]);
			cache_get_value_name_float(i, "int_x", DoorData[i][dIntPos][0]);
			cache_get_value_name_float(i, "int_y", DoorData[i][dIntPos][1]);
			cache_get_value_name_float(i, "int_z", DoorData[i][dIntPos][2]);
			cache_get_value_name_float(i, "int_a", DoorData[i][dIntPos][3]);
			cache_get_value_name_int(i, "int_vw", DoorData[i][dIntVW]);
			cache_get_value_name_int(i, "int_int", DoorData[i][dIntInterior]);
			DoorData[i][dExtPickup]  = STREAMER_TAG_PICKUP:INVALID_STREAMER_ID;
			DoorData[i][dIntPickup]  = STREAMER_TAG_PICKUP:INVALID_STREAMER_ID;
			DoorData[i][dExtLabel]   = STREAMER_TAG_3D_TEXT_LABEL:INVALID_STREAMER_ID;
			DoorData[i][dIntLabel]   = STREAMER_TAG_3D_TEXT_LABEL:INVALID_STREAMER_ID;
			DoorData[i][dExtMapIcon] = STREAMER_TAG_MAP_ICON:INVALID_STREAMER_ID;

			Iter_Add(Doors, i);
			RefreshDoorVisual(i);
		}
		printf("[Doors]: %d Loaded.", rows);
	}
	return 1;
}

Function:OnDoorCreated(playerid, doorid) {
	DoorData[doorid][dID] = cache_insert_id();
	Iter_Add(Doors, doorid);
	RefreshDoorVisual(doorid);
	AdminCMD(playerid, "Pintu '%s' (ID: %d) berhasil dibuat. Gunakan /editdoor untuk mengatur interior.", DoorData[doorid][dName], doorid);
	return 1;
}

stock SaveDoorData(doorid) {
	if(!Iter_Contains(Doors, doorid)) return 0;
	RefreshDoorVisual(doorid);
	new query[768];
	mysql_format(c_SQL, query, sizeof(query), "UPDATE `doors` SET name='%e', sub_label='%e', color='%e', pickup_model='%d', locked_pickupmodel='%d', map_icon='%d', show_status='%d', locked='%d', type='%d', faction_id='%d', admin_level='%d', allow_vehicle='%d', ext_x='%f', ext_y='%f', ext_z='%f', ext_a='%f', ext_vw='%d', ext_int='%d', int_x='%f', int_y='%f', int_z='%f', int_a='%f', int_vw='%d', int_int='%d' WHERE id=%d",
	DoorData[doorid][dName], DoorData[doorid][dSubLabel], DoorData[doorid][dColour], DoorData[doorid][dPickupModel], DoorData[doorid][dLockedPickupModel], DoorData[doorid][dMapIcon], DoorData[doorid][dShowStatus], DoorData[doorid][dLocked], DoorData[doorid][dType], DoorData[doorid][dFactionID], DoorData[doorid][dAdminLevel], DoorData[doorid][dAllowVehicle],
	DoorData[doorid][dExtPos][0], DoorData[doorid][dExtPos][1], DoorData[doorid][dExtPos][2], DoorData[doorid][dExtPos][3], DoorData[doorid][dExtVW], DoorData[doorid][dExtInterior], DoorData[doorid][dIntPos][0], DoorData[doorid][dIntPos][1], DoorData[doorid][dIntPos][2], DoorData[doorid][dIntPos][3], DoorData[doorid][dIntVW], DoorData[doorid][dIntInterior], DoorData[doorid][dID]);
	mysql_tquery(c_SQL, query);
	return 1;
}

stock GetNearestDoor(playerid, &bool:is_exit, Float:range = 2.5) {
	new interior = GetPlayerInterior(playerid),
			vw = GetPlayerVirtualWorld(playerid);
	foreach(new i : Doors) {
		if(interior == DoorData[i][dExtInterior] && vw == DoorData[i][dExtVW]) {
			if(IsPlayerInRangeOfPoint(playerid, range, DoorData[i][dExtPos][0], DoorData[i][dExtPos][1], DoorData[i][dExtPos][2])) {
				is_exit = false;
				return i;
			}
		}
	    if(floatabs(DoorData[i][dIntPos][0]) > 1.0 || floatabs(DoorData[i][dIntPos][1]) > 1.0) {
			if(interior == DoorData[i][dIntInterior] && vw == DoorData[i][dIntVW]) {
				if(IsPlayerInRangeOfPoint(playerid, range, DoorData[i][dIntPos][0], DoorData[i][dIntPos][1], DoorData[i][dIntPos][2])) {
					is_exit = true;
					return i;
				}
			}
		}
	}
	return -1;
}

stock HandleDoorTransition(playerid) {
	if(gettime() - PlayerData[playerid][pDoorCooldown] < 2)
		return 0;

	new PLAYER_STATE:state1 = GetPlayerState(playerid);
	if(state1 != PLAYER_STATE_ONFOOT && state1 != PLAYER_STATE_DRIVER)
		return 0;

	new
		bool:is_exit = false,
		bool:in_vehicle = (state1 == PLAYER_STATE_DRIVER),
		doorid = GetNearestDoor(playerid, is_exit, in_vehicle ? 4.0 : 2.5);

	if(doorid == -1)
		return 0;
	if(in_vehicle && !DoorData[doorid][dAllowVehicle]) {
		Error(playerid, "Kendaraan tidak bisa masuk di pintu ini.");
		return 1;
	}
	if(DoorData[doorid][dLocked]) {
		PlayerPlaySound(playerid, 1145, 0.0, 0.0, 0.0);
		GameTextForPlayer(playerid, "~r~TERKUNCI", 1500, 3);
		Error(playerid, "Pintu ini terkunci.");
		return 1;
	}
	if(DoorData[doorid][dType] == DOOR_TYPE_ADMIN && PlayerData[playerid][pAdmin] < DoorData[doorid][dAdminLevel]) {
		Error(playerid, "Akses ditolak!, Pintu ini khusus admin.");
		return 1;
	}
	/*if(DoorData[doorid][dType] == DOOR_TYPE_FACTION && PlayerData[playerid][pFaction] != DoorData[doorid][dFactionID]) {
		Error(playerid, "Akses ditolak!, Pintu ini khusus anggota faksi tertentu.");
		return 1;
	}*/
	if(!is_exit && floatabs(DoorData[doorid][dIntPos][0]) < 1.0 && floatabs(DoorData[doorid][dIntPos][1]) < 1.0) {
		Error(playerid, "Isi nya belum diatur.");
		return 1;
	}
	new Float:destX, Float:destY, Float:destZ, Float:destA,
		destInt, destVW;

	if(!is_exit) {
		destX = DoorData[doorid][dIntPos][0];
		destY = DoorData[doorid][dIntPos][1];
		destZ = DoorData[doorid][dIntPos][2];
		destA = DoorData[doorid][dIntPos][3];
		destInt = DoorData[doorid][dIntInterior];
		destVW = DoorData[doorid][dIntVW];
	} else {
		destX = DoorData[doorid][dExtPos][0];
		destY = DoorData[doorid][dExtPos][1];
		destZ = DoorData[doorid][dExtPos][2];
		destA = DoorData[doorid][dExtPos][3];
		destInt = DoorData[doorid][dExtInterior];
		destVW = DoorData[doorid][dExtVW];
	}
	Streamer_UpdateEx(playerid, destX, destY, destZ, destVW, destInt, -1, 1000, 1);
	if(in_vehicle) {
		new vehicleid = GetPlayerVehicleID(playerid);
		SetVehiclePos(vehicleid, destX, destY, destZ);
		SetVehicleZAngle(vehicleid, destA);
		LinkVehicleToInterior(vehicleid, destInt);
		SetVehicleVirtualWorld(vehicleid, destVW);

		foreach(new i : Player) {
			if(!PlayerData[i][pLogin]) continue;
			if(IsPlayerInVehicle(i, vehicleid)) {
				SetPlayerInterior(i, destInt);
				SetPlayerVirtualWorld(i, destVW);
				PlayerData[i][pDoorCooldown] = gettime();
			}
		}
		PutPlayerInVehicle(playerid, vehicleid, 0);
	} else {
		SetPlayerPos(playerid, destX, destY, destZ);
		SetPlayerFacingAngle(playerid, destA);
		SetPlayerInterior(playerid, destInt);
		SetPlayerVirtualWorld(playerid, destVW);
		SetCameraBehindPlayer(playerid);
		PlayerData[playerid][pDoorCooldown] = gettime();
	}
	return 1;
}

stock GetTypeDoor(doorid) {
	new type_str[16];
	switch(DoorData[doorid][dType])
	{
		case DOOR_TYPE_PUBLIC:  format(type_str, sizeof(type_str), "Public");
		case DOOR_TYPE_FACTION: format(type_str, sizeof(type_str), "Faction");
		case DOOR_TYPE_ADMIN:   format(type_str, sizeof(type_str), "Admin");
		default:                format(type_str, sizeof(type_str), "Unknown");
	}
	return type_str;
}

stock ShowDoorEditMenu(playerid, doorid) {
	if(!Iter_Contains(Doors, doorid)) return 0;
	new title[64], body[768], sublabel[65];
	if(DoorData[doorid][dSubLabel][0] != '\0') {
		format(sublabel, sizeof(sublabel), "%s", DoorData[doorid][dSubLabel]);
	} else {
		format(sublabel, sizeof(sublabel), "Kosong");
	}
	format(title, sizeof(title), "Edit Door [ID : %d]", doorid);
	format(body, sizeof(body),
	    "Pengaturan\tNilai\n\
		Nama Pintu\t%s\n\
		Sub-Label\t%s\n\
		Warna Hex\t{%s}%s\n\
		Pickup Model\t%d\n\
		Map Icon\t%d\n\
		Tampilkan Status\t%s\n\
		Status Kunci\t%s\n\
		Tipe\t%s\n\
		ID Faksi / Admin Lvl\tFaksi: %d | Admin: %d\n\
		Akses Kendaraan\t%s\n\
		Set Posisi Exterior\t%.2f, %.2f, %.2f\n\
		Set Posisi Interior\t%.2f, %.2f, %.2f\n\
		Pintu Terkunci\t%d\n\
		Teleport ke Exterior\tKlik untuk pindah",
		DoorData[doorid][dName],
		sublabel,
		DoorData[doorid][dColour], DoorData[doorid][dColour],
		DoorData[doorid][dPickupModel],
		DoorData[doorid][dMapIcon],
		DoorData[doorid][dShowStatus] ? (GREEN_E"Ya") : (RED_E"Tidak"),
		DoorData[doorid][dLocked] ? (RED_E"Terkunci") : (GREEN_E"Terbuka"),
		GetTypeDoor(doorid),
		DoorData[doorid][dFactionID], DoorData[doorid][dAdminLevel],
		DoorData[doorid][dAllowVehicle] ? (GREEN_E"Diizinkan") : (RED_E"Dilarang"),
		DoorData[doorid][dExtPos][0], DoorData[doorid][dExtPos][1], DoorData[doorid][dExtPos][2],
		DoorData[doorid][dIntPos][0], DoorData[doorid][dIntPos][1], DoorData[doorid][dIntPos][2],
		DoorData[doorid][dLockedPickupModel]
	);
	Dialog_Show(playerid, DialogDoorEditMenu, DIALOG_STYLE_TABLIST_HEADERS, title, body, "Pilih", "Tutup");
	return 1;
}

stock PlayDoorLocalSound(doorid, soundid) {
	if(!Iter_Contains(Doors, doorid)) return 0;

	foreach(new i : Player) {
		if(!PlayerData[i][pLogin]) continue;

		new interior = GetPlayerInterior(i),
			vw = GetPlayerVirtualWorld(i);
		if((interior == DoorData[doorid][dExtInterior] && vw == DoorData[doorid][dExtVW] && IsPlayerInRangeOfPoint(i, 8.0, DoorData[doorid][dExtPos][0], DoorData[doorid][dExtPos][1], DoorData[doorid][dExtPos][2])) ||
		   (interior == DoorData[doorid][dIntInterior] && vw == DoorData[doorid][dIntVW] && IsPlayerInRangeOfPoint(i, 8.0, DoorData[doorid][dIntPos][0], DoorData[doorid][dIntPos][1], DoorData[doorid][dIntPos][2]))) {
			PlayerPlaySound(i, soundid, 0.0, 0.0, 0.0);
		}
	}
	return 1;
}