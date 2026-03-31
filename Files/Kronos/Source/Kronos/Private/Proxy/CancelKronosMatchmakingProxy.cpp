// Copyright 2022-2023 Horizon Games. All Rights Reserved.

#include "Proxy/CancelKronosMatchmakingProxy.h"
#include "KronosMatchmakingPolicy.h"
#include "KronosMatchmakingSubsystem.h"

UCancelKronosMatchmakingProxy* UCancelKronosMatchmakingProxy::CancelKronosMatchmaking(UObject* WorldContextObject)
{
	UCancelKronosMatchmakingProxy* Proxy = NewObject<UCancelKronosMatchmakingProxy>();
	Proxy->WorldContextObject = WorldContextObject;
	return Proxy;
}

void UCancelKronosMatchmakingProxy::Activate()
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

void UCancelKronosMatchmakingProxy::OnCancelMatchmakingComplete()
{
	OnComplete.Broadcast();
}
