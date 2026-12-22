class RP_ChristmasGiftStore : GiftBox_Large
{
    override void EEInit()
    {
        super.EEInit();
        SetInvisible(true);
        SetAllowDamage(false);
        if (GetGame().IsServer()) Open();
    }

    override void SetActions()
    {
        super.SetActions();
        RemoveAction(ActionUnpackGift);
    }

    override bool CanDisplayCargo() { return IsOpen(); }
    override bool CanPutInCargo(EntityAI parent) { return false; }
    override bool CanPutIntoHands(EntityAI parent) { return false; }
}

class RP_ChristmasFoodGiftStore : RP_ChristmasGiftStore {}
class RP_ChristmasMedicalGiftStore : RP_ChristmasGiftStore {}
class RP_ChristmasWarmthGiftStore : RP_ChristmasGiftStore {}
class RP_ChristmasToolsGiftStore : RP_ChristmasGiftStore {}

class RP_ChristmasGiftDisplay : GiftBox_Large
{
    override void SetActions() {}
    override bool IsInventoryVisible() { return false; }
    override bool IsDetectableByVicinityCone() { return false; }
    override bool DisableVicinityIcon() { return true; }
    override bool CanPutInCargo(EntityAI parent) { return false; }
    override bool CanPutIntoHands(EntityAI parent) { return false; }
}

