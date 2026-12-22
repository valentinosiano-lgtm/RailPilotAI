class CfgPatches
{
    class RailPilot_Christmas
    {
        units[] = {"RP_ChristmasFoodGiftStore", "RP_ChristmasMedicalGiftStore", "RP_ChristmasWarmthGiftStore", "RP_ChristmasToolsGiftStore",
            "RP_ChristmasGiftDisplay", "RP_ChristmasBoxLights", "RP_ChristmasBoxLightsOff", "RP_ChristmasFlatLights", "RP_ChristmasFlatLightsOff", "RP_ChristmasSnowman"};
        weapons[] = {};
        requiredAddons[] = {"DZ_Gear_Camping", "DZ_Gear_Containers", "RailPilot_ConvoyCargo"};
    };
};
class CfgMods
{
    class RailPilotChristmas
    {
        name = "RailPilotAI Christmas Event";
        type = "mod";
        dependencies[] = {"Game", "World", "Mission"};
        class defs
        {
            class gameScriptModule { value = ""; files[] = {"RailPilot/Christmas/3_Game"}; };
            class worldScriptModule { value = ""; files[] = {"RailPilot/Christmas/4_World"}; };
            class missionScriptModule { value = ""; files[] = {"RailPilot/Christmas/5_Mission"}; };
        };
    };
};
class CfgSlots
{
    class Slot_RP_ChristmasFoodGift
    {
        name = "RP_ChristmasFoodGift";
        displayName = "Pacco di Natale - Cibo";
        ghostIcon = "set:dayz_inventory image:cat_common_cargo";
    };
    class Slot_RP_ChristmasMedicalGift
    {
        name = "RP_ChristmasMedicalGift";
        displayName = "Pacco di Natale - Medicine";
        ghostIcon = "set:dayz_inventory image:cat_common_cargo";
    };
    class Slot_RP_ChristmasWarmthGift
    {
        name = "RP_ChristmasWarmthGift";
        displayName = "Pacco di Natale - Calore";
        ghostIcon = "set:dayz_inventory image:cat_common_cargo";
    };
    class Slot_RP_ChristmasToolsGift
    {
        name = "RP_ChristmasToolsGift";
        displayName = "Pacco di Natale - Pistole e attrezzi";
        ghostIcon = "set:dayz_inventory image:cat_common_cargo";
    };
};
class CfgVehicles
{
    class HouseNoDestruct;
    class GiftBox_Large_1;
    class RP_ChristmasGiftDisplay : GiftBox_Large_1
    {
        scope = 1;
    };
    class RP_ChristmasGiftStore : GiftBox_Large_1
    {
        scope = 1;
        displayName = "Pacco regalo di Natale";
        itemsCargoSize[] = {10, 10};
        allowOwnedCargoManipulation = 1;
    };
    class RP_ChristmasFoodGiftStore : RP_ChristmasGiftStore
    {
        displayName = "Pacco di Natale - Cibo";
        inventorySlot[] = {"RP_ChristmasFoodGift"};
    };
    class RP_ChristmasMedicalGiftStore : RP_ChristmasGiftStore
    {
        displayName = "Pacco di Natale - Medicine";
        inventorySlot[] = {"RP_ChristmasMedicalGift"};
    };
    class RP_ChristmasWarmthGiftStore : RP_ChristmasGiftStore
    {
        displayName = "Pacco di Natale - Calore";
        inventorySlot[] = {"RP_ChristmasWarmthGift"};
    };
    class RP_ChristmasToolsGiftStore : RP_ChristmasGiftStore
    {
        displayName = "Pacco di Natale - Pistole e attrezzi";
        inventorySlot[] = {"RP_ChristmasToolsGift"};
    };
    class RP_ConvoyUnit;
    class RP_ConvoyBox : RP_ConvoyUnit
    {
        attachments[] = {"RP_ChristmasFoodGift", "RP_ChristmasMedicalGift", "RP_ChristmasWarmthGift", "RP_ChristmasToolsGift", "RP_ConvoyCargo"};
    };
    class RP_ChristmasBoxLights : HouseNoDestruct
    {
        scope = 1;
        model = "\RailPilot\Christmas\models\box_lights.p3d";
    };
    class RP_ChristmasFlatLights : HouseNoDestruct
    {
        scope = 1;
        model = "\RailPilot\Christmas\models\flat_lights.p3d";
    };
    class RP_ChristmasBoxLightsOff : RP_ChristmasBoxLights
    {
        model = "\RailPilot\Christmas\models\box_lights_off.p3d";
    };
    class RP_ChristmasFlatLightsOff : RP_ChristmasFlatLights
    {
        model = "\RailPilot\Christmas\models\flat_lights_off.p3d";
    };
    class RP_ChristmasSnowman : HouseNoDestruct
    {
        scope = 1;
        model = "\RailPilot\Christmas\models\snowman.p3d";
    };
};
