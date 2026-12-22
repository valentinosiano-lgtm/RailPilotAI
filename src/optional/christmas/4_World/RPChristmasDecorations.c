modded class RP_ConvoyUnit
{
    static const string RP_CHRISTMAS_ANCHOR = "rp_christmas_anchor";
    protected Entity m_RPChristmasLights;
    protected Entity m_RPChristmasUnlit;
    protected Object m_RPChristmasDriver;
    protected Object m_RPChristmasOtherDriver;
    protected RPConvoyNightLight m_RPChristmasCabLight;
    protected int m_RPChristmasRetryAt;
    protected bool m_RPChristmasLightsOn;
    protected bool m_RPChristmasEnabled;

    void RP_ConvoyUnit()
    {
        RegisterNetSyncVariableBool("m_RPChristmasEnabled");
    }

    override void Configure(int slot, float offset)
    {
        super.Configure(slot, offset);
        if (!GetGame().IsServer()) return;
        m_RPChristmasEnabled = RPChristmasEvent.IsEnabled();
        SetSynchDirty();
    }

    Object RPChristmasLights() { return m_RPChristmasLights; }
    Object RPChristmasDriver() { return m_RPChristmasDriver; }
    RPConvoyNightLight RPChristmasCabLight() { return m_RPChristmasCabLight; }

    override void Present(float clock, float dt)
    {
        super.Present(clock, dt);
        if (!m_RPChristmasEnabled || GetGame().IsDedicatedServer() || !m_HavePose || !m_ServiceEnabled) return;
        if (m_Slot == 0 || m_Slot == 5)
        {
            RPPresentChristmasCab(clock);
            return;
        }
        RPPresentChristmasLights();
    }

    protected void RPPresentChristmasLights()
    {
        int now = GetGame().GetTime();
        bool created;
        if (!m_RPChristmasLights || !m_RPChristmasUnlit)
        {
            if (now < m_RPChristmasRetryAt) return;
            string kind;
            if (RP_ConvoyBox.Cast(this)) kind = "RP_ChristmasBoxLights";
            else if (RP_ConvoyFlat.Cast(this)) kind = "RP_ChristmasFlatLights";
            else return;
            if (!m_RPChristmasLights) m_RPChristmasLights = RPAttachChristmasModel(kind, vector.Zero);
            if (!m_RPChristmasUnlit) m_RPChristmasUnlit = RPAttachChristmasModel(kind + "Off", vector.Zero);
            if (!m_RPChristmasLights || !m_RPChristmasUnlit)
            {
                m_RPChristmasRetryAt = now + 2000;
                return;
            }
            created = true;
        }

        // Use the same real-time phase on every wagon, including at a stop.
        bool lightsOn = now % 1600 < 1000;
        if (!created && lightsOn == m_RPChristmasLightsOn) return;
        m_RPChristmasLightsOn = lightsOn;
        m_RPChristmasLights.SetInvisible(!lightsOn);
        m_RPChristmasUnlit.SetInvisible(lightsOn);
    }

    protected Entity RPAttachChristmasModel(string kind, vector offset, float yaw = 0)
    {
        Entity model = Entity.Cast(GetGame().CreateObjectEx(kind, GetPosition(), ECE_LOCAL | ECE_NOLIFETIME));
        if (!model) return null;
        model.SetOrientation(Vector(yaw, 0, 0));
        if (model.MemoryPointExists(RP_CHRISTMAS_ANCHOR))
            offset -= model.ModelToWorld(model.GetMemoryPointPos(RP_CHRISTMAS_ANCHOR)) - model.GetPosition();
        model.SetPosition(offset);
        AddChild(model, -1);
        Update();
        return model;
    }

    protected void RPPresentChristmasCab(float clock)
    {
        RPConvoyRoute route = Route();
        if (!route) return;
        float distance;
        float speed;
        int direction;
        route.State(clock, distance, speed, direction);
        bool leading = m_Slot == RPConvoySpec.LeadingSlot(direction);
        // Match the native exhaust: prediction and server agree on the end.
        if (GetGame().IsMultiplayer()) leading = leading && m_Slot == m_LeadingSlot;
        if (!leading)
        {
            RPReleaseChristmasCab();
            return;
        }

        if ((!m_RPChristmasDriver || !m_RPChristmasOtherDriver) && GetGame().GetTime() >= m_RPChristmasRetryAt)
        {
            // Same centre pane on each side of the cab. The model faces +Z.
            if (!m_RPChristmasDriver)
                m_RPChristmasDriver = RPAttachChristmasModel("RP_ChristmasSnowman", "0.86 0.39 -3.32", 90);
            if (!m_RPChristmasOtherDriver)
                m_RPChristmasOtherDriver = RPAttachChristmasModel("RP_ChristmasSnowman", "-1.09 0.39 -3.32", -90);
            if (!m_RPChristmasDriver || !m_RPChristmasOtherDriver)
                m_RPChristmasRetryAt = GetGame().GetTime() + 2000;
        }

        bool night = GetGame().GetWorld().IsNight();
        if (GetGame().IsMultiplayer()) night = night && m_Night == 1;
        if (!night || (!m_RPChristmasDriver && !m_RPChristmasOtherDriver))
        {
            RPReleaseChristmasCabLight();
            return;
        }
        vector position = ModelToWorld("-0.12 1.47 -3.32");
        if (m_RPChristmasCabLight)
        {
            m_RPChristmasCabLight.SetPosition(position);
            return;
        }
        m_RPChristmasCabLight = RPConvoyNightLight.Cast(ScriptedLightBase.CreateLight(RPConvoyNightLight, position));
        if (m_RPChristmasCabLight) m_RPChristmasCabLight.Configure(false, true);
    }

    protected void RPReleaseChristmasCabLight()
    {
        if (!m_RPChristmasCabLight) return;
        m_RPChristmasCabLight.SetEnabled(false);
        m_RPChristmasCabLight.Destroy();
        m_RPChristmasCabLight = null;
    }

    protected void RPReleaseChristmasCab()
    {
        RPReleaseChristmasCabLight();
        RPRemoveChristmasObject(m_RPChristmasDriver);
        RPRemoveChristmasObject(m_RPChristmasOtherDriver);
        m_RPChristmasDriver = null;
        m_RPChristmasOtherDriver = null;
        m_RPChristmasRetryAt = 0;
    }

    protected void RPRemoveChristmasObject(Object model)
    {
        if (!model) return;
        RemoveChild(model);
        GetGame().ObjectDelete(model);
    }

    override void EEDelete(EntityAI parent)
    {
        if (GetGame())
        {
            RPReleaseChristmasCab();
            RPRemoveChristmasObject(m_RPChristmasLights);
            RPRemoveChristmasObject(m_RPChristmasUnlit);
        }
        super.EEDelete(parent);
    }
}
