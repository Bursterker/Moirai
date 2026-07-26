// Fill out your copyright notice in the Description page of Project Settings.


#include "AssetLoader/MoiraiAssetLoader.h"

#include "Engine/AssetManager.h"
#include "Engine/Engine.h"

#include "Logging/MoiraiLogChannels.h"

UMoiraiAssetLoader* UMoiraiAssetLoader::Get()
{
	check(GEngine);
	
	UMoiraiAssetLoader* const AssetLoader = GEngine->GetEngineSubsystem<UMoiraiAssetLoader>();

	ensureAlwaysMsgf(IsValid(AssetLoader), TEXT("%s: AssetLoader is invalid!"), *FString(__FUNCTION__));

	return AssetLoader;
}

void UMoiraiAssetLoader::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	AssetManager = GEngine->AssetManager;
}

void UMoiraiAssetLoader::Deinitialize()
{
	AssetManager.Reset();

	Super::Deinitialize();
}

#pragma region AsyncAssetLoading
FGuid UMoiraiAssetLoader::RequestLoadAssetASync(const FSoftObjectPath& TargetToLoad, const FLoadAssetRequestCompletedEvent& OnRequestCompletedEvent)
{
	TSharedPtr<FStreamableHandle> Handle = AssetManager->GetStreamableManager().RequestAsyncLoad(TargetToLoad, FStreamableDelegate::CreateUObject(this, &UMoiraiAssetLoader::HandleAssetLoaded));
	
	if (!Handle.IsValid())
	{
		UE_LOG(LogMoirai, Fatal, TEXT("%s: Request failed: Could not start loading the asset!"), *FString(__FUNCTION__));
		return FGuid();
	}

	FLoadAssetRequest Request = FLoadAssetRequest();
	Request.AssetHandle = Handle;
	Request.RequestCompletedEvent = OnRequestCompletedEvent;

	LoadRequests.Add(Request);

	return Request.GetRequestId();
}

FGuid UMoiraiAssetLoader::RequestLoadAssetASync(const FPrimaryAssetId& AssetId, const FLoadAssetRequestCompletedEvent& OnRequestCompletedEvent)
{
	TSharedPtr<FStreamableHandle> Handle = AssetManager->LoadPrimaryAsset(AssetId, TArray<FName>(), FStreamableDelegate::CreateUObject(this, &UMoiraiAssetLoader::HandleAssetLoaded));

	if (!Handle.IsValid())
	{
		UE_LOG(LogMoirai, Fatal, TEXT("%s: Request failed: Could not start loading the asset!"), *FString(__FUNCTION__));
		return FGuid();
	}

	FLoadAssetRequest Request = FLoadAssetRequest();
	Request.AssetHandle = Handle;
	Request.RequestCompletedEvent = OnRequestCompletedEvent;

	LoadRequests.Add(Request);

	return Request.GetRequestId();
}

FGuid UMoiraiAssetLoader::RequestLoadAssetsASync(TArray<FSoftObjectPath> TargetsToLoad, const FLoadAssetRequestCompletedEvent& OnRequestCompletedEvent)
{
	TSharedPtr<FStreamableHandle> Handle = AssetManager->GetStreamableManager().RequestAsyncLoad(TargetsToLoad, FStreamableDelegate::CreateUObject(this, &UMoiraiAssetLoader::HandleAssetLoaded));

	if (!Handle.IsValid())
	{
		UE_LOG(LogMoirai, Fatal, TEXT("%s: Request failed: Could not start loading the asset!"), *FString(__FUNCTION__));
		return FGuid();
	}

	FLoadAssetRequest Request = FLoadAssetRequest();
	Request.AssetHandle = Handle;
	Request.RequestCompletedEvent = OnRequestCompletedEvent;

	LoadRequests.Add(Request);

	return Request.GetRequestId();
}

FGuid UMoiraiAssetLoader::RequestLoadAssetsASync(TArray<FPrimaryAssetId> AssetIds, const FLoadAssetRequestCompletedEvent& OnRequestCompletedEvent)
{
	TSharedPtr<FStreamableHandle> Handle = AssetManager->LoadPrimaryAssets(AssetIds, TArray<FName>(), FStreamableDelegate::CreateUObject(this, &UMoiraiAssetLoader::HandleAssetLoaded));

	if (!Handle.IsValid())
	{
		UE_LOG(LogMoirai, Fatal, TEXT("%s: Request failed: Could not start loading the asset!"), *FString(__FUNCTION__));
		return FGuid();
	}

	FLoadAssetRequest Request = FLoadAssetRequest();
	Request.AssetHandle = Handle;
	Request.RequestCompletedEvent = OnRequestCompletedEvent;

	LoadRequests.Add(Request);

	return Request.GetRequestId();
}

void UMoiraiAssetLoader::CancelRequest(const FGuid& RequestId)
{
	for (auto It = LoadRequests.CreateIterator(); It; ++It)
	{
		FLoadAssetRequest& CurrentRequest = LoadRequests[It.GetIndex()];

		if (CurrentRequest.GetRequestId() == RequestId)
		{
			CurrentRequest.AssetHandle.Get()->CancelHandle();

			It.RemoveCurrent();
		}
	}

}

void UMoiraiAssetLoader::HandleAssetLoaded()
{
	for (auto It = LoadRequests.CreateIterator(); It; ++It)
	{
		FLoadAssetRequest& CurrentRequest = LoadRequests[It.GetIndex()];

		if (CurrentRequest.AssetHandle->HasLoadCompleted())
		{
			// Notify the requester that the asset is loaded.
			CurrentRequest.RequestCompletedEvent.Broadcast(CurrentRequest.GetRequestId(), CurrentRequest.AssetHandle);

			It.RemoveCurrent();
		}
	}
}
#pragma endregion