modded class RP_ConvoyBox
{
    protected RP_ChristmasGiftDisplay m_RPChristmasDisplays[2];

    protected string RPChristmasGiftSlot(int index)
    {
        if (m_Slot == 2)
        {
            if (index == 0) return "RP_ChristmasFoodGift";
            return "RP_ChristmasMedicalGift";
        }
        if (m_Slot == 3)
        {
            if (index == 0) return "RP_ChristmasWarmthGift";
            return "RP_ChristmasToolsGift";
        }
        return "";
    }

    RP_ChristmasGiftStore RPChristmasGift(int index = 0)
    {
        string slotName = RPChristmasGiftSlot(index);
        if (slotName == "") return null;
        return RP_ChristmasGiftStore.Cast(FindAttachmentBySlotName(slotName));
    }

    RP_ChristmasGiftDisplay RPChristmasDisplay(int index = 0) { return m_RPChristmasDisplays[index]; }

    vector RPChristmasOffset(int index = 0)
    {
        vector offset = "-0.72 -0.49 2.8";
        if (index == 1) offset[0] = 0.72;
        vector bounds[2];
        RP_ChristmasGiftDisplay display = m_RPChristmasDisplays[index];
        if (display && display.GetCollisionBox(bounds))
        {
            vector bottom = bounds[0];
            offset[1] = offset[1] - bottom[1];
        }
        return offset;
    }

    override void Configure(int slot, float offset)
    {
        super.Configure(slot, offset);
        if (!GetGame().IsServer() || !m_RPChristmasEnabled) return;
        // The native slot is available here, after the wagon's EEInit.
        if (slot == 2)
        {
            array<string> food = {"TacticalBaconCan", "Rice", "SpaghettiCan", "SardinesCan", "PeachesCan", "Pajka"};
            array<string> medicine = {"BandageDressing", "TetracyclineAntibiotics", "CharcoalTablets", "Epinephrine",
                "SalineBagIV", "VitaminBottle", "PainkillerTablets", "Morphine", "DisinfectantSpray"};
            RPCreateChristmasGift(0, food);
            RPCreateChristmasGift(1, medicine);
        }
        else if (slot == 3)
        {
            array<string> warmth = {"WorkingGloves_Beige", "WoolGloves_ChristmasRed", "BeanieHat_Red", "Ushanka_Black", "Heatpack"};
            array<string> tools = {"CanOpener", "KitchenKnife", "SteakKnife"};
            RPCreateChristmasGift(0, warmth);
            RPCreateChristmasGift(1, tools);
        }
    }

    protected void RPCreateChristmasGift(int index, array<string> kinds)
    {
        if (RPChristmasGift(index)) return;
        string slotName = RPChristmasGiftSlot(index);
        int flags = ECE_IN_INVENTORY | ECE_NOLIFETIME | ECE_NOPERSISTENCY_WORLD | ECE_NOPERSISTENCY_CHAR;
        EntityAI gift = EntityAI.Cast(GetGame().CreateObjectEx(slotName + "Store", GetPosition(), flags));
        if (!gift) return;
        int slot = InventorySlots.GetSlotIdFromString(slotName);
        if (!GetInventory().TakeEntityAsTargetAttachmentEx(InventoryMode.LOCAL, this, gift, slot))
        {
            GetGame().ObjectDelete(gift);
            return;
        }

        foreach (string kind : kinds)
        {
            if (!RPChristmasGiftStock.Get().CanSpawn(gift.GetType() + "/" + kind)) continue;
            EntityAI item = gift.GetInventory().CreateEntityInCargo(kind);
            if (item) RPChristmasGiftTracking.Track(item, gift.GetType());
            else
                Print("[ChristmasGift] ERROR creating " + kind);
        }
        if (slotName == "RP_ChristmasToolsGift")
        {
            RPAddLoadedPistol(gift, "CZ75", "Mag_CZ75_15Rnd");
            RPAddLoadedPistol(gift, "FNX45", "Mag_FNX45_15Rnd");
        }
    }

    protected void RPAddLoadedPistol(EntityAI gift, string pistolType, string magazineType)
    {
        if (!RPChristmasGiftStock.Get().CanSpawn(gift.GetType() + "/" + pistolType)) return;
        Weapon_Base pistol = Weapon_Base.Cast(gift.GetInventory().CreateEntityInCargo(pistolType));
        if (!pistol)
        {
            Print("[ChristmasGift] ERROR creating " + pistolType);
            return;
        }
        Magazine magazine = pistol.SpawnAttachedMagazine(magazineType, WeaponWithAmmoFlags.CHAMBER);
        if (!magazine || pistol.IsChamberEmpty(0))
        {
            Print("[ChristmasGift] ERROR loading " + pistolType);
            GetGame().ObjectDelete(pistol);
            return;
        }
        magazine.ServerSetAmmoCount(magazine.GetAmmoMax());
        RPChristmasGiftTracking.Track(pistol, gift.GetType());
    }

    override bool CanReleaseAttachment(EntityAI attachment)
    {
        if (RP_ChristmasGiftStore.Cast(attachment)) return false;
        return super.CanReleaseAttachment(attachment);
    }

    override void Present(float clock, float dt)
    {
        super.Present(clock, dt);
        if (!m_RPChristmasEnabled || GetGame().IsDedicatedServer() || !FirstPresentationReady()) return;
        for (int index = 0; index < 2; index++) RPPresentChristmasGift(index);
    }

    protected void RPPresentChristmasGift(int index)
    {
        if (m_RPChristmasDisplays[index] || !RPChristmasGift(index)) return;
        RP_ChristmasGiftDisplay display = RP_ChristmasGiftDisplay.Cast(GetGame().CreateObjectEx(
            "RP_ChristmasGiftDisplay", GetPosition(), ECE_LOCAL | ECE_NOLIFETIME));
        if (!display) return;
        m_RPChristmasDisplays[index] = display;
        // The visual is a child in wagon space. The native inventory attachment
        // is the only object that owns loot.
        display.SetInvisible(false);
        display.SetPosition(RPChristmasOffset(index));
        display.SetOrientation(vector.Zero);
        AddChild(display, -1);
        Update();
    }

    override void EEDelete(EntityAI parent)
    {
        if (GetGame())
        {
            for (int index = 0; index < 2; index++)
            {
                RP_ChristmasGiftDisplay display = m_RPChristmasDisplays[index];
                if (!display) continue;
                RemoveChild(display);
                GetGame().ObjectDelete(display);
            }
        }
        super.EEDelete(parent);
    }
}
