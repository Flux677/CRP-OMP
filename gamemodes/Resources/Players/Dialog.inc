Dialog:DialogRegister(playerid, response, listitem, inputtext[]) {
	if(!response) {
		KickPlayerDelayed(playerid);
		return 1;
	}
	
	if(PlayerData[playerid][pDialogState] != DIALOG_REGISTER || PlayerData[playerid][pProcessing]) return 1;
	
	if(strlen(inputtext) < 6 || strlen(inputtext) > 32) {
		PlayerData[playerid][pDialogState] = DIALOG_REGISTER;
		SendClientMessage(playerid, COLOR_RED, "Kata sandi kamu kurang dari 6 atau lebih dari 32 kata");
		Dialog_Show(playerid, DialogRegister, DIALOG_STYLE_PASSWORD, "Century Roleplay - Registrasi", "Masukkan ulang kata sandinya", "Daftar", "Tutup");
		return 1;
	}
	PlayerData[playerid][pProcessing] = true;
	PlayerData[playerid][pHashRace] = c_RaceCheck[playerid];
	bcrypt_hash(playerid, "OnPasswordHashed", inputtext, 12);
	return 1;
}

Dialog:DialogLogin(playerid, response, listitem, inputtext[]) {
    if(!response) {
        KickPlayerDelayed(playerid);
        return 1;
    }
    if(PlayerData[playerid][pDialogState] != DIALOG_LOGIN || PlayerData[playerid][pProcessing]) return 1;
    if(strlen(inputtext) < 1) {
        Dialog_Show(playerid, DialogLogin, DIALOG_STYLE_PASSWORD, "Century Roleplay - Login", "Password tidak boleh kosong! Silahkan masukkan password kamu.", "Masuk", "Tutup");
        return 1;
    }
    PlayerData[playerid][pProcessing] = true;
	PlayerData[playerid][pHashRace] = c_RaceCheck[playerid];
    bcrypt_verify(playerid, "OnPasswordVerified", inputtext, PlayerData[playerid][pPassword]);
    return 1;
}
