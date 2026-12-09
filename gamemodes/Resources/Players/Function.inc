Function:OnAccountCheck(playerid, race_check) {
	if(!IsPlayerConnected(playerid) || race_check != c_RaceCheck[playerid]) return 0;
	
	if(cache_num_rows() == 0) {
		PlayerData[playerid][pDialogState] = DIALOG_REGISTER;
		Dialog_Show(playerid, DialogRegister, DIALOG_STYLE_PASSWORD, "Century Roleplay - Registrasi", "Silahkan buat password kamu.", "Daftar", "Tutup");
	} else if(cache_num_rows() > 0) {
		LoadAccountCache(playerid);
		PlayerData[playerid][pDialogState] = DIALOG_LOGIN;
		Dialog_Show(playerid, DialogLogin, DIALOG_STYLE_PASSWORD, "Century Roleplay - Login", "Silahkan masukkan password untuk masuk ke server.", "Masuk", "Tutup");
	}
	PlayerData[playerid][pLoginTimer] = SetTimerEx("OnLoginTimeout", 60000, false, "d", playerid);
	return 1;
}

Function:KickDelayed(playerid) {
    if (!IsPlayerConnected(playerid)) return 0;

    Kick(playerid);
    return 1;
}

Function:OnLoginTimeout(playerid) {
	if(!IsPlayerConnected(playerid) || PlayerData[playerid][pLogin]) return 0;
	
	SendClientMessage(playerid, COLOR_LRED, "Kamu kehabisan waktu ketika login.");
	PlayerData[playerid][pLoginTimer] = -1;
    KickPlayerDelayed(playerid);
	return 1;
}

Function:OnPasswordHashed(playerid) {
    if(!IsPlayerConnected(playerid) || PlayerData[playerid][pHashRace] != c_RaceCheck[playerid])
        return 0;
    if(!PlayerData[playerid][pProcessing] || PlayerData[playerid][pDialogState] != DIALOG_REGISTER) {
		PlayerData[playerid][pProcessing] = false;
		return 0;
	}
	bcrypt_get_hash(PlayerData[playerid][pPassword], 65);
	new query[512];
	mysql_format(c_SQL, query, sizeof(query),
        "INSERT INTO `accounts` (`username`, `password`, `ip`, `serial`, `level`, `money`, `skin`, `health`, `pos_x`, `pos_y`, `pos_z`, `pos_a`) \
        VALUES ('%e', '%e', '%e', '%e', %d, %d, %d, %.2f, %.4f, %.4f, %.4f, %.4f)",
        PlayerData[playerid][pUsername],
        PlayerData[playerid][pPassword],
        PlayerData[playerid][pIP],
        PlayerData[playerid][pSerial],
        PlayerData[playerid][pLevel],
        PlayerData[playerid][pMoney],
        PlayerData[playerid][pSkin],
        PlayerData[playerid][pHealth],
        PlayerData[playerid][pPos][0],
        PlayerData[playerid][pPos][1],
        PlayerData[playerid][pPos][2],
        PlayerData[playerid][pPos][3]
    );
    mysql_tquery(c_SQL, query, "OnAccountRegistered", "dd", playerid, c_RaceCheck[playerid]);
    return 1;
}

Function:OnPasswordVerified(playerid, bool:success) {
	if(!IsPlayerConnected(playerid) || PlayerData[playerid][pHashRace] != c_RaceCheck[playerid])
        return 0;
    if(!PlayerData[playerid][pProcessing] || PlayerData[playerid][pDialogState] != DIALOG_LOGIN) {
		PlayerData[playerid][pProcessing] = false;
		return 0;
	}
    PlayerData[playerid][pProcessing] = false;
	if(!success) {
        PlayerData[playerid][pLoginAttempts]++;
        if(PlayerData[playerid][pLoginAttempts] >= 3) {
            SendClientMessage(playerid, COLOR_LRED, "Kamu telah salah memasukkan password sebanyak 3 kali.");
            KickPlayerDelayed(playerid);
            return 1;
        }
        new msg[128];
        format(msg, sizeof(msg), "Password salah! Percobaan tersisa: %d/3.\nSilahkan masukkan kembali password kamu:", 3 - PlayerData[playerid][pLoginAttempts]);
        Dialog_Show(playerid, DialogLogin, DIALOG_STYLE_PASSWORD, "Century Roleplay - Login", msg, "Masuk", "Tutup");
        return 1;
    }
    if(PlayerData[playerid][pLoginTimer] > 0) {
        KillTimer(PlayerData[playerid][pLoginTimer]);
        PlayerData[playerid][pLoginTimer] = -1;
    }
    PlayerData[playerid][pDialogState] = DIALOG_NONE;
    PlayerData[playerid][pLogin] = true;
    new query[192];
    mysql_format(c_SQL, query, sizeof(query), "UPDATE `accounts` SET `ip` = '%e', `serial` = '%e' WHERE `id` = %d LIMIT 1",
        PlayerData[playerid][pIP],
        PlayerData[playerid][pSerial],
        PlayerData[playerid][pID]
    );
    mysql_tquery(c_SQL, query);
    SendClientMessage(playerid, COLOR_GREEN, "Berhasil masuk! Selamat datang kembali di Century Roleplay.");
    SpawnPlayerAccount(playerid);
	return 1;
}

Function:OnAccountRegistered(playerid, race_check) {
    if (!IsPlayerConnected(playerid) || race_check != c_RaceCheck[playerid])
        return 0;

    PlayerData[playerid][pProcessing] = false;
    PlayerData[playerid][pID] = cache_insert_id();
    if (PlayerData[playerid][pLoginTimer] > 0)
    {
        KillTimer(PlayerData[playerid][pLoginTimer]);
        PlayerData[playerid][pLoginTimer] = -1;
    }
    PlayerData[playerid][pDialogState] = DIALOG_NONE;
    PlayerData[playerid][pLogin] = true;
    SendClientMessage(playerid, COLOR_GREEN, "Akun berhasil didaftarkan! Selamat datang di Century Roleplay.");
    SpawnPlayerAccount(playerid);
    return 1;
}

Function:OnAutoSaveAccounts()
{
    for (new i = 0; i < MAX_PLAYERS; i++)
    {
        if (IsPlayerConnected(i) && PlayerData[i][pLogin])
        {
            SavePlayerData(i);
        }
    }
    return 1;
}