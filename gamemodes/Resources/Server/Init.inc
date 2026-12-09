ServerInit() {
    SetGameModeText(SERVER_VERSION);
    ManualVehicleEngineAndLights();
    ShowPlayerMarkers(PLAYER_MARKERS_MODE_OFF);
    return 1;
}
