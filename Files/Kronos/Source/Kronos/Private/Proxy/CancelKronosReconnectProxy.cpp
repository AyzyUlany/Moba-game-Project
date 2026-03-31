// Copyright 2022-2023 Horizon Games. All Rights Reserved.

#include "Proxy/CancelKronosReconnectProxy.h"
#include "KronosOnlineSession.h"
#include "KronosMatchmakingPolicy.h"
#include "KronosMatchmakingSubsystem.h"
#include "KronosPartySubsystem.h"
#include "KronosStatics.h"

UCancelKronosReconnectProxy* UCancelKronosReconnectProxy::CancelReconnectKronosPartySession(UObject* WorldContextObject)
{
	UCancelKronosReconnectProxy* Proxy = NewObject<UCancelKronosReconnectProxy>();
	Proxy->WorldContextObject = WorldContextObject;
	return Proxy;
}

void UCancelKronosReconnectProxy::Activate()
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		UKronosMatchmakingPolicy* MatchmakingPolicy = World->GetGameInstance()->GetSubsystem<UKronosMatchmakingSubsystem>()->GetMatchmakingPolicy();
		if (MatchmakingPolicy)
		{
			if (MatchmakingPolicy->IsMatchmaking())
			{
				MatchmakingPolicy->OnCancelKronosMatchmakingComplete().AddUObject(this, &ThisClass::OnCancelMatchmakingComplete);
				MatchmakingPolicy->CancelMatchmaking();
				return;
			}
		}
	}

	OnCancelMatchmakingComplete();
}

void UCancelKronosReconnectProxy::OnCancelMatchmakingComplete()
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		UKronosPartySubsystem* PartySubsystem = World->GetGameInstance()->GetSubsystem<UKronosPartySubsystem>();
		if (PartySubsystem->GetClientBeacon() != nullptr)
		{
			PartySubsystem->LeaveParty(FOnDestroySessionCompleteDelegate::CreateUObject(this, &ThisClass::OnLeavePartyComplete));
			return;
		}

		UKronosOnlineSession* OnlineSession = UKronosStatics::GetKronosOnlineSession(WorldContextObject);
		if (OnlineSession)
		{
			EOnlineSessionState::Type PartySessionState = OnlineSession->GetSessionState(NAME_PartySession);
			if (PartySessionState != EOnlineSessionState::NoSession && PartySessionState != EOnlineSessionState::Destroying)
			{
				PartySubsystem->LeaveParty(FOnDestroySessionCompleteDelegate::CreateUObject(this, &ThisClass::OnLeavePartyComplete));
				return;
			}
		}
	}

	OnLeavePartyComplete(NAME_PartySession, true);
}

void UCancelKronosReconnectProxy::OnLeavePartyComplete(FName SessionName, bool bWasSuccessful)
{
	OnComplete.Broadcast();
}
