// Copyright 2022-2023 Horizon Games. All Rights Reserved.

#include "Proxy/KronosLoginProxy.h"
#include "KronosIdentitySubsystem.h"
#include "Interfaces/OnlineIdentityInterface.h"
#include "OnlineSubsystem.h"

UKronosLoginProxy* UKronosLoginProxy::KronosLoginUser(UObject* WorldContextObject, const FString& Type, const FString& Id, const FString& Token)
{
	UKronosLoginProxy* Proxy = NewObject<UKronosLoginProxy>();
	Proxy->WorldContextObject = WorldContextObject;
	Proxy->Type = Type;
	Proxy->Id = Id;
	Proxy->Token = Token;
	return Proxy;
}

void UKronosLoginProxy::Activate()
{
	IOnlineSubsystem* OnlineSubsystem = IOnlineSubsystem::Get();
	if (OnlineSubsystem)
	{
		IOnlineIdentityPtr IdentityInterface = OnlineSubsystem->GetIdentityInterface();
		if (IdentityInterface.IsValid())
		{
			FOnLoginCompleteDelegate OnLoginCompleteDelegate = FOnLoginCompleteDelegate::CreateUObject(this, &ThisClass::OnLoginComplete);

			IdentityInterface->ClearOnLoginCompleteDelegate_Handle(0, OnLoginCompleteDelegateHandle);
			OnLoginCompleteDelegateHandle = IdentityInterface->AddOnLoginCompleteDelegate_Handle(0, OnLoginCompleteDelegate);

			UKronosIdentitySubsystem* IdentitySubsystem = GetWorld()->GetGameInstance()->GetSubsystem<UKronosIdentitySubsystem>();
			IdentitySubsystem->Login(FOnlineAccountCredentials(Type, Id, Token));

			return;
		}
	}

	static FUniqueNetIdRepl EmptyId = FUniqueNetIdRepl();
	OnLoginComplete(0, false, *EmptyId.GetUniqueNetId(), FString());
}

void UKronosLoginProxy::OnLoginComplete(int32 LocalUserNum, bool bWasSuccessful, const FUniqueNetId& UserId, const FString& Error)
{
	IOnlineSubsystem* OnlineSubsystem = IOnlineSubsystem::Get();
	if (OnlineSubsystem)
	{
		IOnlineIdentityPtr IdentityInterface = OnlineSubsystem->GetIdentityInterface();
		if (IdentityInterface.IsValid())
		{
			IdentityInterface->ClearOnLoginCompleteDelegate_Handle(0, OnLoginCompleteDelegateHandle);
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
