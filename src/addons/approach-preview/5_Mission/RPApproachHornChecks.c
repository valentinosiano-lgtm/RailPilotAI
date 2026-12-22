class RPApproachHornChecks
{
    void Check(bool value, string label)
    {
        if (value) Print("[RailPilotApproach] PASS " + label);
        else Print("[RailPilotApproach] FAIL " + label);
    }

    void Run()
    {
        Check(GetGame().ConfigGetFloat("CfgSoundSets RP_ApproachIdle_SoundSet volumeFactor") == 1, "idle motor uses neutral vehicle gain");
        Check(GetGame().ConfigGetFloat("CfgSoundSets RP_ApproachSlow_SoundSet volumeFactor") == 1, "slow motor uses neutral vehicle gain");
        Check(GetGame().ConfigGetFloat("CfgSoundSets RP_ApproachCruise_SoundSet volumeFactor") == 1, "cruise motor uses neutral vehicle gain");
        Check(GetGame().ConfigGetFloat("CfgSoundSets RP_ApproachHorn_SoundSet volumeFactor") == 1, "horn keeps headroom at neutral gain");
        Check(GetGame().ConfigGetFloat("CfgSoundShaders RP_ApproachHorn_Shader range") == RPApproachHorn.Range(), "horn RPC uses the configured vehicle shader range");
        Check(GetGame().ConfigGetFloat("CfgSoundSets RP_ApproachHorn_SoundSet spatial") == 1, "distant horn remains a spatial world sound");
        string actual; string nativeSetting;
        GetGame().ConfigGetText("CfgSoundSets RP_ApproachHorn_SoundSet distanceFilter", actual);
        GetGame().ConfigGetText("CfgSoundSets Truck_01_Horn_Short_SoundSet distanceFilter", nativeSetting);
        Check(actual == nativeSetting, "horn inherits the native truck distance filter");
        GetGame().ConfigGetText("CfgSoundSets RP_ApproachHorn_SoundSet sound3DProcessingType", actual);
        GetGame().ConfigGetText("CfgSoundSets Truck_01_Horn_Short_SoundSet sound3DProcessingType", nativeSetting);
        Check(actual == nativeSetting && actual != "", "horn uses installed truck horn 3D processor");
        GetGame().ConfigGetText("CfgSoundSets RP_ApproachHorn_SoundSet volumeCurve", actual);
        Check(actual == "characterAttenuationCurve", "horn uses native truck attenuation");
        float nativeRange = GetGame().ConfigGetFloat("CfgSoundShaders Truck_01_Horn_Short_SoundShader range");
        vector origin = "100 0 100";
        vector edge = Vector(100 + nativeRange, 0, 100);
        vector beyond = Vector(101 + nativeRange, 0, 100);
        bool edgeIncluded = RPApproachHorn.InRange(origin, edge);
        bool beyondIncluded = RPApproachHorn.InRange(origin, beyond);
        Check(nativeRange > 0 && edgeIncluded && !beyondIncluded, "horn recipient boundary matches the installed truck horn");
        RPApproachHornGate gate = new RPApproachHornGate;
        Check(gate.Accept(7) && !gate.Accept(7) && !gate.Accept(6) && gate.Accept(8), "live horn plays first event once and rejects duplicate and stale delivery");
        RPApproachHornGate wrap = new RPApproachHornGate;
        Check(wrap.Accept(999999) && wrap.Accept(0) && !wrap.Accept(1000000) && !wrap.Accept(-1), "horn handles sequence rollover and rejects invalid values");
        ScriptReadWriteContext buffer = new ScriptReadWriteContext;
        ParamsWriteContext writer = buffer.GetWriteContext();
        writer.Write(RPApproachHorn.SCHEMA); writer.Write(12); writer.Write(Vector(4854,6,2149));
        int sequence; vector position;
        bool decoded = RPApproachHorn.ReadEvent(buffer.GetReadContext(), sequence, position);
        Check(decoded && sequence == 12 && vector.Distance(position, "4854 6 2149") < 0.001, "global horn payload round-trips without a train object");
        ScriptReadWriteContext malformed = new ScriptReadWriteContext;
        writer = malformed.GetWriteContext(); writer.Write(999);
        Check(!RPApproachHorn.ReadEvent(malformed.GetReadContext(), sequence, position), "horn rejects incompatible event schema");
    }
};

modded class MissionServer
{
    override void OnMissionStart()
    {
        super.OnMissionStart();
        RPApproachHornChecks checks = new RPApproachHornChecks;
        checks.Run();
    }
};
