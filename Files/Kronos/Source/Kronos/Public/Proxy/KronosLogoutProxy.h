// Copyright 2022-2023 Horizon Games. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Net/OnlineBlueprintCallProxyBase.h"
#include "KronosLogoutProxy.generated.h"

UCLASS()
class KRONOS_API UKronosLogoutProxy : public UOnlineBlueprintCallProxyBase
{
	GENERATED_BODY()

public:

	/** Called when the logout was successful. */
	UPROPERTY(BlueprintAssignable)
	FEmptyOnlineDelegate OnSuccess;

	/** Called when there was an error during logout. */
	UPROPERTY(BlueprintAssignable)
	FEmptyOnlineDelegate OnFailure;

private:

	/** Delegate triggered when the logout request with the online subsystem is complete. */
	FDelegateHandle OnLogoutCompleteDelegateHandle;

public:

	/**
	 * Logout the user through the online subsystem.
	 *
	 * @param WorldContextObject The world context object in which this call is taking place.
	 */
	UFUNCTION(BlueprintCallable, Category = "Kronos|Identity", DisplayName = "Logout User", meta = (WorldContext = "WorldContextObject", BlueprintInternalUseOnly = "True"))
	static UKronosLogoutProxy* KronosLogoutUser(UObject* WorldContextObject);

	//~ Begin UOnlineBlueprintCallProxyBase Interface
	virtual void Activate() override;
	//~ End UOnlineBlueprintCallProxyBase Interface

private:

	/** Called when a logout request is complete. */
	virtual void OnLogoutComplete(int32 LocalUserNum, bool bWasSuccessful);
};
