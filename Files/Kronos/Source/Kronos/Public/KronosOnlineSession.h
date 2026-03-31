// Copyright 2022-2023 Horizon Games. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/OnlineSession.h"
#include "KronosTypes.h"
#include "Interfaces/OnlineSessionInterface.h"
#include "KronosOnlineSession.generated.h"

/**
 * Delegate triggered when a game session's settings have been updated.
 */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnUpdateKronosMatchComplete, bool, bWasSuccessful);

/**
 * Delegate triggered when a party session's settings have been updated.
 */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnUpdateKronosPartyComplete, bool, bWasSuccessful);

/**
 * KronosOnlineSession implements online service related utility functions and handles matchmaking end states.
 * This class is also responsible for handling follow party requests, and disconnects from online matches.
 *
 * OnlineSession classes in general are designed to be managers for online services.
 * They are automatically spawned and managed by the GameInstance class. Think about them as game instance subsystems.
 *
 * To minimize dependencies, some functions (e.g. traveling to session) that are better suited for the GameInstance class are implemented here instead.
 * For more information, check out the KronosGameInstance class.
 *
 * @see UKronosGameInstance
 */
UCLASS(Blueprintable, BlueprintType)
class KRONOS_API UKronosOnlineSession : public UOnlineSession
{
	GENERATED_BODY()

public:

	/** Default constructor. */
	UKronosOnlineSession(const FObjectInitializer& ObjectInitializer);

public:

	/**
	 * Event when a game session's settings have been updated.
	 */
	UPROPERTY(BlueprintAssignable)
	FOnUpdateKronosMatchComplete OnKronosMatchUpdated;

	/**
	 * Event when a party session's settings have been updated.
	 */
	UPROPERTY(BlueprintAssignable)
	FOnUpdateKronosPartyComplete OnKronosPartyUpdated;

protected:

	/** Handle used to delay travel to session calls. */
	FTimerHandle TimerHandle_TravelToSession;

	/** Whether we are currently cleaning up a session after a disconnect. */
	bool bHandlingCleanup;

protected:

	/** Delegate triggered when a session is updated. */
	FOnUpdateSessionCompleteDelegate OnUpdateSessionCompleteDelegate;

	/** Delegate triggered when a session is cleaned up after a disconnect. */
	FOnDestroySessionCompleteDelegate OnCleanupSessionCompleteDelegate;

	/** Delegate triggered when the user accepts a session invitation. */
	FOnSessionUserInviteAcceptedDelegate OnSessionUserInviteAcceptedDelegate;

	/** Handle for update session complete delegate. */
	FDelegateHandle OnUpdateSessionCompleteDelegateHandle;

	/** Handle for cleanup session completion delegate. */
	FDelegateHandle OnCleanupSessionCompleteDelegateHandle;

	/** Handle for session invitation accepted delegate. */
	FDelegateHandle OnSessionUserInviteAcceptedDelegateHandle;

public:

	/** Get the current state of a session. Can be used to check if a session exists or not. */
	virtual EOnlineSessionState::Type GetSessionState(const FName SessionName) const;

	/** Get the current configuration of an existing session. */
	virtual bool GetSessionSettings(const FName SessionName, FKronosSessionSettings& OutSessionSettings);

	/** Get a specific session setting from an existing session. */
	template<typename ValueType>
	bool GetSessionSetting(const FName SessionName, const FName Key, ValueType& OutValue);

	/**
	 * Updates the configuration of an existing session.
	 * NOTE: This operation is async.
	 *
	 * Do NOT attempt to update a session while it is brand new (created / joined in the current frame).
	 * Otherwise you may experience weird issues. (E.g. the session cannot be found by others).
	 *
	 * @param SessionName The name of the session to update.
	 * @param InSessionSettings The updated session settings.
	 * @param bShouldRefreshOnlineData Whether to submit the data to the backend or not.
	 * @param InExtraSessionSettings List of session settings to update on the session.
	 *
	 * @return True if the update was requested successfully, false otherwise.
	 */
	virtual bool UpdateSession(const FName SessionName, const FKronosSessionSettings& InSessionSettings, const bool bShouldRefreshOnlineData = true, const TArray<FKronosSessionSetting>& InExtraSessionSettings = TArray<FKronosSessionSetting>());

	/** Register the player as being part of the session. */
	virtual bool RegisterPlayer(const FName SessionName, const FUniqueNetIdRepl& PlayerId, const bool bWasFromInvite);

	/** Register the given players as being part of the session. */
	virtual bool RegisterPlayers(const FName SessionName, const TArray<FUniqueNetIdRepl>& PlayerIds);

	/** Unregister the player from the session. */
	virtual bool UnregisterPlayer(const FName SessionName, const FUniqueNetIdRepl& PlayerId);

	/** Unregister the given players from the session. */
	virtual bool UnregisterPlayers(const FName SessionName, const TArray<FUniqueNetIdRepl>& PlayerIds);

	/** Destroy the given session. */
	virtual bool DestroySession(const FName SessionName, const FOnDestroySessionCompleteDelegate& CompletionDelegate = FOnDestroySessionCompleteDelegate());

