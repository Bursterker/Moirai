// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

#include "MoiraiAssetLoaderData.Generated.h"

USTRUCT()
struct FAssetLoadRequest
{
	GENERATED_BODY()

public:
	const FGuid& GetRequestId() const { return RequestId; }

	// Set a reference to the Id of the object that the request is loading.
	void SetLoadRequestId(FGuid ActiveLoadRequestId) { LoadRequestId = ActiveLoadRequestId; }
	FGuid GetLoadRequestId() const { return LoadRequestId; }

	bool operator==(const FAssetLoadRequest& Other) const { return RequestId == Other.GetRequestId(); }

protected:
	// The unique Id of this request.
	FGuid RequestId = FGuid();

	// The Id of an underlying system request.
	FGuid LoadRequestId = FGuid();
};