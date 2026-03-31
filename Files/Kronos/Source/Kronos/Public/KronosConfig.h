// Copyright 2022-2023 Horizon Games. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "Templates/SubclassOf.h"
#include "KronosConfig.generated.h"

/**
 * Config parameters of the Kronos Matchmaking plugin.
 */
UCLASS(Config = Engine, DefaultConfig)
class KRONOS_API UKronosConfig : public UObject
{
	GENERATED_BODY()

public:

	/** Class to be used when the game instance is creating the online session object. */
	UPROPERTY(Config, NoClear, EditAnywhere, BlueprintReadOnly, Category = "Classes")
	TSubclassOf<class UKronosOnlineSession> OnlineSessionClass;

	/** Class to be used when creating a new matchmaking policy. */
	UPROPERTY(Config, NoClear, EditAnywhere, BlueprintReadOnly, Category = "Classes")
	TSubclassOf<class UKronosMatchmakingPolicy> MatchmakingPolicyClass;

	/** Class to be used when creating a new search pass. */
	UPROPERTY(Config, NoClear, EditAnywhere, BlueprintReadOnly, Category = "Classes")
	TSubclassOf<class UKronosMatchmakingSearchPass> MatchmakingSearchPassClass;

	/** Class to be used when creating a party beacon host. */
	UPROPERTY(Config, NoClear, EditAnywhere, BlueprintReadOnly, Category = "Classes")
	TSubclassOf<class AKronosPartyListener> PartyListenerClass;

	/** Class to be used when creating a party beacon host object. */
	UPROPERTY(Config, NoClear, EditAnywhere, BlueprintReadOnly, Category = "Classes")
	TSubclassOf<class AKronosPartyHost> PartyHostClass;

	/** Class to be used when creating a party beacon client. */
	UPROPERTY(Config, NoClear, EditAnywhere, BlueprintReadOnly, Category = "Classes")
	TSubclassOf<class AKronosPartyClient> PartyClientClass;

	/** Class to be used when creating the party beacon state. */
	UPROPERTY(Config, NoClear, EditAnywhere, BlueprintReadOnly, Category = "Classes")
	TSubclassOf<class AKronosPartyState> PartyStateClass;

	/** Class to be used when creating a party beacon player state. */
	UPROPERTY(Config, NoClear, EditAnywhere, BlueprintReadOnly, Category = "Classes")
	TSubclassOf<class AKronosPartyPlayerState> PartyPlayerStateClass;

	/** Class to be used when creating a reservation beacon host. */
	UPROPERTY(Config, NoClear, EditAnywhere, BlueprintReadOnly, Category = "Classes")
	TSubclassOf<class AKronosReservationListener> ReservationListenerClass;

	/** Class to be used when creating a reservation beacon host object. */
	UPROPERTY(Config, NoClear, EditAnywhere, BlueprintReadOnly, Category = "Classes")
	TSubclassOf<class AKronosReservationHost> ReservationHostClass;

	/** Class to be used when creating a reservation beacon client. */
	UPROPERTY(Config, NoClear, EditAnywhere, BlueprintReadOnly, Category = "Classes")
	TSubclassOf<class AKronosReservationClient> ReservationClientClass;

public:

	/**
	 * Whether the online subsystem of choice supports the IOnlineSession::FindFriendSession function.
	 * Steam supports this, EOS does not.
	 */
	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category = "Matchmaking")
	bool bFindFriendSessionSupported;

	/**
	 * Whether the online subsystem of choice supports the IOnlineSession::FindSessionById function.
	 * EOS supports this, Steam does not.
	 */
	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category = "Matchmaking")
	bool bFindSessionByIdSupported;

	/** Delay in seconds before starting a new matchmaking pass. */
	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category = "Matchmaking", meta = (ClampMin = "0.0"))
	float RestartMatchmakingPassDelay;

	/** Delay in seconds before starting a new search pass. */
	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category = "Matchmaking", meta = (ClampMin = "0.0"))
	float RestartSearchPassDelay;

	/** Amount of time to wait for search results when doing a regular search. */
	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category = "Matchmaking", meta = (ClampMin = "0.0"))
	float SearchTimeout;

public:

	/** Delay in seconds before party clients start to follow the party leader to a session. */
	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category = "Party", meta = (ClampMin = "0.0"))
	float ClientFollowPartyToSessionDelay;

	/** Amount of search attempts to make for the party leader's session. */
	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category = "Party", meta = (ClampMin = "1"))
	int32 ClientFollowPartyAttempts;

	/** Delay in seconds before party clients start to search for the party when reconnecting. */
	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category = "Party", meta = (ClampMin = "0.0"))
	float ClientReconnectPartyDelay;

	/** Amount of search attempts to make for the party when reconnecting. */
	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category = "Party", meta = (ClampMin = "1"))
	int32 ClientReconnectPartyAttempts;

public:

	/** Delay in seconds before the session host travels to the session for the first time. */
	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category = "Traveling", meta = (ClampMin = "0.0"))
	float ServerTravelToSessionDelay;

	/** Delay in seconds before attempting to resolve connection with a session and traveling to it. */
	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category = "Traveling", meta = (ClampMin = "0.0"))
	float ClientTravelToSessionDelay;

public:

	/** Delay in seconds before removing an incomplete reservation (e.g. player hasn't arrived at the session). */
	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category = "Reservation", meta = (ClampMin = "0.0"))
	float ReservationTimeout;

public:

	/** Default constructor. */
	UKronosConfig(const FObjectInitializer& ObjectInitializer);
};
