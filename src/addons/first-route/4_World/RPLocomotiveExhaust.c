modded class RPConvoyEffects
{
    protected ParticleSource m_Exhaust;

    ParticleSource ExhaustSource() { return m_Exhaust; }

    override void Update(Object loco, bool active, bool night, float speed, float cruise, float dt)
    {
        super.Update(loco, active, night, speed, cruise, dt);
        if (GetGame().IsDedicatedServer() || dt <= 0 || !active || m_Exhaust) return;

        // Centre of the square exhaust opening, just above the rim of each vanilla 742.
        vector outlet = "-0.116 2.18 -1.842";
        if (loco.GetType() == "RP_ConvoyRed742") outlet[1] = 2.20;
        m_Exhaust = ParticleManager.GetInstance().PlayOnObject(ParticleList.SMOKING_HELI_WRECK, loco, outlet, vector.Zero, true);
        if (m_Exhaust) m_Exhaust.SetParticleAutoDestroyFlags(ParticleAutoDestroyFlags.ALL);
    }

    override void Release()
    {
        if (m_Exhaust)
        {
            m_Exhaust.StopParticle();
            m_Exhaust = null;
        }
        super.Release();
    }
};
