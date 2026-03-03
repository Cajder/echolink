#include "SimpleVoiceChatSubsystem.h"

#include "VoiceChat.h"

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

    if (!VoiceUser)
    {
        VoiceUser = VoiceChat->CreateUser();
    }

    return VoiceUser != nullptr;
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

    LocalPlayerName = PlayerName;

    VoiceUser->Login(
        PlayerName,
        SimpleVoiceChat::DefaultCredentials,
        FOnVoiceChatLoginCompleteDelegate::CreateLambda([this](const FString& InPlayerName, const FVoiceChatResult& Result)
        {
            if (Result.IsSuccess())
            {
                bInitialized = true;
                LocalPlayerName = InPlayerName;
            }
            else
            {
                bInitialized = false;
            }
        })
    );

    return true;
}

void USimpleVoiceChatSubsystem::ShutdownVoiceChat()
{
    if (VoiceUser)
    {
        if (bIsTransmitting)
        {
            VoiceUser->SetAudioInputDeviceMuted(true);
            bIsTransmitting = false;
        }

        if (bInitialized)
        {
            VoiceUser->Logout(FOnVoiceChatLogoutCompleteDelegate::CreateLambda([this](const FString&, const FVoiceChatResult&)
            {
                bInitialized = false;
            }));
        }

        if (IVoiceChat* VoiceChat = IVoiceChat::Get())
        {
            VoiceChat->ReleaseUser(VoiceUser);
        }

        VoiceUser = nullptr;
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
    if (!VoiceUser)
    {
        return Devices;
    }

    const TArray<FVoiceChatDeviceInfo> InputDevices = VoiceUser->GetAvailableInputDeviceInfos();
    for (const FVoiceChatDeviceInfo& DeviceInfo : InputDevices)
    {
        FSimpleVoiceInputDevice Device;
        Device.DeviceId = DeviceInfo.Id;
        Device.DisplayName = DeviceInfo.DisplayName;
        Devices.Add(Device);
    }

    return Devices;
}

bool USimpleVoiceChatSubsystem::SetInputDevice(const FString& DeviceId)
{
    if (!VoiceUser)
    {
        return false;
    }

    VoiceUser->SetInputDeviceId(DeviceId);
    return true;
}

bool USimpleVoiceChatSubsystem::SetMicrophoneVolume(float Volume01)
{
    if (!VoiceUser)
    {
        return false;
    }

    VoiceUser->SetAudioInputVolume(FMath::Clamp(Volume01, 0.0f, 1.0f));
    return true;
}

bool USimpleVoiceChatSubsystem::JoinOrCreateLobbyChannel(const FString& ChannelName)
{
    if (!VoiceUser)
    {
        return false;
    }

    VoiceUser->JoinChannel(
        ChannelName,
        SimpleVoiceChat::DefaultCredentials,
        EVoiceChatChannelType::NonPositional,
        FOnVoiceChatChannelJoinCompleteDelegate::CreateLambda([](const FString&, const FString&, const FVoiceChatResult&)
        {
        }),
        TOptional<FVoiceChatChannel3dProperties>()
    );

    return true;
}

void USimpleVoiceChatSubsystem::LeaveLobbyChannel(const FString& ChannelName)
{
    if (!VoiceUser)
    {
        return;
    }

    VoiceUser->LeaveChannel(
        ChannelName,
        FOnVoiceChatChannelLeaveCompleteDelegate::CreateLambda([](const FString&, const FString&, const FVoiceChatResult&)
        {
        })
    );
}

bool USimpleVoiceChatSubsystem::StartTalking()
{
    if (!VoiceUser)
    {
        return false;
    }

    VoiceUser->SetAudioInputDeviceMuted(false);
    bIsTransmitting = true;
    return true;
}

void USimpleVoiceChatSubsystem::StopTalking()
{
    if (!VoiceUser)
    {
        return;
    }

    VoiceUser->SetAudioInputDeviceMuted(true);
    bIsTransmitting = false;
}
