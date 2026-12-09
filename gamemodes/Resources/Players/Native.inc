stock ResetPlayerData(playerid) {
	PlayerData[playerid][pID] = 0;
	PlayerData[playerid][pUsername] = EOS;
	PlayerData[playerid][pPassword] = EOS;
	PlayerData[playerid][pAdmin] = 0;
	PlayerData[playerid][pIP] = EOS;
	PlayerData[playerid][pSerial] = EOS;
	PlayerData[playerid][pLevel] = 1;
	PlayerData[playerid][pMoney] = 500;
	PlayerData[playerid][pSkin] = 2;
    PlayerData[playerid][pHealth] = 100.0;
	PlayerData[playerid][pArmour] = 0.0;
	PlayerData[playerid][pPos][0] = SPAWN_POS_X;
	PlayerData[playerid][pPos][1] = SPAWN_POS_Y;
	PlayerData[playerid][pPos][2] = SPAWN_POS_Z;
	PlayerData[playerid][pPos][3] = SPAWN_POS_A;
	PlayerData[playerid][pInterior] = 0;
	PlayerData[playerid][pVirtualWorld] = 0;
	
	if(PlayerData[playerid][pLoginTimer] > 0) {
		KillTimer(PlayerData[playerid][pLoginTimer]);
		PlayerData[playerid][pLoginTimer] = -1;
	}
	PlayerData[playerid][pDialogState] = DIALOG_NONE;
	PlayerData[playerid][pLoginAttempts] = 0;
	PlayerData[playerid][pEditingDoor] = -1;
	PlayerData[playerid][pDoorCooldown] = 0;
	PlayerData[playerid][pAdminDuty] = false;
	//PlayerData[playerid][pSPY] = false;
	PlayerData[playerid][pSpawned] = false;
	PlayerData[playerid][pLogin] = false;
	PlayerData[playerid][pProcessing] = false;
	return 1;
}

stock SpawnPlayerAccount(playerid)
{
    SetSpawnInfo(
        playerid,
        NO_TEAM,
        PlayerData[playerid][pSkin],
        PlayerData[playerid][pPos][0],
        PlayerData[playerid][pPos][1],
        PlayerData[playerid][pPos][2],
        PlayerData[playerid][pPos][3],
        WEAPON_FIST, 0,
        WEAPON_FIST, 0,
        WEAPON_FIST, 0
    );
	TogglePlayerSpectating(playerid, false);
    SpawnPlayer(playerid);
    return 1;
}

stock LoadAccountCache(playerid) {
    cache_get_value_name_int(0, "id", PlayerData[playerid][pID]);
    cache_get_value_name(0, "password", PlayerData[playerid][pPassword], 65);
	cache_get_value_name_int(0, "admin", PlayerData[playerid][pAdmin]);
    cache_get_value_name_int(0, "level", PlayerData[playerid][pLevel]);
    cache_get_value_name_int(0, "money", PlayerData[playerid][pMoney]);
    cache_get_value_name_int(0, "skin", PlayerData[playerid][pSkin]);
    cache_get_value_name_float(0, "health", PlayerData[playerid][pHealth]);
    cache_get_value_name_float(0, "armour", PlayerData[playerid][pArmour]);
    cache_get_value_name_float(0, "pos_x", PlayerData[playerid][pPos][0]);
    cache_get_value_name_float(0, "pos_y", PlayerData[playerid][pPos][1]);
    cache_get_value_name_float(0, "pos_z", PlayerData[playerid][pPos][2]);
    cache_get_value_name_float(0, "pos_a", PlayerData[playerid][pPos][3]);
    cache_get_value_name_int(0, "interior", PlayerData[playerid][pInterior]);
    cache_get_value_name_int(0, "virtualworld", PlayerData[playerid][pVirtualWorld]);
	
	if (floatabs(PlayerData[playerid][pPos][0]) < 1.0 && floatabs(PlayerData[playerid][pPos][1]) < 1.0)
    {
        PlayerData[playerid][pPos][0] = SPAWN_POS_X;
        PlayerData[playerid][pPos][1] = SPAWN_POS_Y;
        PlayerData[playerid][pPos][2] = SPAWN_POS_Z;
        PlayerData[playerid][pPos][3] = SPAWN_POS_A;
        PlayerData[playerid][pInterior] = 0;
        PlayerData[playerid][pVirtualWorld] = 0;
    }
    return 1;
}

