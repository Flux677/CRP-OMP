Dialog:DialogDoorEditMenu(playerid, response, listitem, inputtext[]) {
	new doorid = PlayerData[playerid][pEditingDoor];
	if(!response || !Iter_Contains(Doors, doorid))
	{
		PlayerData[playerid][pEditingDoor] = -1;
		return 1;
	}

	switch(listitem)
	{
		case 0: // Nama Pintu
		{
			Dialog_Show(playerid, EditDoorName, DIALOG_STYLE_INPUT,
				"Edit Nama Pintu",
				"Masukkan nama baru untuk pintu ini (1 - 48 karakter):",
				"Simpan", "Kembali"
			);
		}
		case 1: // Sub-Label
		{
			Dialog_Show(playerid, EditDoorSubLabel, DIALOG_STYLE_INPUT,
				"Edit Sub-Label Pintu",
				"Masukkan teks sub-label baru (maksimal 64 karakter).\nKetik '-' untuk mengosongkan sub-label:",
				"Simpan", "Kembali"
			);
		}
		case 2: // Warna Hex
		{
			Dialog_Show(playerid, EditDoorColour, DIALOG_STYLE_INPUT,
				"Edit Warna Label",
				"Masukkan kode warna Hex 6 karakter tanpa tanda '#' (contoh: F1C40F):",
				"Simpan", "Kembali"
			);
		}
		case 3: // Pickup Model
		{
			Dialog_Show(playerid, EditDoorPickup, DIALOG_STYLE_INPUT,
				"Edit Pickup Model",
				"Masukkan ID model pickup (contoh: 1318 untuk panah, atau 0 untuk menonaktifkan):",
				"Simpan", "Kembali"
			);
		}
		case 4: // Map Icon
		{
			Dialog_Show(playerid, EditDoorMapIcon, DIALOG_STYLE_INPUT,
				"Edit Map Icon",
				"Masukkan ID Map Icon radar (1 - 63, atau 0 untuk menonaktifkan):",
				"Simpan", "Kembali"
			);
		}
		case 5: // lever status tanda pintu
		{
			DoorData[doorid][dShowStatus] = !DoorData[doorid][dShowStatus];
			SaveDoorData(doorid);
			ShowDoorEditMenu(playerid, doorid);
		}
		case 6: // Lever kondisi pintu
		{
			DoorData[doorid][dLocked] = !DoorData[doorid][dLocked];
			SaveDoorData(doorid);
			PlayDoorLocalSound(doorid, DoorData[doorid][dLocked] ? 24600 : 1145);
			ShowDoorEditMenu(playerid, doorid);
		}
		case 7: // Tipe pintu
		{
			Dialog_Show(playerid, EditDoorType, DIALOG_STYLE_LIST,
				"Pilih Tipe Akses Pintu",
				"Public (Semua Warga)\nFaction (Khusus Faksi)\nAdmin (Khusus Admin)",
				"Pilih", "Kembali"
			);
		}
		case 8: // ID Faksi / Level Admin
		{
			Dialog_Show(playerid, EditDoorAccess, DIALOG_STYLE_INPUT,
				"Edit ID Faksi & Level Admin",
				"Masukkan [ID Faksi] dan [Level Admin] dipisahkan spasi.\nContoh: '1 0' (Faksi ID 1) atau '0 2' (Admin Level 2):",
				"Simpan", "Kembali"
			);
		}
		case 9: // Lever untuk mengizinkan kendaraan bisa masuk atu tidak
		{
			DoorData[doorid][dAllowVehicle] = !DoorData[doorid][dAllowVehicle];
			SaveDoorData(doorid);
			ShowDoorEditMenu(playerid, doorid);
		}
		case 10: // Atur koordinat exterior
		{
			GetPlayerPos(playerid, DoorData[doorid][dExtPos][0], DoorData[doorid][dExtPos][1], DoorData[doorid][dExtPos][2]);
			GetPlayerFacingAngle(playerid, DoorData[doorid][dExtPos][3]);
			DoorData[doorid][dExtInterior] = GetPlayerInterior(playerid);
			DoorData[doorid][dExtVW]       = GetPlayerVirtualWorld(playerid);

			SaveDoorData(doorid);
			AdminCMD(playerid, "Posisi Exterior pintu '%s' (ID: %d) berhasil diperbarui.", DoorData[doorid][dName], doorid);
			ShowDoorEditMenu(playerid, doorid);
		}
		case 11: // Atur koordinat interior
		{
			GetPlayerPos(playerid, DoorData[doorid][dIntPos][0], DoorData[doorid][dIntPos][1], DoorData[doorid][dIntPos][2]);
			GetPlayerFacingAngle(playerid, DoorData[doorid][dIntPos][3]);
			DoorData[doorid][dIntInterior] = GetPlayerInterior(playerid);
			DoorData[doorid][dIntVW]       = GetPlayerVirtualWorld(playerid);

			SaveDoorData(doorid);
			AdminCMD(playerid, "Posisi Interior pintu '%s' (ID: %d) berhasil diperbarui.", DoorData[doorid][dName], doorid);
			ShowDoorEditMenu(playerid, doorid);
		}
		case 12: // Locked Model
		{
			Dialog_Show(playerid, EditDoorLockedPickup, DIALOG_STYLE_INPUT,
				"Edit Pickup Saat Terkunci",
				"Masukkan ID model pickup saat pintu terkunci:\n(Isi 0 untuk memakai panah merah default 19134)",
				"Simpan", "Kembali"
			);
		}
		case 13: { // Teleport ke dalam
			Streamer_UpdateEx(playerid, DoorData[doorid][dExtPos][0], DoorData[doorid][dExtPos][1], DoorData[doorid][dExtPos][2], DoorData[doorid][dExtVW], DoorData[doorid][dExtInterior]);
			SetPlayerInterior(playerid, DoorData[doorid][dExtInterior]);
			SetPlayerVirtualWorld(playerid, DoorData[doorid][dExtVW]);
			SetPlayerPos(playerid, DoorData[doorid][dExtPos][0], DoorData[doorid][dExtPos][1], DoorData[doorid][dExtPos][2]);
			SetPlayerFacingAngle(playerid, DoorData[doorid][dExtPos][3]);

			PlayerData[playerid][pEditingDoor] = -1;
			AdminCMD(playerid, "Kamu berpindah ke Exterior pintu '%s' (ID: %d).", DoorData[doorid][dName], doorid);
		}
	}
	return 1;
}

