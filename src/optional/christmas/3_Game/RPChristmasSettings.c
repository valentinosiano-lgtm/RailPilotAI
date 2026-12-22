class RPChristmasSettings
{
    bool Enabled;
}

class RPChristmasEvent
{
    protected static const string SETTINGS = "$profile:RailPilotChristmas/Settings.json";
    protected static bool s_Enabled;

    static bool IsEnabled() { return s_Enabled; }

    // Only the server reads the profile. A missing file enables existing installations.
    static void Start()
    {
        s_Enabled = false;
        string error;
        RPChristmasSettings settings;
        if (!FileExist(SETTINGS))
        {
            MakeDirectory("$profile:RailPilotChristmas");
            // The engine serializer emits 1 for booleans. Keep the admin template in JSON boolean form.
            FileHandle handle = OpenFile(SETTINGS, FileMode.WRITE);
            if (handle == 0)
            {
                Print("[ChristmasEvent] ERROR creating Settings.json, event disabled");
                return;
            }
            FPrint(handle, "{ \"Enabled\": true }");
            CloseFile(handle);
        }

        if (!JsonFileLoader<RPChristmasSettings>.LoadFile(SETTINGS, settings, error) || !settings)
        {
            Print("[ChristmasEvent] ERROR reading Settings.json, event disabled: " + error);
            return;
        }
        s_Enabled = settings.Enabled;
        if (s_Enabled) Print("[ChristmasEvent] ON");
        else Print("[ChristmasEvent] OFF");
    }
}