stock SavePlayerData(playerid) {
	if(!PlayerData[playerid][pLogin] || PlayerData[playerid][pID] <= 0 || !PlayerData[playerid][pSpawned]) return 0;
	
	new Float:x, Float:y, Float:z, Float:a;
	GetPlayerPos(playerid, x, y, z);
	GetPlayerFacingAngle(playerid, a);
	
	if(floatabs(x) < 1.0 && floatabs(y) < 1.0)
		return 0;

	PlayerData[playerid][pPos][0] = x;
	PlayerData[playerid][pPos][1] = y;
	PlayerData[playerid][pPos][2] = z;
	PlayerData[playerid][pPos][3] = a;
	
	PlayerData[playerid][pInterior] = GetPlayerInterior(playerid);
	PlayerData[playerid][pVirtualWorld] = GetPlayerVirtualWorld(playerid);
	
	GetPlayerHealth(playerid, PlayerData[playerid][pHealth]);
	GetPlayerArmour(playerid, PlayerData[playerid][pArmour]);
	
	if (PlayerData[playerid][pHealth] <= 0.0)
    {
        PlayerData[playerid][pHealth] = 100.0;
    }
	
	new query[512];
    mysql_format(c_SQL, query, sizeof(query),
        "UPDATE `accounts` SET \
        `admin` = %d, `level` = %d, `money` = %d, `skin` = %d, \
        `health` = %.2f, `armour` = %.2f, \
        `pos_x` = %.4f, `pos_y` = %.4f, `pos_z` = %.4f, `pos_a` = %.4f, \
        `interior` = %d, `virtualworld` = %d \
        WHERE `id` = %d LIMIT 1",
		PlayerData[playerid][pAdmin],
        PlayerData[playerid][pLevel],
        PlayerData[playerid][pMoney],
        PlayerData[playerid][pSkin],
        PlayerData[playerid][pHealth],
        PlayerData[playerid][pArmour],
        PlayerData[playerid][pPos][0],
        PlayerData[playerid][pPos][1],
        PlayerData[playerid][pPos][2],
        PlayerData[playerid][pPos][3],
        PlayerData[playerid][pInterior],
        PlayerData[playerid][pVirtualWorld],
        PlayerData[playerid][pID]
    );
    mysql_tquery(c_SQL, query);
	return 1;
}

stock bool:IsValidRoleplayName(const name[])
{
    new len = strlen(name),
        underscoreCount = 0;
    if (len < 5 || len > MAX_PLAYER_NAME)
        return false;

    for (new i = 0; i < len; i++) {
        if (i == 0) {
            if (name[i] < 'A' || name[i] > 'Z')
                return false;
        } else if (name[i] == '_') {
            underscoreCount++;
            if (underscoreCount > 1 || i < 2 || name[i + 1] < 'A' || name[i + 1] > 'Z')
                return false;
            i++;
            if (i + 1 >= len)
                return false;
        } else {
            if (name[i] < 'a' || name[i] > 'z')
                return false;
        }
    }
    return (underscoreCount == 1);
}

stock KickPlayerDelayed(playerid, const delay = 500) {
    SetTimerEx("KickDelayed", delay, false, "d", playerid);
    return 1;
}

stock Float:floatclamp(Float:value, Float:min, Float:max) {
	if(value < min) return min;
	if(value > max) return max;
	return value;
}

