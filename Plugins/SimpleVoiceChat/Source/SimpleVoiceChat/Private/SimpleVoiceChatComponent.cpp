#include "SimpleVoiceChatComponent.h"

#include "GameFramework/PlayerController.h"
#include "Net/UnrealNetwork.h"

USimpleVoiceChatComponent::USimpleVoiceChatComponent()
{
    SetIsReplicatedByDefault(true);
}

void USimpleVoiceChatComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    DOREPLIFETIME(USimpleVoiceChatComponent, bPushToTalkEnabled);
}

void USimpleVoiceChatComponent::SetPushToTalkEnabled(bool bEnabled)
{
    if (GetOwnerRole() < ROLE_Authority)
    {
        ServerSetPushToTalkEnabled(bEnabled);
    }

    bPushToTalkEnabled = bEnabled;
    OnRep_PushToTalkEnabled();
}

void USimpleVoiceChatComponent::ServerSetPushToTalkEnabled_Implementation(bool bEnabled)
{
    bPushToTalkEnabled = bEnabled;
    OnRep_PushToTalkEnabled();
}

void USimpleVoiceChatComponent::OnRep_PushToTalkEnabled()
{
    if (APlayerController* OwnerController = Cast<APlayerController>(GetOwner()))
    {
        OwnerController->ToggleSpeaking(bPushToTalkEnabled);
    }

    OnVoiceStateChanged.Broadcast(bPushToTalkEnabled);
}
