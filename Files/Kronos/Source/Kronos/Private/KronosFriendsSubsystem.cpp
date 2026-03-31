// Copyright 2022-2023 Horizon Games. All Rights Reserved.

#include "KronosFriendsSubsystem.h"
#include "OnlineSubsystem.h"

bool UKronosFriendsSubsystem::IsFriend(const FUniqueNetId& FriendId, const FString& ListName) const
{
	IOnlineSubsystem* OnlineSubsystem = IOnlineSubsystem::Get();
	if (OnlineSubsystem)
	{
		IOnlineFriendsPtr FriendsInterface = OnlineSubsystem->GetFriendsInterface();
		if (FriendsInterface.IsValid())
		{
			return FriendsInterface->IsFriend(0, FriendId, ListName);
		}
	}

	return false;
}