stock SetPlayerHealthEx(playerid, Float:health) {
	if(!IsPlayerConnected(playerid)) return 0;
	new Float:hp = floatclamp(health, 0.0, 100.0);
	PlayerData[playerid][pHealth] = hp;
	SetPlayerHealth(playerid, hp);
	return 1;
}

stock GivePlayerHealthEx(playerid, Float:health) {
	if(!IsPlayerConnected(playerid) || health <= 0.0) return 0;
	return SetPlayerHealthEx(playerid, PlayerData[playerid][pHealth] + health);
}

stock TakePlayerHealthEx(playerid, Float:health) {
	if(!IsPlayerConnected(playerid) || health <= 0.0) return 0;
	return SetPlayerHealthEx(playerid, PlayerData[playerid][pHealth] - health);
}

stock SetPlayerArmourEx(playerid, Float:armour) {
	if(!IsPlayerConnected(playerid)) return 0;
	new Float:armor = floatclamp(armour, 0.0, 100.0);
	PlayerData[playerid][pArmour] = armor;
	SetPlayerArmour(playerid, armor);
	return 1;
}

stock GivePlayerArmourEx(playerid, Float:armour) {
	if(!IsPlayerConnected(playerid) || armour <= 0.0) return 0;
	return SetPlayerArmourEx(playerid, PlayerData[playerid][pArmour] + armour);
}

stock TakePlayerArmourEx(playerid, Float:armour) {
	if(!IsPlayerConnected(playerid) || armour <= 0.0) return 0;
	return SetPlayerArmourEx(playerid, PlayerData[playerid][pArmour] - armour);
}

stock SetPlayerMoneyEx(playerid, amount) {
	if (!IsPlayerConnected(playerid)) return 0;

	if (amount < 0)
		amount = 0;

	PlayerData[playerid][pMoney] = amount;
	ResetPlayerMoney(playerid);
	GivePlayerMoney(playerid, PlayerData[playerid][pMoney]);
	return 1;
}

stock GivePlayerMoneyEx(playerid, amount) {
	if (!IsPlayerConnected(playerid) || amount <= 0) return 0;
	return SetPlayerMoneyEx(playerid, PlayerData[playerid][pMoney] + amount);
}

stock bool:HasPlayerMoney(playerid, amount) {
	if (!IsPlayerConnected(playerid) || amount <= 0) return false;
	return (PlayerData[playerid][pMoney] >= amount);
}

stock TakePlayerMoneyEx(playerid, amount) {
	if (!IsPlayerConnected(playerid) || amount <= 0) return 0;
	if(!HasPlayerMoney(playerid, amount)) return 0;
	return SetPlayerMoneyEx(playerid, PlayerData[playerid][pMoney] - amount);
}

stock GetPlayerMoneyEx(playerid) {
	if (!IsPlayerConnected(playerid)) return 0;
    return PlayerData[playerid][pMoney];
}

stock ResetPlayerMoneyEx(playerid) {
	if (!IsPlayerConnected(playerid)) return 0;
	PlayerData[playerid][pMoney] = 0;
	ResetPlayerMoney(playerid);
	return 1;
}

stock ProxDetector(Float: f_Radius, playerid, const string[], col1, col2, col3, col4, col5) 
{
	new
		Float: f_playerPos[3];

	GetPlayerPos(playerid, f_playerPos[0], f_playerPos[1], f_playerPos[2]);
	foreach(new i : Player) 
	{
		if(!PlayerData[i][pLogin]) continue;
		//if(!PlayerData[i][pSPY]) 
		if(GetPlayerInterior(i) == GetPlayerInterior(playerid) && GetPlayerVirtualWorld(i) == GetPlayerVirtualWorld(playerid)) 
		{
			if(IsPlayerInRangeOfPoint(i, f_Radius / 16, f_playerPos[0], f_playerPos[1], f_playerPos[2])) {
				SendClientMessage(i, col1, string);
			}
			else if(IsPlayerInRangeOfPoint(i, f_Radius / 8, f_playerPos[0], f_playerPos[1], f_playerPos[2])) {
				SendClientMessage(i, col2, string);
			}
			else if(IsPlayerInRangeOfPoint(i, f_Radius / 4, f_playerPos[0], f_playerPos[1], f_playerPos[2])) {
				SendClientMessage(i, col3, string);
			}
			else if(IsPlayerInRangeOfPoint(i, f_Radius / 2, f_playerPos[0], f_playerPos[1], f_playerPos[2])) {
				SendClientMessage(i, col4, string);
			}
			else if(IsPlayerInRangeOfPoint(i, f_Radius, f_playerPos[0], f_playerPos[1], f_playerPos[2])) {
				SendClientMessage(i, col5, string);
			}
		}
		//else SendClientMessage(i, col1, string);
	}
	return 1;
}