//Dialog Tambahan
Dialog:EditDoorName(playerid, response, listitem, inputtext[]) {
	new doorid = PlayerData[playerid][pEditingDoor];
	if(!Iter_Contains(Doors, doorid)) {
		PlayerData[playerid][pEditingDoor] = -1;
		return 1;
	}
	if(!response) return ShowDoorEditMenu(playerid, doorid);

	if(isnull(inputtext) || strlen(inputtext) > 48) {
		Error(playerid, "Nama pintu harus diisi (1 - 48 karakter).");
		return Dialog_Show(playerid, EditDoorName, DIALOG_STYLE_INPUT,
			"Edit Nama Pintu",
			"Masukkan nama baru untuk pintu ini (1 - 48 karakter):",
			"Simpan", "Kembali"
		);
	}

	format(DoorData[doorid][dName], 49, "%s", inputtext);
	SaveDoorData(doorid);
	AdminCMD(playerid, "Nama pintu ID %d diubah menjadi '%s'.", doorid, DoorData[doorid][dName]);
	ShowDoorEditMenu(playerid, doorid);
	return 1;
}

Dialog:EditDoorSubLabel(playerid, response, listitem, inputtext[]) {
	new doorid = PlayerData[playerid][pEditingDoor];
	if(!Iter_Contains(Doors, doorid)) {
		PlayerData[playerid][pEditingDoor] = -1;
		return 1;
	}
	if(!response) return ShowDoorEditMenu(playerid, doorid);

	if(isnull(inputtext) || strlen(inputtext) > 64) {
		Error(playerid, "Sub-label harus diisi (maksimal 64 karakter, atau '-' untuk menghapus).");
		return Dialog_Show(playerid, EditDoorSubLabel, DIALOG_STYLE_INPUT,
			"Edit Sub-Label Pintu",
			"Masukkan teks sub-label baru (maksimal 64 karakter).\nKetik '-' untuk mengosongkan sub-label:",
			"Simpan", "Kembali"
		);
	}

	if(!strcmp(inputtext, "-", true)) {
	 	DoorData[doorid][dSubLabel][0] = EOS;
		AdminCMD(playerid, "Sub-label pintu ID %d dikosongkan.", doorid);
	}
	else {
		format(DoorData[doorid][dSubLabel], 65, "%s", inputtext);
		AdminCMD(playerid, "Sub-label pintu ID %d diperbarui.", doorid);
	}

	SaveDoorData(doorid);
	ShowDoorEditMenu(playerid, doorid);
	return 1;
}

