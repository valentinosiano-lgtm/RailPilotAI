class RPRandomHornSchedule
{
    static const float MIN_TRAVEL_SECONDS = 180;
    static const float MAX_TRAVEL_SECONDS = 420;
    protected float m_Remaining;

    void Reset()
    {
        m_Remaining = Math.RandomFloatInclusive(MIN_TRAVEL_SECONDS, MAX_TRAVEL_SECONDS);
    }

    bool Advance(float seconds, float speed)
    {
        if (seconds <= 0 || speed <= 1) return false;
        m_Remaining -= seconds;
        if (m_Remaining > 0) return false;
        Reset();
        return true;
    }
};
