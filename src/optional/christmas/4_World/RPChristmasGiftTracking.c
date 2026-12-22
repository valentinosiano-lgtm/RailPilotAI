class RPChristmasGiftTracking
{
    protected static ref map<EntityAI, string> s_Packs;

    static void Reset() { s_Packs = null; }

    static void Track(EntityAI item, string pack)
    {
        if (!s_Packs) s_Packs = new map<EntityAI, string>;
        s_Packs.Set(item, pack);
    }

    protected static string PackFor(EntityAI item)
    {
        string pack;
        if (s_Packs && item) s_Packs.Find(item, pack);
        return pack;
    }

    static string KeyFor(EntityAI item)
    {
        string pack = PackFor(item);
        if (pack == "") return "";
        return pack + "/" + item.GetType();
    }

    static void Moved(EntityAI item, EntityAI origin, EntityAI destination)
    {
        string pack = PackFor(item);
        if (pack == "") return;
        string key = pack + "/" + item.GetType();
        if (destination && destination.GetType() == pack)
        {
            RPChristmasGiftStock.Get().Record(key, RPChristmasGiftStock.RETURNED);
            return;
        }
        Man player;
        if (destination)
        {
            player = Man.Cast(destination);
            if (!player) player = destination.GetHierarchyRootPlayer();
        }
        if (player && player.GetIdentity())
        {
            RPChristmasGiftStock.Get().Record(key, RPChristmasGiftStock.COLLECTED);
            return;
        }
        if (origin && origin.GetType() == pack)
            RPChristmasGiftStock.Get().Record(key, RPChristmasGiftStock.LOST);
    }

    static void Deleted(EntityAI item, EntityAI parent)
    {
        string pack = PackFor(item);
        if (pack == "") return;
        s_Packs.Remove(item);
        EntityAI owner = item.GetHierarchyParent();
        if (!owner) owner = parent;
        if (owner && owner.GetType() == pack && !owner.IsSetForDeletion())
            RPChristmasGiftStock.Get().Record(pack + "/" + item.GetType(), RPChristmasGiftStock.LOST);
    }
}

modded class ItemBase
{
    override void EEItemLocationChanged(notnull InventoryLocation oldLoc, notnull InventoryLocation newLoc)
    {
        super.EEItemLocationChanged(oldLoc, newLoc);
        RPChristmasGiftTracking.Moved(this, oldLoc.GetParent(), newLoc.GetParent());
    }

    override void EEDelete(EntityAI parent)
    {
        RPChristmasGiftTracking.Deleted(this, parent);
        super.EEDelete(parent);
    }

    override void CombineItems(ItemBase other_item, bool use_stack_max = true)
    {
        string key = RPChristmasGiftTracking.KeyFor(other_item);
        super.CombineItems(other_item, use_stack_max);
        if (key == "" || (other_item && other_item.GetQuantity() > 0)) return;
        Man player = GetHierarchyRootPlayer();
        if (player && player.GetIdentity()) RPChristmasGiftStock.Get().Record(key, RPChristmasGiftStock.COLLECTED);
    }
}

modded class Weapon_Base
{
    override void EEItemLocationChanged(notnull InventoryLocation oldLoc, notnull InventoryLocation newLoc)
    {
        super.EEItemLocationChanged(oldLoc, newLoc);
        RPChristmasGiftTracking.Moved(this, oldLoc.GetParent(), newLoc.GetParent());
    }

    override void EEDelete(EntityAI parent)
    {
        RPChristmasGiftTracking.Deleted(this, parent);
        super.EEDelete(parent);
    }
}
