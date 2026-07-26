// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/EngineSubsystem.h"

#include "MoiraiAssetLoader.generated.h"

struct FStreamableManager;
struct FStreamableHandle;

class UAssetManager;

DECLARE_EVENT_TwoParams(UMoiraiAssetLoader, FLoadAssetRequestCompletedEvent, FGuid /*RequestId*/, TSharedPtr<FStreamableHandle> /*LoadedAsset*/);

USTRUCT()
struct FLoadAssetRequest
{
	GENERATED_BODY()

public:
	TSharedPtr<FStreamableHandle> AssetHandle = nullptr;
	FLoadAssetRequestCompletedEvent RequestCompletedEvent;

	const FGuid& GetRequestId() const { return UniqueId; }

private:
	FGuid UniqueId = FGuid::NewGuid();
};

/**
 * 
 */
UCLASS()
class MOIRAI_API UMoiraiAssetLoader : public UEngineSubsystem
{
	GENERATED_BODY()
	
public:
	// Returns the AssetLoader singleton object.
	static UMoiraiAssetLoader* Get();
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

#pragma region AsyncAssetLoading
public:
	/*
	* Loads an asset and calls event when completed.
	* Return: the unique ID of the request.	
	*/
	FGuid RequestLoadAssetASync(const FSoftObjectPath& TargetToLoad, const FLoadAssetRequestCompletedEvent& OnRequestCompletedEvent);
	FGuid RequestLoadAssetASync(const FPrimaryAssetId& AssetId, const FLoadAssetRequestCompletedEvent& OnRequestCompletedEvent);
	FGuid RequestLoadAssetsASync(TArray<FSoftObjectPath> TargetsToLoad, const FLoadAssetRequestCompletedEvent& OnRequestCompletedEvent);
	FGuid RequestLoadAssetsASync(TArray<FPrimaryAssetId> AssetIds, const FLoadAssetRequestCompletedEvent& OnRequestCompletedEvent);

	// Cancels the request matching the RequestId.
	void CancelRequest(const FGuid& RequestId);

protected:
	// Callback to when any asset is loaded.
	void HandleAssetLoaded();

	TArray<FLoadAssetRequest> LoadRequests;

private:
	TWeakObjectPtr<UAssetManager> AssetManager;
#pragma endregion
};
