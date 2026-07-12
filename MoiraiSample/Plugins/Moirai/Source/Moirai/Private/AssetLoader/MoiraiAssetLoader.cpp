// Fill out your copyright notice in the Description page of Project Settings.


#include "AssetLoader/MoiraiAssetLoader.h"

#include "Engine/Engine.h"
#include "Logging/MoiraiLogChannels.h"

UMoiraiAssetLoader& UMoiraiAssetLoader::Get()
{
	check(GEngine);

	if (UMoiraiAssetLoader* Singleton = Cast<UMoiraiAssetLoader>(GEngine->AssetManager))
	{
		return *Singleton;
	}

	UE_LOG(LogMoirai, Fatal, TEXT("Invalid AssetLoaderClassName in DefaultEngine.ini. It must be set to MoiraiAssetLoader!"));

	// Fatal error above prevents this from being called.
	return *NewObject<UMoiraiAssetLoader>();
}

#pragma region AsyncAssetLoading
FGuid UMoiraiAssetLoader::RequestLoadAssetAsync(const FSoftObjectPath& TargetToLoad, const FLoadAssetRequestCompletedEvent& OnRequestCompletedEvent)
{
	TSharedPtr<FStreamableHandle> Handle = StreamableManager.RequestAsyncLoad(TargetToLoad, FStreamableDelegate::CreateUObject(this, &UMoiraiAssetLoader::HandleAssetLoaded));
	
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

FGuid UMoiraiAssetLoader::RequestLoadAssetAsync(const FPrimaryAssetId& AssetId, const FLoadAssetRequestCompletedEvent& OnRequestCompletedEvent)
{
	TSharedPtr<FStreamableHandle> Handle = LoadPrimaryAsset(AssetId, TArray<FName>(), FStreamableDelegate::CreateUObject(this, &UMoiraiAssetLoader::HandleAssetLoaded));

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

FGuid UMoiraiAssetLoader::RequestLoadAssetsAsync(TArray<FSoftObjectPath> TargetsToLoad, const FLoadAssetRequestCompletedEvent& OnRequestCompletedEvent)
{
	TSharedPtr<FStreamableHandle> Handle = StreamableManager.RequestAsyncLoad(TargetsToLoad, FStreamableDelegate::CreateUObject(this, &UMoiraiAssetLoader::HandleAssetLoaded));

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

FGuid UMoiraiAssetLoader::RequestLoadAssetsAsync(TArray<FPrimaryAssetId> AssetIds, const FLoadAssetRequestCompletedEvent& OnRequestCompletedEvent)
{
	TSharedPtr<FStreamableHandle> Handle = LoadPrimaryAssets(AssetIds, TArray<FName>(), FStreamableDelegate::CreateUObject(this, &UMoiraiAssetLoader::HandleAssetLoaded));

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
