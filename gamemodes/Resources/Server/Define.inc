//Server Konfigurasi
#define SERVER_NAME "Century Roleplay"
#define SERVER_VERSION "CRP v1.0"
#define SERVER_LANGUAGE "INDONESIA/ENGLISH"

//MYSQL 
#define MYSQL_HOST ""
#define MYSQL_USER "localhost"
#define MYSQL_PASS ""
#define MYSQL_DB ""

//
/*#define MAX_HOUSES 50
#define MAX_BUSINESS 50
#define MAX_VEHICLES 500
#define MAX_CHARACTERS 2*/
#define MAX_ATTEMPTS 3

//Macro
#define Function:%0(%1) forward %0(%1); public %0(%1)

//Konfigurasi Spawn Pos
#define SPAWN_POS_X 1742.98
#define SPAWN_POS_Y -1860.45
#define SPAWN_POS_Z 13.57
#define SPAWN_POS_A 0.0

//Message 
#define Servers(%1,%2) SendClientMessageEx(%1, ARWIN, "[SERVER]: "WHITE_E""%2)
#define Info(%1,%2) SendClientMessageEx(%1, ARWIN, "[INFO]: "WHITE_E""%2)
#define Vehicle(%1,%2) SendClientMessageEx(%1, ARWIN, "[VEHICLE]: "WHITE_E""%2)
#define Usage(%1,%2) SendClientMessage(%1, ARWIN , "[USAGE]: "WHITEP_E""%2)
#define Error(%1,%2) SendClientMessageEx(%1, COLOR_GREY3, ""RED_E"[ERROR]: "WHITE_E""%2)
#define AdminCMD(%1,%2) SendClientMessageEx(%1, COLOR_RED , "[AdmCmd]: "WHITEP_E""%2)
#define Gps(%1,%2) SendClientMessageEx(%1, COLOR_GREY3, ""COLOR_GPS"[GPS]: "WHITE_E""%2)
#define PermissionError(%0) SendClientMessage(%0, COLOR_RED, "[ERROR]: "WHITE_E"Kamu tidak memiliki akses untuk melakukan command ini!")