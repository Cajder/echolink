#include "SimpleVoiceChatSubsystem.h"

#include "VoiceChat.h"
#include "VoiceChatResult.h"

namespace SimpleVoiceChat
{
    constexpr TCHAR DefaultCredentials[] = TEXT("unused");
}

void USimpleVoiceChatSubsystem::Deinitialize()
{
    ShutdownVoiceChat();
    Super::Deinitialize();
}

bool USimpleVoiceChatSubsystem::EnsureVoiceUser()
{
    IVoiceChat* VoiceChat = IVoiceChat::Get();
    if (!VoiceChat)
    {
        return false;
    }

    if (!VoiceChat->IsInitialized())
    {
        VoiceChat->Initialize();
    }

    if (!VoiceUser.IsValid())
    {
        VoiceUser = VoiceChat->CreateUser();
    }

    return VoiceUser.IsValid();
}

bool USimpleVoiceChatSubsystem::InitializeVoiceChatForPlayer(const FString& PlayerName)
{
    if (!EnsureVoiceUser())
    {
        return false;
    }

    if (bInitialized)
    {
        return true;
    }

    const FVoiceChatUserCredentials Credentials(
        PlayerName,
        SimpleVoiceChat::DefaultCredentials,
        SimpleVoiceChat::DefaultCredentials,
        SimpleVoiceChat::DefaultCredentials,
        SimpleVoiceChat::DefaultCredentials
    );

    FVoiceChatResult Result = VoiceUser->Login(PlayerName, Credentials);
    bInitialized = Result.IsSuccess();
    return bInitialized;
}

void USimpleVoiceChatSubsystem::ShutdownVoiceChat()
{
    if (VoiceUser.IsValid())
    {
        if (bIsTransmitting)
        {
            VoiceUser->StopRecording();
            bIsTransmitting = false;
        }

        if (bInitialized)
        {
            VoiceUser->Logout();
            bInitialized = false;
        }

        VoiceUser->Release();
        VoiceUser.Reset();
    }

    if (IVoiceChat* VoiceChat = IVoiceChat::Get())
    {
        if (VoiceChat->IsInitialized())
        {
            VoiceChat->Uninitialize();
        }
    }
}

TArray<FSimpleVoiceInputDevice> USimpleVoiceChatSubsystem::GetAvailableInputDevices() const
{
    TArray<FSimpleVoiceInputDevice> Devices;
    if (!VoiceUser.IsValid())
    {
        return Devices;
    }

    const TArray<FVoiceChatDeviceInfo> InputDevices = VoiceUser->GetAvailableInputDeviceInfos();
    for (const FVoiceChatDeviceInfo& DeviceInfo : InputDevices)
    {
        FSimpleVoiceInputDevice Device;
        Device.DeviceId = DeviceInfo.Id;
        Device.DisplayName = DeviceInfo.DisplayName;
        Device.bIsDefault = DeviceInfo.bIsDefault;
        Devices.Add(Device);
    }

    return Devices;
}

bool USimpleVoiceChatSubsystem::SetInputDevice(const FString& DeviceId)
{
    if (!VoiceUser.IsValid())
    {
        return false;
    }

    const FVoiceChatResult Result = VoiceUser->SetInputDeviceId(DeviceId);
    return Result.IsSuccess();
}

bool USimpleVoiceChatSubsystem::SetMicrophoneVolume(float Volume01)
{
    if (!VoiceUser.IsValid())
    {
        return false;
    }

    VoiceUser->SetAudioInputVolume(FMath::Clamp(Volume01, 0.0f, 1.0f));
    return true;
}

bool USimpleVoiceChatSubsystem::JoinOrCreateLobbyChannel(const FString& ChannelName)
{
    if (!VoiceUser.IsValid() || !bInitialized)
    {
        return false;
    }

    const FVoiceChatChannel3dProperties No3dProperties;
    const FVoiceChatResult Result = VoiceUser->JoinChannel(
        ChannelName,
        EVoiceChatChannelType::NonPositional,
        No3dProperties,
        SimpleVoiceChat::DefaultCredentials
    );

    return Result.IsSuccess();
}

void USimpleVoiceChatSubsystem::LeaveLobbyChannel(const FString& ChannelName)
{
    if (!VoiceUser.IsValid())
    {
        return;
    }

    VoiceUser->LeaveChannel(ChannelName);
}

bool USimpleVoiceChatSubsystem::StartTalking()
{
    if (!VoiceUser.IsValid() || !bInitialized)
    {
        return false;
    }

    const FVoiceChatResult Result = VoiceUser->StartRecording();
    bIsTransmitting = Result.IsSuccess();
    return bIsTransmitting;
}

void USimpleVoiceChatSubsystem::StopTalking()
{
    if (!VoiceUser.IsValid() || !bIsTransmitting)
    {
        return;
    }

    VoiceUser->StopRecording();
    bIsTransmitting = false;
}