// ============================================================================
// ADMIN & STAFF HELPERS
// ============================================================================

stock GetAdminRankName(playerid) {
	new rank[24];
	switch(PlayerData[playerid][pAdmin]) {
		case ADMIN_HELPER: format(rank, sizeof(rank), "Helper");
		case ADMIN_MOD: format(rank, sizeof(rank), "Moderator");
		case ADMIN_GENERAL: format(rank, sizeof(rank), "Admin");
		case ADMIN_SENIOR: format(rank, sizeof(rank), "Senior Admin");
		case ADMIN_HEAD: format(rank, sizeof(rank), "Management");
		default: format(rank, sizeof(rank), "Player");
	}
	return rank;
}

stock SendStaffMessage(color, const str[], {Float,_}:...)
{
    static
        args,
        start,
        end,
        string[144]
    ;
    #emit LOAD.S.pri 8
    #emit STOR.pri args

    if(args > 8)
    {
        #emit ADDR.pri str
        #emit STOR.pri start

        for (end = start + (args - 8); end > start; end -= 4)
        {
            #emit LREF.pri end
            #emit PUSH.pri
        }
        #emit PUSH.S str
        #emit PUSH.C 144
        #emit PUSH.C string

        #emit LOAD.S.pri 8
        #emit ADD.C 4
        #emit PUSH.pri

        #emit SYSREQ.C format
        #emit LCTRL 5
        #emit SCTRL 4

        foreach (new i : Player)
        {
            if(PlayerData[i][pAdmin] >= 1) {
                SendClientMessageEx(i, color, "[STAFF MSG] "YELLOW_E"%s", string);
            }
        }
        return 1;
    }
    foreach (new i : Player)
    {
        if(PlayerData[i][pAdmin] >= 1/*|| pData[i][pHelper] >= 1*/) {
            SendClientMessageEx(i, color, "[STAFF MSG] "YELLOW_E"%s", string);
        }
    }
    return 1;
}

stock SendAdminMessage(color, const str[], {Float,_}:...)
{
    static
        args,
        start,
        end,
        string[144]
    ;
    #emit LOAD.S.pri 8
    #emit STOR.pri args

    if(args > 8)
    {
        #emit ADDR.pri str
        #emit STOR.pri start

        for (end = start + (args - 8); end > start; end -= 4)
        {
            #emit LREF.pri end
            #emit PUSH.pri
        }
        #emit PUSH.S str
        #emit PUSH.C 144
        #emit PUSH.C string

        #emit LOAD.S.pri 8
        #emit ADD.C 4
        #emit PUSH.pri

        #emit SYSREQ.C format
        #emit LCTRL 5
        #emit SCTRL 4

        foreach (new i : Player)
        {
            if(PlayerData[i][pAdmin] >= 1) {
				SendClientMessageEx(i, color, "[ADMIN MSG] "YELLOW_E"%s", string);
            }
        }
        return 1;
    }
    foreach (new i : Player)
    {
        if(PlayerData[i][pAdmin] >= 1) {
			SendClientMessageEx(i, color, "[ADMIN MSG] "YELLOW_E"%s", string);
        }
    }
    return 1;
}