// Copyright 2022-2023 Horizon Games. All Rights Reserved.

#include "Proxy/KronosLogoutProxy.h"
#include "KronosIdentitySubsystem.h"
#include "Interfaces/OnlineIdentityInterface.h"
#include "OnlineSubsystem.h"

UKronosLogoutProxy* UKronosLogoutProxy::KronosLogoutUser(UObject* WorldContextObject)
{
	UKronosLogoutProxy* Proxy = NewObject<UKronosLogoutProxy>();
	return Proxy;
}

void UKronosLogoutProxy::Activate()
{
	IOnlineSubsystem* OnlineSubsystem = IOnlineSubsystem::Get();
	if (OnlineSubsystem)
	{
		IOnlineIdentityPtr IdentityInterface = OnlineSubsystem->GetIdentityInterface();
		if (IdentityInterface.IsValid())
		{
			FOnLogoutCompleteDelegate OnLogoutCompleteDelegate = FOnLogoutCompleteDelegate::CreateUObject(this, &ThisClass::OnLogoutComplete);

			IdentityInterface->ClearOnLogoutCompleteDelegate_Handle(0, OnLogoutCompleteDelegateHandle);
			OnLogoutCompleteDelegateHandle = IdentityInterface->AddOnLogoutCompleteDelegate_Handle(0, OnLogoutCompleteDelegate);

			UKronosIdentitySubsystem* IdentitySubsystem = GetWorld()->GetGameInstance()->GetSubsystem<UKronosIdentitySubsystem>();
			IdentitySubsystem->Logout();

			return;
		}
	}

	OnLogoutComplete(0, false);
}

void UKronosLogoutProxy::OnLogoutComplete(int32 LocalUserNum, bool bWasSuccessful)
{
	IOnlineSubsystem* OnlineSubsystem = IOnlineSubsystem::Get();
	if (OnlineSubsystem)
	{
		IOnlineIdentityPtr IdentityInterface = OnlineSubsystem->GetIdentityInterface();
		if (IdentityInterface.IsValid())
		{
			IdentityInterface->ClearOnLogoutCompleteDelegate_Handle(0, OnLogoutCompleteDelegateHandle);
		}
	}

	if (bWasSuccessful)
	{
		OnSuccess.Broadcast();
		return;
	}

	OnFailure.Broadcast();
	return;
}