Dialog:EditDoorColour(playerid, response, listitem, inputtext[]) {
	new doorid = PlayerData[playerid][pEditingDoor];
	if(!Iter_Contains(Doors, doorid)) {
		PlayerData[playerid][pEditingDoor] = -1;
		return 1;
	}
	if(!response) return ShowDoorEditMenu(playerid, doorid);

	new bool:valid = (!isnull(inputtext) && strlen(inputtext) == 6);
	for(new i = 0; valid && i < 6; i++) {
		switch(inputtext[i])
		{
			case '0'..'9', 'a'..'f', 'A'..'F': continue;
			default: valid = false;
		}
	}

	if(!valid) {
		Error(playerid, "Kode warna harus 6 karakter Hex valid tanpa '#' (contoh: F1C40F).");
		return Dialog_Show(playerid, EditDoorColour, DIALOG_STYLE_INPUT,
			"Edit Warna Label",
			"Masukkan kode warna Hex 6 karakter tanpa tanda '#' (contoh: F1C40F):",
			"Simpan", "Kembali"
		);
	}

	format(DoorData[doorid][dColour], 10, "%s", inputtext);
	SaveDoorData(doorid);
	AdminCMD(playerid, "Warna label pintu ID %d diubah menjadi #%s.", doorid, DoorData[doorid][dColour]);
	ShowDoorEditMenu(playerid, doorid);
	return 1;
}

Dialog:EditDoorPickup(playerid, response, listitem, inputtext[]) {
	new doorid = PlayerData[playerid][pEditingDoor];
	if(!Iter_Contains(Doors, doorid)) {
		PlayerData[playerid][pEditingDoor] = -1;
		return 1;
	}
	if(!response) return ShowDoorEditMenu(playerid, doorid);

	new model;
	if(isnull(inputtext) || sscanf(inputtext, "d", model) || model < 0) {
		Error(playerid, "ID model pickup tidak valid (masukkan angka >= 0).");
		return Dialog_Show(playerid, EditDoorPickup, DIALOG_STYLE_INPUT,
			"Edit Pickup Model",
			"Masukkan ID model pickup (contoh: 1318 untuk panah, atau 0 untuk menonaktifkan):",
			"Simpan", "Kembali"
		);
	}

	DoorData[doorid][dPickupModel] = model;
	SaveDoorData(doorid);
	AdminCMD(playerid, "Pickup model pintu ID %d diubah menjadi %d.", doorid, model);
	ShowDoorEditMenu(playerid, doorid);
	return 1;
}

Dialog:EditDoorMapIcon(playerid, response, listitem, inputtext[]) {
	new doorid = PlayerData[playerid][pEditingDoor];
	if(!Iter_Contains(Doors, doorid)) {
		PlayerData[playerid][pEditingDoor] = -1;
		return 1;
	}
	if(!response) return ShowDoorEditMenu(playerid, doorid);

	new icon;
	if(isnull(inputtext) || sscanf(inputtext, "d", icon) || icon < 0 || icon > 63) {
		Error(playerid, "ID Map Icon harus berupa angka antara 0 - 63.");
		return Dialog_Show(playerid, EditDoorMapIcon, DIALOG_STYLE_INPUT,
			"Edit Map Icon",
			"Masukkan ID Map Icon radar (1 - 63, atau 0 untuk menonaktifkan):",
			"Simpan", "Kembali"
		);
	}

	DoorData[doorid][dMapIcon] = icon;
	SaveDoorData(doorid);
	AdminCMD(playerid, "Map Icon pintu ID %d diubah menjadi %d.", doorid, icon);
	ShowDoorEditMenu(playerid, doorid);
	return 1;
}