	/**
	 * Ban the given player from an existing session.
	 * NOTE: This operation is async.
	 *
	 * @param SessionName The name of the session to ban the player from.
	 * @param PlayerId Unique id of the player we want to ban.
	 *
	 * @return True if the ban was requested successfully, false otherwise.
	 */
	virtual bool BanPlayerFromSession(const FName SessionName, const FUniqueNetId& PlayerId);

	/** Check if the given player is banned from the session. */
	virtual bool IsPlayerBannedFromSession(const FName SessionName, const FUniqueNetId& PlayerId);

public:

	/** Entry point after matchmaking is complete. Automatically called by the matchmaking policy object. */
	virtual void HandleMatchmakingComplete(const FName InSessionName, const EKronosMatchmakingCompleteResult Result);

	/** Handles matchmaking complete with session created event. At this point the session has been created, and the player should begin hosting the match. */
	virtual void HandleCreatingSession(const FName InSessionName);

	/** Handles matchmaking complete with session joined event. At this point the session has been joined, and the player should begin connecting to the host. */
	virtual void HandleJoiningSession(const FName InSessionName);

	/** Begins connecting the party to the session before traveling. */
	virtual bool ConnectPartyToGameSession();

	/** Called for clients when the party leader signals that the party is joining a session. */
	virtual bool FollowPartyToGameSession(const FKronosFollowPartyParams& FollowPartyParams);

	/** Called before we start matchmaking for the session our party is joining. */
	virtual void OnFollowPartyToSessionStarted();

	/** Called when the matchmaking for the session our party is joining is complete. */
	virtual void OnFollowPartyToSessionComplete(const FName SessionName, const EKronosMatchmakingCompleteResult Result);

	/** Called when there was a failure following the party. */
	virtual void OnFollowPartyToSessionFailure();

	/** Called after a new session was created. Hosts a match for the session. */
	virtual void ServerTravelToGameSession();

	/** Called after joining a session. Begins traveling to the match advertised by the session. */
	virtual void ClientTravelToGameSession();

protected:

	/** Called when a session have been updated. */
	virtual void OnUpdateSessionComplete(FName SessionName, bool bWasSuccessful);

	/** Called before accepting an invite to figure out if we are in a good state. */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Default", DisplayName = "Can Accept Session Invite")
	bool CanAcceptSessionInvite(const FKronosSearchResult& Session, bool bIsPartyInvite) const;

	/** Called when a match invite is accepted. */
	virtual void OnGameSessionInviteAccepted(const FKronosSearchResult& Session);

	/** Called when a party invite is accepted. */
	virtual void OnPartySessionInviteAccepted(const FKronosSearchResult& Session);

	/** Cleans up the session after a disconnect. Called during HandleDisconnect(). */
	virtual void CleanupSession(UWorld* World, UNetDriver* NetDriver);

	/** Called when the session is cleaned up after a disconnect. */
	virtual void OnCleanupSessionComplete(FName SessionName, bool bWasSuccessful);

protected:

	/** Event before we start matchmaking for the session our party is joining. */
	UFUNCTION(BlueprintImplementableEvent, Category = "Events", DisplayName = "On Client Follow Party Started")
	void K2_OnFollowPartyToSessionStarted();

	/** Event when the matchmaking for the session our party is joining is complete. */
	UFUNCTION(BlueprintImplementableEvent, Category = "Events", DisplayName = "On Client Follow Party Complete")
	void K2_OnFollowPartyToSessionComplete(const FName SessionName, const EKronosMatchmakingCompleteResult Result);

	/** Event when there was a failure following the party. */
	UFUNCTION(BlueprintImplementableEvent, Category = "Events", DisplayName = "On Client Follow Party Failure")
	void K2_OnFollowPartyToSessionFailure();

	/** Event when a match invite is accepted. */
	UFUNCTION(BlueprintImplementableEvent, Category = "Events", DisplayName = "On Match Invite Accepted")
	void K2_OnGameSessionInviteAccepted(const FKronosSearchResult& Session);

	/** Event when a party invite is accepted. */
	UFUNCTION(BlueprintImplementableEvent, Category = "Events", DisplayName = "On Party Invite Accepted")
	void K2_OnPartySessionInviteAccepted(const FKronosSearchResult& Session);

	/** Event when the session is being cleaned up after a disconnect. Only called for game sessions. */
	UFUNCTION(BlueprintImplementableEvent, Category = "Default", DisplayName = "On Cleanup Session")
	void K2_OnCleanupSession();

public:

	//~ Begin UObject interface
	virtual UWorld* GetWorld() const final; // Required by blueprints to have access to gameplay statics and other world context based nodes.
	//~ End UObject interface

	//~ Begin UOnlineSession interface
	virtual void RegisterOnlineDelegates() override;
	virtual void ClearOnlineDelegates() override;
	virtual void HandleDisconnect(UWorld* World, class UNetDriver* NetDriver) override;
	virtual void StartOnlineSession(FName SessionName) override;
	virtual void EndOnlineSession(FName SessionName) override;
	virtual void OnSessionUserInviteAccepted(const bool bWasSuccess, const int32 ControllerId, FUniqueNetIdPtr UserId, const FOnlineSessionSearchResult& InviteResult) override;
	//~ End UOnlineSession interface

public:

	/** @return Session debug data to be displayed in the Gameplay Debugger. */
	virtual FString GetSessionDebugString(FName SessionName) const;
};
