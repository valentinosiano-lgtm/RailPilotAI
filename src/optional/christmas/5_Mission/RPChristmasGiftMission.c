modded class MissionServer
{
    override void OnMissionStart()
    {
        RPChristmasGiftTracking.Reset();
        RPChristmasEvent.Start();
        if (RPChristmasEvent.IsEnabled()) RPChristmasGiftStock.Get().Start();
        super.OnMissionStart();
    }

    override void OnMissionFinish()
    {
        bool active = RPChristmasEvent.IsEnabled();
        if (active) RPChristmasGiftStock.Get().StopTracking();
        super.OnMissionFinish();
        if (active) RPChristmasGiftStock.Get().Finish();
        RPChristmasGiftTracking.Reset();
    }
}
