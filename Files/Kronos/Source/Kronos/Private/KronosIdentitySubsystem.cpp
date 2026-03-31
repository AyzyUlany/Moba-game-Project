// Copyright 2022-2023 Horizon Games. All Rights Reserved.

#include "KronosIdentitySubsystem.h"
#include "Kronos.h"
#include "OnlineSubsystem.h"

void UKronosIdentitySubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	OnLoginCompleteDelegate = FOnLoginCompleteDelegate::CreateUObject(this, &ThisClass::OnLoginComplete);
	OnLogoutCompleteDelegate = FOnLogoutCompleteDelegate::CreateUObject(this, &ThisClass::OnLogoutComplete);
	OnLoginStatusChangedDelegate = FOnLoginStatusChangedDelegate::CreateUObject(this, &ThisClass::OnLoginStatusChanged);

	IOnlineSubsystem* OnlineSubsystem = IOnlineSubsystem::Get();
	if (OnlineSubsystem)
	{
		IOnlineIdentityPtr IdentityInterface = OnlineSubsystem->GetIdentityInterface();
		if (IdentityInterface.IsValid())
		{
			OnLoginStatusChangedDelegateHandle = IdentityInterface->AddOnLoginStatusChangedDelegate_Handle(0, OnLoginStatusChangedDelegate);
		}
	}
}

void UKronosIdentitySubsystem::Deinitialize()
{
	Super::Deinitialize();

	IOnlineSubsystem* OnlineSubsystem = IOnlineSubsystem::Get();
	if (OnlineSubsystem)
	{
		IOnlineIdentityPtr IdentityInterface = OnlineSubsystem->GetIdentityInterface();
		if (IdentityInterface.IsValid())
		{
			IdentityInterface->ClearOnLoginStatusChangedDelegate_Handle(0, OnLoginStatusChangedDelegateHandle);
		}
	}
}

bool UKronosIdentitySubsystem::Login(const FOnlineAccountCredentials& AccountCredentials)
{
	KRONOS_LOG(LogKronos, Log, COLOR_DARK_CYAN, TEXT("KronosIdentitySubsystem: Logging in..."));

	IOnlineSubsystem* OnlineSubsystem = IOnlineSubsystem::Get();
	if (OnlineSubsystem)
	{
		IOnlineIdentityPtr IdentityInterface = OnlineSubsystem->GetIdentityInterface();
		if (IdentityInterface.IsValid())
		{
			IdentityInterface->ClearOnLoginCompleteDelegate_Handle(0, OnLoginCompleteDelegateHandle);
			OnLoginCompleteDelegateHandle = IdentityInterface->AddOnLoginCompleteDelegate_Handle(0, OnLoginCompleteDelegate);

			return IdentityInterface->Login(0, AccountCredentials);
		}
	}

	static FUniqueNetIdRepl EmptyId = FUniqueNetIdRepl();
	OnLoginComplete(0, false, *EmptyId.GetUniqueNetId(), FString(TEXT("Identity Interface invalid")));
	return false;
}

bool UKronosIdentitySubsystem::Logout()
{
	KRONOS_LOG(LogKronos, Log, COLOR_DARK_CYAN, TEXT("KronosIdentitySubsystem: Logging out..."));

	IOnlineSubsystem* OnlineSubsystem = IOnlineSubsystem::Get();
	if (OnlineSubsystem)
	{
		IOnlineIdentityPtr IdentityInterface = OnlineSubsystem->GetIdentityInterface();
		if (IdentityInterface.IsValid())
		{
			IdentityInterface->ClearOnLogoutCompleteDelegate_Handle(0, OnLogoutCompleteDelegateHandle);
			OnLogoutCompleteDelegateHandle = IdentityInterface->AddOnLogoutCompleteDelegate_Handle(0, OnLogoutCompleteDelegate);

			return IdentityInterface->Logout(0);
		}
	}

	OnLogoutComplete(0, false);
	return false;
}

FString UKronosIdentitySubsystem::GetPlayerNickname()
{
	IOnlineSubsystem* OnlineSubsystem = IOnlineSubsystem::Get();
	if (OnlineSubsystem)
	{
		IOnlineIdentityPtr IdentityInterface = OnlineSubsystem->GetIdentityInterface();
		if (IdentityInterface.IsValid())
		{
			FString Nickname = IdentityInterface->GetPlayerNickname(0);
			return Nickname.Left(20);
		}
	}

	return FString();
}

bool UKronosIdentitySubsystem::IsLoggedIn() const
{
	IOnlineSubsystem* OnlineSubsystem = IOnlineSubsystem::Get();
	if (OnlineSubsystem)
	{
		IOnlineIdentityPtr IdentityInterface = OnlineSubsystem->GetIdentityInterface();
		if (IdentityInterface.IsValid())
		{
			return IdentityInterface->GetLoginStatus(0) == ELoginStatus::LoggedIn;
		}
	}

	return false;
}

void UKronosIdentitySubsystem::OnLoginComplete(int32 LocalUserNum, bool bWasSuccessful, const FUniqueNetId& UserId, const FString& Error)
{
	KRONOS_LOG(LogKronos, Log, COLOR_DARK_CYAN, TEXT("KronosIdentitySubsystem: OnLoginComplete with result: %s"), bWasSuccessful ? TEXT("Success") : TEXT("Failure"));
	if (!Error.IsEmpty())
	{
		UE_LOG(LogKronos, Warning, TEXT("Error: %s"), *Error);
	}

	IOnlineSubsystem* OnlineSubsystem = IOnlineSubsystem::Get();
	if (OnlineSubsystem)
	{
		IOnlineIdentityPtr IdentityInterface = OnlineSubsystem->GetIdentityInterface();
		if (IdentityInterface.IsValid())
		{
			IdentityInterface->ClearOnLoginCompleteDelegate_Handle(LocalUserNum, OnLoginCompleteDelegateHandle);
		}
	}
}

void UKronosIdentitySubsystem::OnLogoutComplete(int32 LocalUserNum, bool bWasSuccessful)
{
	KRONOS_LOG(LogKronos, Log, COLOR_DARK_CYAN, TEXT("KronosIdentitySubsystem: OnLogoutComplete with result: %s"), bWasSuccessful ? TEXT("Success") : TEXT("Failure"));

	IOnlineSubsystem* OnlineSubsystem = IOnlineSubsystem::Get();
	if (OnlineSubsystem)
	{
		IOnlineIdentityPtr IdentityInterface = OnlineSubsystem->GetIdentityInterface();
		if (IdentityInterface.IsValid())
		{
			IdentityInterface->ClearOnLogoutCompleteDelegate_Handle(LocalUserNum, OnLogoutCompleteDelegateHandle);
		}
	}
}

void UKronosIdentitySubsystem::OnLoginStatusChanged(int32 LocalUserNum, ELoginStatus::Type OldStatus, ELoginStatus::Type NewStatus, const FUniqueNetId& NewId)
{
	bool bOldStatus = OldStatus == ELoginStatus::LoggedIn;
	bool bNewStatus = NewStatus == ELoginStatus::LoggedIn;

	OnLoginStatusChangedForLocalPlayer.Broadcast(bOldStatus, bNewStatus);
}
