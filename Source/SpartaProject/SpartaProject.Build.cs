// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class SpartaProject : ModuleRules
{
	public SpartaProject(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
	
		PublicDependencyModuleNames.AddRange(new string[] {
			"Core", // 엔진의 기본 기능
			"CoreUObject", // 주로 리플렉션 시스템
			"Engine", // 게임 엔진
			"InputCore", // 입력 시스템
			"EnhancedInput", // 향상된 입력 시스템
			"UMG" // UMG라는 모듈을 넣어줘야 HUD를 사용할 수 있다.
		});

		PrivateDependencyModuleNames.AddRange(new string[] {  });

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });
		
		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to 5the plugins section in your uproject file with the Enabled attribute set to true
	}
}
