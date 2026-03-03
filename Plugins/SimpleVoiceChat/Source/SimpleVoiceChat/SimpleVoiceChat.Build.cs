using UnrealBuildTool;

public class SimpleVoiceChat : ModuleRules
{
    public SimpleVoiceChat(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(new string[]
        {
            "Core",
            "CoreUObject",
            "Engine"
        });

        PrivateDependencyModuleNames.AddRange(new string[]
        {
            "OnlineSubsystem",
            "OnlineSubsystemUtils",
            "VoiceChat",
            "NetCore"
        });
    }
}
