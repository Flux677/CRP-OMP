stock ShowPlayerStats(playerid, targetid) {
	if(!IsPlayerConnected(targetid) || !PlayerData[targetid][pLogin])
	    return 0;
	new 
	    title[64],
		body[512],
		ip[16],
		Float:hp,
		Float:armour;
		
	GetPlayerHealth(targetid, hp);
	GetPlayerArmour(targetid, armour);
	GetPlayerIp(targetid, ip, sizeof(ip));
	format(title, sizeof(title), "Stats: %s (ID: %d)", ReturnName(targetid), targetid);
	format(body, sizeof(body),
        GREY_E "Account: " WHITE_E "[ID: #%d] " GREY_E "| Level: " WHITE_E "[%d] " GREY_E "| Admin: " WHITE_E "[%s]\n"\
        GREY_E "Finance: " WHITE_E "[Cash: " GREEN_E "%s" WHITE_E "]\n"\
        GREY_E "Condition: " WHITE_E "[HP: %.1f] " GREY_E "| Armour: " WHITE_E "[%.1f] " GREY_E "| Skin: " WHITE_E "[%d]\n"\
        GREY_E "Location: " WHITE_E "[Interior: %d] " GREY_E "| Virtual World: " WHITE_E "[%d]\n"\
        GREY_E "Network: " WHITE_E "[Ping: %dms] " GREY_E "| IP: " WHITE_E "[%s]",
        PlayerData[targetid][pID],
        PlayerData[targetid][pLevel],
        GetAdminRankName(targetid),
        FormatMoney(PlayerData[targetid][pMoney]),
        hp,
        armour,
        PlayerData[targetid][pSkin],
        GetPlayerInterior(targetid),
        GetPlayerVirtualWorld(targetid),
        GetPlayerPing(targetid),
        ip
    );
	Dialog_Show(playerid, DialogStats, DIALOG_STYLE_MSGBOX, title, body, "Tutup", "");
	return 1;
}

stock bool:CheckTarget(playerid, targetid, Float:range = 0.0, bool:allowSelf = false) {
    if(targetid == INVALID_PLAYER_ID || !IsPlayerConnected(targetid) || !PlayerData[targetid][pLogin]) {
        Error(playerid, "Pemain tidak online atau belum login.");
        return false;
    }
    if(IsPlayerNPC(targetid)) {
        Error(playerid, "Target bukan pemain.");
        return false;
    }
    if(!allowSelf && targetid == playerid) {
        Error(playerid, "Tidak bisa memilih diri sendiri.");
        return false;
    }
    if(!PlayerData[targetid][pSpawned]) {
        Error(playerid, "Target belum spawn.");
        return false;
    }
    if(range > 0.0) {
        if(GetPlayerVirtualWorld(playerid) != GetPlayerVirtualWorld(targetid) || GetPlayerInterior(playerid) != GetPlayerInterior(targetid) || !NearPlayer(playerid, targetid, range)) {
            Error(playerid, "Target tidak berada di dekat kamu.");
            return false;
        }
    }
    return true;
}
