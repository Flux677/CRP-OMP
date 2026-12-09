#define MAX_DOORS 100
enum
{
    DOOR_TYPE_PUBLIC,
    DOOR_TYPE_ADMIN,
    DOOR_TYPE_FACTION
};

enum E_DATA_DOOR
{
    dID,
    dName[49],
    dSubLabel[65],
    dColour[10],
    dPickupModel,
	dLockedPickupModel,
    dMapIcon,
    dShowStatus,
    dLocked,
    dType,
    dFactionID,
    dAdminLevel,
    dAllowVehicle,
    Float:dExtPos[4], // [0]=X, [1]=Y, [2]=Z, [3]=FacingAngle
    dExtInterior,
    dExtVW,
    STREAMER_TAG_PICKUP:dExtPickup,
    STREAMER_TAG_3D_TEXT_LABEL:dExtLabel,
    STREAMER_TAG_MAP_ICON:dExtMapIcon,
    Float:dIntPos[4], // [0]=X, [1]=Y, [2]=Z, [3]=FacingAngle
    dIntInterior,
    dIntVW,
    STREAMER_TAG_PICKUP:dIntPickup,
    STREAMER_TAG_3D_TEXT_LABEL:dIntLabel
};

new DoorData[MAX_DOORS][E_DATA_DOOR],
    Iterator:Doors<MAX_DOORS>;