// Copyright 2022-2023 Horizon Games. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Interfaces/OnlineFriendsInterface.h"
#include "KronosFriendsSubsystem.generated.h"

/**
 * KronosFriendsSubsystem implements online friend interface related functions.
 */
UCLASS(DisplayName = "Kronos Friends")
class KRONOS_API UKronosFriendsSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:

	/**
	 * Get whether the local player is friends with the given player.
	 * An additional list name can be provided for the online subsystem for further processing.
	 * Steam doesn't make use of this list, while EOS can use "onlinePlayers" and "inGamePlayers" names to filter friends.
	 */
	virtual bool IsFriend(const FUniqueNetId& FriendId, const FString& ListName = TEXT("")) const;
};
