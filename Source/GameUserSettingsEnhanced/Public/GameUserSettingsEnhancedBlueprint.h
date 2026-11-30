// Copyright (c) 2026 Krileon. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameUserSettings.h"

#include "GameUserSettingsEnhancedBlueprint.generated.h"

UENUM( BlueprintType )
enum class EGameUserSettingsEnhancedPriority : uint8
{
	Constructor,
	Scalability,
	GameSetting,
	ProjectSetting,
	SystemSettingsIni,
	DeviceProfile,
	GameOverride,
	ConsoleVariablesIni,
	Commandline,
	Code,
	Console
};

UCLASS( Blueprintable, BlueprintType )
class GAMEUSERSETTINGSENHANCED_API UGameUserSettingsEnhancedBlueprint : public UGameUserSettings
{
	GENERATED_BODY()

public:
	virtual void LoadSettings( bool bForceReload ) override;
	virtual void SaveSettings() override;
	virtual void ApplyNonResolutionSettings() override;
	virtual void SetToDefaults() override;
	virtual void ResetToCurrentSettings() override;
	virtual bool IsDirty() const override;
	virtual void ValidateSettings() override;
	virtual void RunHardwareBenchmark( int32 WorkScale, float CPUMultiplier, float GPUMultiplier ) override;
	virtual void ApplyHardwareBenchmarkResults() override;

	UFUNCTION( BlueprintCallable, Category = "Settings", meta = ( bCheckForCommandLineOverrides = true, ToolTip = "Checks if any settings are dirty before applying then saving them. Does nothing if settings are not dirty." ) )
	void ApplyDirtySettings( bool bCheckForCommandLineOverrides );

	UFUNCTION( BlueprintCallable, Category = "Settings", meta = ( ToolTip = "Checks if any Non Resolution settings are dirty before applying then saving them. Does nothing if settings are not dirty." ) )
	void ApplyDirtyNonResolutionSettings();

	UFUNCTION( BlueprintPure, Category = "Settings", meta = ( ToolTip = "Checks if any of the Non Resolution settings differ from the saved Config Values." ) )
	bool IsNonResolutionDirty() const;

	UFUNCTION( BlueprintPure, Category = "Settings", meta = ( ToolTip = "Checks if any of the Blueprint Variable Values differ from the saved Config Values." ) )
	bool IsBlueprintDirty() const;

	UFUNCTION( BlueprintCallable, Category = "Settings", meta = ( ToolTip = "Explicitly notifies the configuration that settings have changed." ) )
	void SetIsDirty( const bool IsDirty );

	UFUNCTION( BlueprintCallable, Category = "Settings|Console Variables" )
	bool GetBoolConsoleVariable( const FString& Variable ) const;

	UFUNCTION( BlueprintCallable, Category = "Settings|Console Variables", meta = ( ToolTip = "Sets a console variable at the given Priority. This is useful for ensuring proper CVar scope as Execute Console Command applies to global scope overriding everything. A CVar can only be changed by a Priority equal to or higher than the one that last set it." ) )
	void SetBoolConsoleVariable( const FString& Variable, const bool Value, const EGameUserSettingsEnhancedPriority Priority = EGameUserSettingsEnhancedPriority::GameSetting );

	UFUNCTION( BlueprintCallable, Category = "Settings|Console Variables" )
	int32 GetIntConsoleVariable( const FString& Variable ) const;

	UFUNCTION( BlueprintCallable, Category = "Settings|Console Variables", meta = ( ToolTip = "Sets a console variable at the given Priority. This is useful for ensuring proper CVar scope as Execute Console Command applies to global scope overriding everything. A CVar can only be changed by a Priority equal to or higher than the one that last set it." ) )
	void SetIntConsoleVariable( const FString& Variable, const int32 Value, const EGameUserSettingsEnhancedPriority Priority = EGameUserSettingsEnhancedPriority::GameSetting );

	UFUNCTION( BlueprintCallable, Category = "Settings|Console Variables" )
	float GetFloatConsoleVariable( const FString& Variable ) const;

	UFUNCTION( BlueprintCallable, Category = "Settings|Console Variables", meta = ( ToolTip = "Sets a console variable at the given Priority. This is useful for ensuring proper CVar scope as Execute Console Command applies to global scope overriding everything. A CVar can only be changed by a Priority equal to or higher than the one that last set it." ) )
	void SetFloatConsoleVariable( const FString& Variable, const float Value, const EGameUserSettingsEnhancedPriority Priority = EGameUserSettingsEnhancedPriority::GameSetting );

	UFUNCTION( BlueprintCallable, Category = "Settings|Console Variables" )
	FString GetStringConsoleVariable( const FString& Variable ) const;

	UFUNCTION( BlueprintCallable, Category = "Settings|Console Variables", meta = ( ToolTip = "Sets a console variable at the given Priority. This is useful for ensuring proper CVar scope as Execute Console Command applies to global scope overriding everything. A CVar can only be changed by a Priority equal to or higher than the one that last set it." ) )
	void SetStringConsoleVariable( const FString& Variable, const FString& Value, const EGameUserSettingsEnhancedPriority Priority = EGameUserSettingsEnhancedPriority::GameSetting );

	UFUNCTION( BlueprintCallable, Category = "Settings|Console Variables", meta = ( ToolTip = "Unsets a console variable at the given Priority, removing that value from the CVar history so its value is recalculated from the remaining lower priorities. This is the inverse of the Set Console Variable functions when using the same Priority. Does nothing if the variable does not exist." ) )
	void UnsetConsoleVariable( const FString& Variable, const EGameUserSettingsEnhancedPriority Priority = EGameUserSettingsEnhancedPriority::GameSetting );

	UFUNCTION( BlueprintCallable, Category = "Settings|UI", meta = ( ToolTip = "Sets the desired global UI (Slate) Application Scale. 1.0 is 100%." ) )
	void SetApplicationScale( const float Scale );

	UFUNCTION( BlueprintImplementableEvent, Category = "Settings|Event" )
	void OnLoadBlueprintSettings();

	UFUNCTION( BlueprintImplementableEvent, Category = "Settings|Event" )
	void OnSaveBlueprintSettings();

	UFUNCTION( BlueprintImplementableEvent, Category = "Settings|Event" )
	void OnApplyBlueprintSettings();

	UFUNCTION( BlueprintImplementableEvent, Category = "Settings|Event" )
	void OnResetBlueprintSettings();

	UFUNCTION( BlueprintImplementableEvent, Category = "Settings|Event" )
	void OnBenchmarkBlueprintSettings();

	UFUNCTION( BlueprintImplementableEvent, Category = "Settings|Event" )
	void OnApplyBenchmarkBlueprintSettings();

	UFUNCTION( BlueprintImplementableEvent, Category = "Settings|Event", meta = ( ToolTip = "Ideal for setting CVars as this event happens anytime settings are loaded or applied." ) )
	void OnApplyConsoleVariables();

protected:
	bool bIsDirty = false;

	static EConsoleVariableFlags ToConsoleVariableFlags( const EGameUserSettingsEnhancedPriority Priority );

	void LoadBlueprintSettings();
	void SaveBlueprintSettings();
	void ResetBlueprintSettings();
	void ValidateBlueprintSettings();
};