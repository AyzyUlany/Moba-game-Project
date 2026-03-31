// Copyright 2022-2023 Horizon Games. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Net/OnlineBlueprintCallProxyBase.h"
#include "KronosLoginProxy.generated.h"

class FUniqueNetId;

/**
 * Proxy object that is responsible for handling login requests.
 */
UCLASS()
class KRONOS_API UKronosLoginProxy : public UOnlineBlueprintCallProxyBase
{
	GENERATED_BODY()

public:

	/** Called when the login was successful. */
	UPROPERTY(BlueprintAssignable)
	FEmptyOnlineDelegate OnSuccess;

	/** Called when there was an error during login. */
	UPROPERTY(BlueprintAssignable)
	FEmptyOnlineDelegate OnFailure;

private:

	/** The world context object in which this call is taking place. */
	UObject* WorldContextObject;

	/** Login credentials type. */
	FString Type;

	/** Login credentials id. */
	FString Id;

	/** Login credentials token. */
	FString Token;

	/** Delegate triggered when the login request with the online subsystem is complete. */
	FDelegateHandle OnLoginCompleteDelegateHandle;

public:

	/**
	 * Login and authenticate the user through the online subsystem.
	 * Some online subsystems may login the user automatically when a session operation is requested (e.g. create/join session).
	 * 
	 * @param WorldContextObject The world context object in which this call is taking place.
	 * @param Type Login credentials type.
	 * @param Id Login credentials id.
	 * @param Token Login credentials token.
	 */
	UFUNCTION(BlueprintCallable, Category = "Kronos|Identity", DisplayName = "Login User", meta = (WorldContext = "WorldContextObject", BlueprintInternalUseOnly = "True"))
	static UKronosLoginProxy* KronosLoginUser(UObject* WorldContextObject, const FString& Type, const FString& Id, const FString& Token);

	//~ Begin UOnlineBlueprintCallProxyBase Interface
	virtual void Activate() override;
	//~ End UOnlineBlueprintCallProxyBase Interface

private:

	/** Called when a login request is complete. */
	virtual void OnLoginComplete(int32 LocalUserNum, bool bWasSuccessful, const FUniqueNetId& UserId, const FString& Error);
};
