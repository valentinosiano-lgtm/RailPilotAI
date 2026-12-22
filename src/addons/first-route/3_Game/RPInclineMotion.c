class RPInclineLeg
{
    float Start;
    float End;
    float BrakeDuration;
    ref array<float> Times;
    ref array<float> Positions;
    ref array<float> Speeds;

    float Duration() { return Times[Times.Count() - 1]; }

    void State(float elapsed, out float distance, out float speed)
    {
        if (elapsed <= 0) { distance = Start; speed = 0; return; }
        if (elapsed >= Duration()) { distance = End; speed = 0; return; }
        int left = 0;
        int right = Times.Count() - 1;
        while (right - left > 1)
        {
            int middle = (left + right) / 2;
            if (Times[middle] <= elapsed) left = middle;
            else right = middle;
        }
        float offset = elapsed - Times[left];
        float acceleration = (Speeds[right] - Speeds[left]) / (Times[right] - Times[left]);
        speed = Math.Max(0, Speeds[left] + acceleration * offset);
        distance = Positions[left] + 0.5 * (Speeds[left] + speed) * offset;
    }
};

class RPInclineMotion
{
    int Schema;
    ref array<ref RPInclineLeg> Legs;

    RPInclineLeg Find(float start, float endpoint)
    {
        foreach (RPInclineLeg leg : Legs)
            if (Math.AbsFloat(leg.Start - start) < 0.02 && Math.AbsFloat(leg.End - endpoint) < 0.02)
                return leg;
        return null;
    }
};
