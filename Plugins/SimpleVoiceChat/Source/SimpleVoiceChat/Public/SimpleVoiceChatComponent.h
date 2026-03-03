#pragma once

#include "Components/ActorComponent.h"
#include "SimpleVoiceChatComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnVoiceStateChanged, bool, bNewVoiceEnabled);

UCLASS(ClassGroup=(Voice), meta=(BlueprintSpawnableComponent))
class SIMPLEVOICECHAT_API USimpleVoiceChatComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    USimpleVoiceChatComponent();

    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

    UFUNCTION(BlueprintCallable, Category = "SimpleVoiceChat")
    void SetPushToTalkEnabled(bool bEnabled);

    UFUNCTION(BlueprintCallable, Category = "SimpleVoiceChat")
    bool IsPushToTalkEnabled() const { return bPushToTalkEnabled; }

    UPROPERTY(BlueprintAssignable, Category = "SimpleVoiceChat")
    FOnVoiceStateChanged OnVoiceStateChanged;

protected:
    UFUNCTION(Server, Reliable)
    void ServerSetPushToTalkEnabled(bool bEnabled);

    UFUNCTION()
    void OnRep_PushToTalkEnabled();

private:
    UPROPERTY(ReplicatedUsing = OnRep_PushToTalkEnabled)
    bool bPushToTalkEnabled = false;
};
