# SimpleVoiceChat (UE 5.5.4)

Minimalny plugin C++ do Unreal Engine 5.5.4 z trzema funkcjami:

1. wybór urządzenia mikrofonu (input device),
2. zmiana głośności mikrofonu,
3. działanie w multiplayer (replikowane push-to-talk + Voice Chat API).

## Co dostajesz

- `USimpleVoiceChatSubsystem` (`GameInstanceSubsystem`) do obsługi Voice Chat API:
  - `InitializeVoiceChatForPlayer(PlayerName)`
  - `GetAvailableInputDevices()`
  - `SetInputDevice(DeviceId)`
  - `SetMicrophoneVolume(0..1)`
  - `JoinOrCreateLobbyChannel(ChannelName)`
  - `StartTalking()` / `StopTalking()`
- `USimpleVoiceChatComponent` (`ActorComponent`) do multiplayer push-to-talk:
  - `SetPushToTalkEnabled(bool)` (RPC + replikacja)
  - event `OnVoiceStateChanged`

## Instalacja

1. Skopiuj folder `Plugins/SimpleVoiceChat` do projektu UE.
2. W `.uproject` upewnij się, że plugin jest włączony.
3. W `DefaultEngine.ini` ustaw podstawową konfigurację voice:

```ini
[Voice]
bEnabled=true

[OnlineSubsystem]
bHasVoiceEnabled=true

[/Script/Engine.GameSession]
bRequiresPushToTalk=true
```

## Użycie (Blueprint/C++)

### 1) Inicjalizacja

- Pobierz `SimpleVoiceChatSubsystem` z `GameInstance`.
- `InitializeVoiceChatForPlayer` odpala login asynchronicznie (przez delegate), więc pełna gotowość voice następuje chwilę po wywołaniu.
- Wywołaj `InitializeVoiceChatForPlayer` z unikalną nazwą gracza.
- Wywołaj `JoinOrCreateLobbyChannel("Lobby")`.

### 2) Wybór urządzenia input

- Wywołaj `GetAvailableInputDevices`.
- Wyświetl listę `DisplayName`.
- Po wyborze użyj `SetInputDevice(DeviceId)`.

### 3) Głośność mikrofonu

- Podłącz slider 0..1 do `SetMicrophoneVolume`.

### 4) Multiplayer push-to-talk

- Dodaj `SimpleVoiceChatComponent` do `PlayerController`.
- Na wciśnięcie klawisza push-to-talk:
  - `SetPushToTalkEnabled(true)`.
- Na puszczenie:
  - `SetPushToTalkEnabled(false)`.

## Ważne

- Realna transmisja multiplayer zależy od backendu voice (EOS/Steam/inny provider) i poprawnego logowania użytkownika do tego backendu.
- Ten plugin zapewnia gotową warstwę API i replikowany flow push-to-talk po stronie gry.
