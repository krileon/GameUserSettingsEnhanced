// Copyright (c) 2026 Krileon. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameUserSettings.h"

#include "GameUserSettingsEnhancedBlueprint.generated.h"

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
	void SetIsDirty( bool IsDirty );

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

protected:
	bool bIsDirty = false;

	void LoadBlueprintSettings();
	void SaveBlueprintSettings();
	void ResetBlueprintSettings();
	void ApplyBlueprintSettings();
	void ValidateBlueprintSettings();

	UPROPERTY( EditAnywhere, Category = "Settings", meta = ( GetKeyOptions = "GetBlueprintVariableOptions", ToolTip = "Select the Blueprint Variable to map into a Console Variable that will be set using CVar." ) )
	TMap<FString, FString> ConsoleVariables;

	UFUNCTION()
	TArray<FString> GetBlueprintVariableOptions() const;
};
