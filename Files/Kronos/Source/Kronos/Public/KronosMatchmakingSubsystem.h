// Copyright 2022-2023 Horizon Games. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "KronosTypes.h"
#include "KronosMatchmakingSubsystem.generated.h"

class UKronosMatchmakingPolicy;

/**
 * Delegate triggered when a new matchmaking policy object is created and registered.
 *
 * @param MatchmakingPolicy The matchmaking policy that was created.
 */
DECLARE_DELEGATE_OneParam(FOnCreateMatchmakingPolicyComplete, UKronosMatchmakingPolicy* /** MatchmakingPolicy */);

/** Blueprint friendly versions of the matchmaking delegates. Duplicated from UKronosMatchmakingPolicy. */
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FK2_OnStartKronosMatchmakingComplete);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FK2_OnKronosMatchmakingComplete, const FName, SessionName, const EKronosMatchmakingCompleteResult, Result);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FK2_OnCancelKronosMatchmakingComplete);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FK2_OnKronosMatchmakingStateChanged, const EKronosMatchmakingState, OldState, const EKronosMatchmakingState, NewState);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FK2_OnKronosMatchmakingUpdated, const EKronosMatchmakingState, MatchmakingState, const int32, MatchmakingTime);

/**
 * KronosMatchmakingSubsystem is responsible for ensuring that only one matchmaking is active at any time.
 */
UCLASS(DisplayName = "Kronos Matchmaking")
class KRONOS_API UKronosMatchmakingSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:

	/**
	 * Event when matchmaking is started.
	 */
	UPROPERTY(BlueprintAssignable, Category = "Events")
	FK2_OnStartKronosMatchmakingComplete OnStartMatchmakingComplete;

	/**
	 * Event when matchmaking is complete.
	 *
	 * @param SessionName The name of the session that we've been matchmaking for.
	 * @param Result State the matchmaking ended with.
	 */
	UPROPERTY(BlueprintAssignable, Category = "Events")
	FK2_OnKronosMatchmakingComplete OnMatchmakingComplete;

	/**
	 * Event when matchmaking is canceled.
	 */
	UPROPERTY(BlueprintAssignable, Category = "Events")
	FK2_OnCancelKronosMatchmakingComplete OnCancelMatchmakingComplete;

	/**
	 * Event when matchmaking state changes.
	 *
	 * @param OldState The state we are leaving.
	 * @param NewState The state we are entering.
	 */
	UPROPERTY(BlueprintAssignable, Category = "Events")
	FK2_OnKronosMatchmakingStateChanged OnMatchmakingStateChanged;

	/**
	 * Event when either the matchmaking state or time changes. Helper delegate for UI elements.
	 *
	 * @param MatchmakingState Current state of the matchmaking.
	 * @param MatchmakingTime Elapsed time since matchmaking started.
	 */
	UPROPERTY(BlueprintAssignable, Category = "Events")
	FK2_OnKronosMatchmakingUpdated OnMatchmakingUpdated;

protected:

	/** The currently active matchmaking policy object. */
	UPROPERTY(Transient)
	UKronosMatchmakingPolicy* MatchmakingPolicy;

public:

	/**
	 * Creates a new matchmaking policy. If the matchmaking is in progress, it will be canceled first.
	 * NOTE: This operation is async.
	 *
	 * @param CompletionDelegate Delegate called when the matchmaking policy is created.
	 * @param bBindGlobalDelegates Whether to bind global matchmaking delegates in the matchmaking subsystem.
	 * @param bAutoHandleCompletion Should Kronos automatically handle matchmaking complete events in KronosOnlineSession class.
	 */
	virtual void CreateMatchmakingPolicy(const FOnCreateMatchmakingPolicyComplete& CompletionDelegate = FOnCreateMatchmakingPolicyComplete(), bool bBindGlobalDelegates = true, bool bAutoHandleCompletion = true);

	/**
	 * Register the matchmaking policy as the currently active matchmaking.
	 * At this point no checks will be done. The current matchmaking (if there is one) will simply be overridden.
	 *
	 * @param InPolicy The matchmaking policy to register.
	 * @param bBindGlobalDelegates Whether to bind global matchmaking delegates in the matchmaking subsystem.
	 * @param bAutoHandleCompletion Should Kronos automatically handle matchmaking complete events in KronosOnlineSession class.
	 */
	virtual void RegisterMatchmakingPolicy(UKronosMatchmakingPolicy* InPolicy, bool bBindGlobalDelegates, bool bAutoHandleCompletion);

	/** @return Whether matchmaking is in progress or not. */
	virtual bool IsMatchmaking() const;

	/** @return The current matchmaking state. */
	virtual EKronosMatchmakingState GetMatchmakingState() const;

	/** @return The result of the matchmaking. Only valid after the matchmaking has been completed. */
	virtual EKronosMatchmakingCompleteResult GetMatchmakingResult() const;

	/** @return The reason behind the matchmaking failure. Only valid after matchmaking has resulted in failure. */
	virtual EKronosMatchmakingFailureReason GetMatchmakingFailureReason() const;

	/** @return The current matchmaking policy object. */
	virtual UKronosMatchmakingPolicy* GetMatchmakingPolicy() const { return MatchmakingPolicy; }

	/** @return Get the search results of the latest matchmaking pass. */
	virtual TArray<FKronosSearchResult> GetMatchmakingSearchResults() const;

	/** Dump current matchmaking settings to the console. */
	void DumpMatchmakingSettings();

	/** Dump current matchmaking state to the console. */
	void DumpMatchmakingState();
};