Dialog:EditDoorType(playerid, response, listitem, inputtext[]) {
	new doorid = PlayerData[playerid][pEditingDoor];
	if(!Iter_Contains(Doors, doorid)) {
		PlayerData[playerid][pEditingDoor] = -1;
		return 1;
	}
	if(!response) return ShowDoorEditMenu(playerid, doorid);

	// Pemetaan eksplisit menyesuaikan urutan enum (PUBLIC=0, ADMIN=1, FACTION=2)
	switch(listitem) {
		case 0: DoorData[doorid][dType] = DOOR_TYPE_PUBLIC;
		case 1: DoorData[doorid][dType] = DOOR_TYPE_FACTION;
		case 2: DoorData[doorid][dType] = DOOR_TYPE_ADMIN;
	}

	SaveDoorData(doorid);
	AdminCMD(playerid, "Tipe akses pintu ID %d diubah menjadi %s.", doorid, GetTypeDoor(doorid));
	ShowDoorEditMenu(playerid, doorid);
	return 1;
}

Dialog:EditDoorAccess(playerid, response, listitem, inputtext[]) {
	new doorid = PlayerData[playerid][pEditingDoor];
	if(!Iter_Contains(Doors, doorid)) {
		PlayerData[playerid][pEditingDoor] = -1;
		return 1;
	}
	if(!response) return ShowDoorEditMenu(playerid, doorid);

	new factionid, adminlvl;
	if(isnull(inputtext) || sscanf(inputtext, "dd", factionid, adminlvl) || factionid < 0 || adminlvl < 0) {
		Error(playerid, "Format salah! Masukkan [ID Faksi] dan [Level Admin] dipisahkan spasi (minimal 0).");
		return Dialog_Show(playerid, EditDoorAccess, DIALOG_STYLE_INPUT,
			"Edit ID Faksi & Level Admin",
			"Masukkan [ID Faksi] dan [Level Admin] dipisahkan spasi.\nContoh: '1 0' (Faksi ID 1) atau '0 2' (Admin Level 2):",
			"Simpan", "Kembali"
		);
	}

	DoorData[doorid][dFactionID]  = factionid;
	DoorData[doorid][dAdminLevel] = adminlvl;
	SaveDoorData(doorid);
	AdminCMD(playerid, "Akses pintu ID %d diatur ke Faksi: %d | Admin Level: %d.", doorid, factionid, adminlvl);
	ShowDoorEditMenu(playerid, doorid);
	return 1;
}

Dialog:EditDoorLockedPickup(playerid, response, listitem, inputtext[]) {
	new doorid = PlayerData[playerid][pEditingDoor];
	if(!Iter_Contains(Doors, doorid)) {
		PlayerData[playerid][pEditingDoor] = -1;
		return 1;
	}
	if(!response) return ShowDoorEditMenu(playerid, doorid);
	new model;
	if(isnull(inputtext) || sscanf(inputtext, "d", model) || model < 0) {
		Error(playerid, "ID model tidak valid (masukkan angka >= 0, isi 0 untuk default panah merah).");
		return Dialog_Show(playerid, EditDoorLockedPickup, DIALOG_STYLE_INPUT,
			"Edit Pickup Saat Terkunci",
			"Masukkan ID model pickup saat pintu terkunci:\n(Isi 0 untuk memakai panah merah default 19134)",
			"Simpan", "Kembali"
		);
	}
	DoorData[doorid][dLockedPickupModel] = model;
	SaveDoorData(doorid);
	if(model == 0) {
		AdminCMD(playerid, "Tanda pintu ID %d diatur ke awal (%d).", doorid, DOOR_LOCKED_PICKUP);
	} else {
		AdminCMD(playerid, "Tanda pintu ID %d diubah menjadi model %d.", doorid, model);
	}
	ShowDoorEditMenu(playerid, doorid);
	return 1;
}