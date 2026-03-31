// Copyright 2022-2023 Horizon Games. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Interfaces/OnlineIdentityInterface.h"
#include "KronosIdentitySubsystem.generated.h"

/**
 * Delegate triggered when the local player's login status is changed.
 *
 * @param OldLoginStatus The old login status.
 * @param NewLoginStatus The new login status.
 */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnKronosLoginStatusChanged, bool, OldLoginStatus, bool, NewLoginStatus);

/**
 * KronosIdentitySubsystem implements online identity interface related functions.
 */
UCLASS(DisplayName = "Kronos Identity")
class KRONOS_API UKronosIdentitySubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:

	/**
	 * Event when the local player's login status is changed.
	 * 
	 * @param OldLoginStatus The old login status.
	 * @param NewLoginStatus The new login status.
	 */
	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnKronosLoginStatusChanged OnLoginStatusChangedForLocalPlayer;

protected:

	/** Delegate triggered when a login request with the online subsystem is complete. */
	FOnLoginCompleteDelegate OnLoginCompleteDelegate;

	/** Delegate triggered when a logout request with the online subsystem is complete. */
	FOnLogoutCompleteDelegate OnLogoutCompleteDelegate;

	/** Delegate triggered when a player's login status changes. */
	FOnLoginStatusChangedDelegate OnLoginStatusChangedDelegate;

	/** Handle for login request complete delegate. */
	FDelegateHandle OnLoginCompleteDelegateHandle;

	/** Handle for logout request complete delegate. */
	FDelegateHandle OnLogoutCompleteDelegateHandle;

	/** Handle for login status changed delegate. */
	FDelegateHandle OnLoginStatusChangedDelegateHandle;

public:

	/**
	 * Login and authenticate the user through the online subsystem.
	 * NOTE: This operation is async.
	 *
	 * Some online subsystems may login the user automatically when a session operation is requested (e.g. create/join session).
	 *
	 * @return True if the login was requested successfully, false otherwise.
	 */
	virtual bool Login(const FOnlineAccountCredentials& AccountCredentials);

	/**
	 * Logout the user through the online subsystem.
	 * NOTE: This operation is async.
	 * 
	 * @return True if the logout was requested successfully, false otherwise.
	 */
	virtual bool Logout();

	/** @return The local player's nickname. */
	virtual FString GetPlayerNickname();

	/** @return Whether the user is currently logged in or not. */
	virtual bool IsLoggedIn() const;

protected:

	/** Called when a login request is complete. */
	virtual void OnLoginComplete(int32 LocalUserNum, bool bWasSuccessful, const FUniqueNetId& UserId, const FString& Error);

	/** Called when a logout request is complete. */
	virtual void OnLogoutComplete(int32 LocalUserNum, bool bWasSuccessful);

	/** Called when the login status is changed. */
	virtual void OnLoginStatusChanged(int32 LocalUserNum, ELoginStatus::Type OldStatus, ELoginStatus::Type NewStatus, const FUniqueNetId& NewId);

public:

	//~ Begin UGameInstanceSubsystem Interface
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;
	//~ End UGameInstanceSubsystem Interface
};
