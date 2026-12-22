class RPInclineRecovery
{
    protected static float DistanceInPhase(RPConvoyRoute route, float clock, int phase, int heading, float position)
    {
        float distance;
        float speed;
        int direction;
        route.State(clock, distance, speed, direction);
        if (RPFirstRecoveryPhases.At(route, clock) != phase || direction != heading) return 1e6;
        return Math.AbsFloat(distance - position);
    }

    static bool FindClock(RPConvoyRoute previous, RPConvoyRoute current, float previousClock, out float clock)
    {
        int phase = RPFirstRecoveryPhases.At(previous, previousClock);
        float position;
        float speed;
        int direction;
        previous.State(previousClock, position, speed, direction);
        float begin = RPFirstRecoveryPhases.Begin(current, phase);
        float elapsed = previousClock - RPFirstRecoveryPhases.Begin(previous, phase);
        clock = begin + elapsed;
        float error = DistanceInPhase(current, clock, phase, direction, position);
        if (speed == 0) return error <= 0.02;
        if (error <= 0.001) return true;

        // Search only this phase. The same rail distance can occur in two phases.
        float low = begin;
        float high = RPFirstRecoveryPhases.Begin(current, phase + 1);
        if (high <= low) return false;
        for (int step = 0; step < 32; step++)
        {
            float middle = (low + high) / 2;
            if (middle == low || middle == high) break;
            float distance;
            float unusedSpeed;
            int unusedDirection;
            current.State(middle, distance, unusedSpeed, unusedDirection);
            if ((distance - position) * direction < 0) low = middle;
            else high = middle;
        }
        float lowError = DistanceInPhase(current, low, phase, direction, position);
        float highError = DistanceInPhase(current, high, phase, direction, position);
        clock = low;
        if (highError < lowError) clock = high;
        return Math.Min(lowError, highError) <= 0.02;
    }
};
