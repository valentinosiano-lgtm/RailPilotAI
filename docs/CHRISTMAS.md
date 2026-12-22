# RailPilotAI Christmas Event

**@RailPilotChristmas** è il modulo stagionale per RailPilotAI. Sui due vagoni chiusi ci sono due pacchi fissati ciascuno, con griglie separate nel TAB. Il primo vagone porta cibo e medicine, il secondo vestiti e scaldamani da una parte, pistole, apriscatole e coltelli dall’altra.

I fili multicolore seguono il pianale e le fiancate dei vagoni chiusi. Le lampadine si accendono per un secondo e si spengono per poco più di mezzo secondo. Sulla motrice di testa si vedono due pupazzi, uno alla finestra centrale di ciascuna fiancata, rivolti verso l’esterno. All’inversione i pupazzi e la luce di cabina passano all’altra motrice.

## Attivazione

1. A server fermo, conserva il pacchetto base **@RailPilotAI** nella configurazione di avvio e aggiungi **@RailPilotChristmas** subito dopo il core nella lista **-mod**. Il modulo va caricato anche dai client.
2. Se il server verifica le firme, copia il file pubblico **.bikey** dalla cartella **keys** del modulo stagionale nella cartella delle chiavi server.
3. Riavvia il server e collega un client con gli stessi mod. L’orario segue la configurazione del server. La luce di cabina si accende di notte.

## Accendere o spegnere l’evento tramite JSON

Al primo avvio il server crea `RailPilotChristmas/Settings.json` nella directory indicata da `-profiles`. Il valore iniziale è `{ "Enabled": true }`. Per spegnere l’evento, arresta il server, salva questo contenuto nel file e riavvia.

```json
{ "Enabled": false }
```

Per riattivarlo imposta `true` e riavvia. Usa valori booleani senza virgolette. I client ricevono lo stato dal server. Con l’evento spento il treno conserva il carico ordinario e il registro dei regali resta fermo. Se il file è illeggibile o il JSON è errato, l’evento si disattiva. Cerca `[ChristmasEvent]` nel log degli script del server, correggi il file e riavvia. Se elimini il file, al riavvio il server ripristina il valore iniziale.

## Fine feste

1. Arresta il server e togli **@RailPilotChristmas** dalla lista **-mod** di server e client.
2. Avvia il server con la stessa base **@RailPilotAI**. Conserva il modulo in archivio per l’anno successivo.

Il registro dei pacchi è nel profilo server, in `RailPilotChristmas`, separato dai salvataggi del convoglio. All’avvio dopo una chiusura regolare viene reintegrato ogni singolo regalo raccolto da un giocatore. Dopo un crash i posti dei regali già raccolti restano vuoti. Un regalo rimesso nel suo pacco prima del riavvio è già conteggiato come presente. I doni prelevati sono oggetti vanilla e seguono la persistenza ordinaria dei giocatori.

## Server administrators

Load `@RailPilotAI` followed by `@RailPilotChristmas` on both the server and clients. For signature checks, copy the seasonal public key from `keys` to the server key directory. On first start the server creates `RailPilotChristmas/Settings.json` under `-profiles` with `{ "Enabled": true }`.

To keep the add-on installed between seasons, stop the server, set `{ "Enabled": false }` and restart. Set it back to `true` and restart to resume. The server sends the setting to clients. Invalid JSON disables the event. Check the server script log for `[ChristmasEvent]`. Deleting the settings file restores the enabled default on startup.

To remove the add-on for the season, stop the server and remove `@RailPilotChristmas` from both mod lists. Keep RailPilotAI and the server profile. Reinstall the add-on and check the setting before the next season. The gift ledger remains separate from train saves. A clean restart replenishes collected gifts. A crash preserves missing items.

## Sorgenti e provenienza

Il tracciato del filo e del pupazzo è originale e riproducibile con **prepare_christmas_models.py**. Le lampadine seguono la disposizione su superfici incrociate verificata sulla tenda media di DayZ e referenziano la texture **christmas_lights_string_ca.paa** e i quattro materiali accesi di **DZ_Gear_Camping**. Il pacco eredita modello e variante cromatica da **GiftBox_Large_1** in **DZ_Gear_Containers**. Modelli, texture e materiali vanilla di Bohemia Interactive restano nell’installazione DayZ.

## Build and verification

[RailPilotAI Christmas Event](https://steamcommunity.com/sharedfiles/filedetails/?id=3856818391) is a separate Workshop item. It requires the [core mod](https://steamcommunity.com/sharedfiles/filedetails/?id=3843571678). The five models in [the source directory](../src/optional/christmas/models) are generated from the included Python script. To reproduce them from the repository root with Python 3.10 or later, run

```sh
python tools/prepare_christmas_models.py src/optional/christmas/models
```

Pack `src/optional/christmas` as `christmas.pbo` with DayZ Tools Addon Builder. Use prefix `RailPilot\Christmas`, include `*.cpp`, `*.c` and `*.p3d`, and disable binarization. Sign modified packages with your own key.

| Distributed file | SHA-256 |
| --- | --- |
| `RailPilotChristmas-source.zip` | `853e46e23db4ed9a037259f905a57f853a52b7e466c185c00ca94749ab5e2586` |
| `christmas.pbo` | `f996634143727a315c784b89495f0e8352ee57363d44a17095db138e784f4fda` |
