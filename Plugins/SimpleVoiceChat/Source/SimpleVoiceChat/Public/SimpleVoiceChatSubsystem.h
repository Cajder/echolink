#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "SimpleVoiceChatSubsystem.generated.h"

class IVoiceChatUser;

USTRUCT(BlueprintType)
struct FSimpleVoiceInputDevice
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly, Category = "SimpleVoiceChat")
    FString DeviceId;

    UPROPERTY(BlueprintReadOnly, Category = "SimpleVoiceChat")
    FString DisplayName;

    UPROPERTY(BlueprintReadOnly, Category = "SimpleVoiceChat")
    bool bIsDefault = false;
};

UCLASS(BlueprintType)
class SIMPLEVOICECHAT_API USimpleVoiceChatSubsystem : public UGameInstanceSubsystem
{
    GENERATED_BODY()

public:
    virtual void Deinitialize() override;

    UFUNCTION(BlueprintCallable, Category = "SimpleVoiceChat")
    bool InitializeVoiceChatForPlayer(const FString& PlayerName);

    UFUNCTION(BlueprintCallable, Category = "SimpleVoiceChat")
    void ShutdownVoiceChat();

    UFUNCTION(BlueprintCallable, Category = "SimpleVoiceChat")
    TArray<FSimpleVoiceInputDevice> GetAvailableInputDevices() const;

    UFUNCTION(BlueprintCallable, Category = "SimpleVoiceChat")
    bool SetInputDevice(const FString& DeviceId);

    UFUNCTION(BlueprintCallable, Category = "SimpleVoiceChat")
    bool SetMicrophoneVolume(float Volume01);

    UFUNCTION(BlueprintCallable, Category = "SimpleVoiceChat")
    bool JoinOrCreateLobbyChannel(const FString& ChannelName);

    UFUNCTION(BlueprintCallable, Category = "SimpleVoiceChat")
    void LeaveLobbyChannel(const FString& ChannelName);

    UFUNCTION(BlueprintCallable, Category = "SimpleVoiceChat")
    bool StartTalking();

    UFUNCTION(BlueprintCallable, Category = "SimpleVoiceChat")
    void StopTalking();

private:
    bool EnsureVoiceUser();

private:
    TSharedPtr<IVoiceChatUser> VoiceUser;
    bool bInitialized = false;
    bool bIsTransmitting = false;
};
