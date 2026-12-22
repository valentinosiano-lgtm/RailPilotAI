class RPChristmasGiftStockState
{
    int Schema = 1;
    int Generation;
    bool Clean;
    ref array<string> Taken = new array<string>;
    ref array<string> Unavailable = new array<string>;
    string Checksum;
}

class RPChristmasGiftStock
{
    static const int RETURNED = 0;
    static const int COLLECTED = 1;
    static const int LOST = 2;
    protected static const string DIRECTORY = "$profile:RailPilotChristmas";
    protected static const string SLOT_A = "$profile:RailPilotChristmas/Stock.A.json";
    protected static const string SLOT_B = "$profile:RailPilotChristmas/Stock.B.json";
    protected static ref RPChristmasGiftStock s_Instance;

    protected ref RPChristmasGiftStockState m_State;
    protected string m_LastSlot;
    protected int m_Generation;
    protected bool m_Ready;
    protected bool m_Closing;

    static RPChristmasGiftStock Get()
    {
        if (!s_Instance) s_Instance = new RPChristmasGiftStock;
        return s_Instance;
    }

    void Start()
    {
        MakeDirectory(DIRECTORY);
        m_Ready = false;
        m_Closing = false;
        if (!Load())
        {
            Print("[ChristmasStock] ERROR no valid stock snapshot");
            return;
        }

        int refill;
        if (m_State.Clean)
        {
            refill = m_State.Taken.Count();
            m_State.Taken.Clear();
        }
        // Consume the clean shutdown before creating any objects. A later
        // unclean exit will find this running generation, not a refill permit.
        m_State.Clean = false;
        if (!Commit()) return;
        m_Ready = true;
        PrintFormat("[ChristmasStock] START refill=%1 taken=%2 unavailable=%3",
            refill, m_State.Taken.Count(), m_State.Unavailable.Count());
    }

    void StopTracking() { m_Closing = true; }

    void Finish()
    {
        if (!m_Ready) return;
        m_Ready = false;
        m_State.Clean = true;
        if (Commit()) Print("[ChristmasStock] CLEAN shutdown recorded");
    }

    bool CanSpawn(string key)
    {
        return m_Ready && !m_Closing && !Contains(m_State.Taken, key) && !Contains(m_State.Unavailable, key);
    }

    void Record(string key, int status)
    {
        if (!m_Ready || m_Closing) return;
        bool taken = Contains(m_State.Taken, key);
        bool unavailable = Contains(m_State.Unavailable, key);
        if (status == RETURNED && !taken && !unavailable) return;
        if (status == COLLECTED && taken) return;
        if (status == LOST && (taken || unavailable)) return;
        m_State.Taken.RemoveItem(key);
        m_State.Unavailable.RemoveItem(key);
        if (status == COLLECTED) m_State.Taken.Insert(key);
        if (status == LOST) m_State.Unavailable.Insert(key);
        Commit();
    }

    protected static bool Contains(array<string> list, string key) { return list.Find(key) != INDEX_NOT_FOUND; }

    protected bool Load()
    {
        m_LastSlot = "";
        m_Generation = 0;
        m_State = null;
        bool hasA = FileExist(SLOT_A);
        bool hasB = FileExist(SLOT_B);
        if (!hasA && !hasB)
        {
            m_State = new RPChristmasGiftStockState;
            return true;
        }

        RPChristmasGiftStockState a;
        RPChristmasGiftStockState b;
        bool validA = hasA && Read(SLOT_A, a);
        bool validB = hasB && Read(SLOT_B, b);
        if (!validA && !validB) return false;
        if (validA && validB && a.Generation == b.Generation && a.Checksum != b.Checksum) return false;
        if (validA && (!validB || a.Generation >= b.Generation))
        {
            m_State = a;
            m_LastSlot = SLOT_A;
        }
        else
        {
            m_State = b;
            m_LastSlot = SLOT_B;
        }
        m_Generation = m_State.Generation;
        if ((hasA && !validA) || (hasB && !validB))
        {
            // An incomplete newer generation could have consumed the permit.
            m_State.Clean = false;
            Print("[ChristmasStock] FALLBACK previous intact snapshot");
        }
        return true;
    }

    protected bool Commit()
    {
        m_State.Generation = m_Generation + 1;
        m_State.Checksum = Digest(m_State);
        if (m_State.Checksum == "") return false;
        string path = SLOT_A;
        if (m_LastSlot == SLOT_A) path = SLOT_B;
        string error;
        RPChristmasGiftStockState verified;
        bool saved = JsonFileLoader<RPChristmasGiftStockState>.SaveFile(path, m_State, error);
        if (!saved || !Read(path, verified) || verified.Checksum != m_State.Checksum)
        {
            Print("[ChristmasStock] ERROR stock snapshot write failed");
            return false;
        }
        m_Generation = m_State.Generation;
        m_LastSlot = path;
        return true;
    }

    protected bool Read(string path, out RPChristmasGiftStockState state)
    {
        string error;
        if (!JsonFileLoader<RPChristmasGiftStockState>.LoadFile(path, state, error)) return false;
        if (!state || state.Schema != 1 || state.Generation < 1 || !state.Taken || !state.Unavailable || state.Checksum == "") return false;
        return Digest(state) == state.Checksum;
    }

    protected string Digest(RPChristmasGiftStockState state)
    {
        string expected = state.Checksum;
        state.Checksum = "";
        string data;
        string error;
        bool serialized = JsonFileLoader<RPChristmasGiftStockState>.MakeData(state, data, error);
        state.Checksum = expected;
        if (!serialized) return "";
        return data.Hash().ToString();
    }
}

