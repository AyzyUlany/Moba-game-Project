// Copyright 2022-2023 Horizon Games. All Rights Reserved.

#include "KronosStatics.h"
#include "KronosOnlineSession.h"
#include "KronosIdentitySubsystem.h"
#include "KronosMatchmakingSubsystem.h"
#include "KronosPartySubsystem.h"
#include "KronosReservationSubsystem.h"
#include "KronosFriendsSubsystem.h"
#include "KronosConfig.h"
#include "Kronos.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/GameStateBase.h"
#include "GameFramework/GameSession.h"
#include "GameFramework/PlayerState.h"
#include "OnlineSubsystem.h"
#include "Interfaces/OnlineSessionInterface.h"
#include "Interfaces/OnlineExternalUIInterface.h"
#include "Engine/Engine.h"

UKronosOnlineSession* UKronosStatics::GetKronosOnlineSession(const UObject* WorldContextObject)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		UKronosOnlineSession* OnlineSession = Cast<UKronosOnlineSession>(World->GetGameInstance()->GetOnlineSession());
		if (OnlineSession)
		{
			return OnlineSession;
		}

		UE_LOG(LogKronos, Error, TEXT("KronosStatics: Failed to get KronosOnlineSession from GameInstance!"));
		return nullptr;
	}

	return nullptr;
}

FUniqueNetIdRepl UKronosStatics::GetLocalPlayerId(const UObject* WorldContextObject)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		return World->GetGameInstance()->GetPrimaryPlayerUniqueIdRepl();
	}

	static FUniqueNetIdRepl EmptyId = FUniqueNetIdRepl();
	return EmptyId;
}

FString UKronosStatics::GetPlayerNickname(const UObject* WorldContextObject)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		UKronosIdentitySubsystem* IdentitySubsystem = World->GetGameInstance()->GetSubsystem<UKronosIdentitySubsystem>();
		return IdentitySubsystem->GetPlayerNickname();
	}

	return FString();
}

bool UKronosStatics::IsLoggedIn(const UObject* WorldContextObject)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		UKronosIdentitySubsystem* IdentitySubsystem = World->GetGameInstance()->GetSubsystem<UKronosIdentitySubsystem>();
		return IdentitySubsystem->IsLoggedIn();
	}

	return false;
}

bool UKronosStatics::IsMatchmaking(const UObject* WorldContextObject)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		UKronosMatchmakingSubsystem* MatchmakingSubsystem = World->GetGameInstance()->GetSubsystem<UKronosMatchmakingSubsystem>();
		return MatchmakingSubsystem->IsMatchmaking();
	}

	return false;
}

EKronosMatchmakingState UKronosStatics::GetMatchmakingState(const UObject* WorldContextObject)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		UKronosMatchmakingSubsystem* MatchmakingSubsystem = World->GetGameInstance()->GetSubsystem<UKronosMatchmakingSubsystem>();
		return MatchmakingSubsystem->GetMatchmakingState();
	}

	return EKronosMatchmakingState::NotStarted;
}

EKronosMatchmakingCompleteResult UKronosStatics::GetMatchmakingResult(const UObject* WorldContextObject)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		UKronosMatchmakingSubsystem* MatchmakingSubsystem = World->GetGameInstance()->GetSubsystem<UKronosMatchmakingSubsystem>();
		return MatchmakingSubsystem->GetMatchmakingResult();
	}

	return EKronosMatchmakingCompleteResult::Failure;
}

EKronosMatchmakingFailureReason UKronosStatics::GetMatchmakingFailureReason(const UObject* WorldContextObject)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		UKronosMatchmakingSubsystem* MatchmakingSubsystem = World->GetGameInstance()->GetSubsystem<UKronosMatchmakingSubsystem>();
		return MatchmakingSubsystem->GetMatchmakingFailureReason();
	}

	return EKronosMatchmakingFailureReason::Unknown;
}

TArray<FKronosSearchResult> UKronosStatics::GetMatchmakingSearchResults(const UObject* WorldContextObject)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		UKronosMatchmakingSubsystem* MatchmakingSubsystem = World->GetGameInstance()->GetSubsystem<UKronosMatchmakingSubsystem>();
		return MatchmakingSubsystem->GetMatchmakingSearchResults();
	}

	return TArray<FKronosSearchResult>();
}

void UKronosStatics::ServerTravelToLevel(const UObject* WorldContextObject, FString TravelURL)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		if (World->GetNetMode() == NM_Client)
		{
			UE_LOG(LogKronos, Error, TEXT("KronosStatics: ServerTravelToLevel was called client side. Only the server has authority to ServerTravel."));
			return;
		}

		if (World->GetNetMode() == NM_Standalone)
		{
			UE_LOG(LogKronos, Warning, TEXT("KronosStatics: ServerTravelToLevel was called in a standalone environment. Consider using OpenLevel instead."));
		}

		World->ServerTravel(TravelURL);
	}
}

void UKronosStatics::StartMatch(const UObject* WorldContextObject)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		if (World->GetNetMode() == NM_Client)
		{
			UE_LOG(LogKronos, Error, TEXT("KronosStatics: StartMatch was called client side. Only the server has authority to start matches."));
			return;
		}

		AGameModeBase* GameMode = World->GetAuthGameMode();
		if (GameMode)
		{
			AGameSession* GameSession = GameMode->GameSession;
			if (GameSession)
			{
				GameSession->HandleMatchHasStarted();
			}
		}
	}
}

void UKronosStatics::EndMatch(const UObject* WorldContextObject)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		if (World->GetNetMode() == NM_Client)
		{
			UE_LOG(LogKronos, Error, TEXT("KronosStatics: EndMatch was called client side. Only the server has authority to end matches."));
			return;
		}

		AGameModeBase* GameMode = World->GetAuthGameMode();
		if (GameMode)
		{
			AGameSession* GameSession = GameMode->GameSession;
			if (GameSession)
			{
				GameSession->HandleMatchHasEnded();
			}
		}
	}
}

bool UKronosStatics::KickPlayerFromMatch(const UObject* WorldContextObject, APlayerController* KickedPlayer, bool bBanFromSession)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		if (World->GetNetMode() == NM_Client)
		{
			UE_LOG(LogKronos, Error, TEXT("KronosStatics: KickPlayerFromMatch was called client side. Only the server has authority to kick players from matches."));
			return false;
		}

		AGameModeBase* GameMode = World->GetAuthGameMode();
		if (GameMode)
		{
			AGameSession* GameSession = GameMode->GameSession;
			if (GameSession)
			{
				// Cache unique id of the player before kicking in case we also want to ban.
				const FUniqueNetIdRepl PlayerId = KickedPlayer->GetPlayerState<APlayerState>()->GetUniqueId();

				if (GameSession->KickPlayer(KickedPlayer, FText::GetEmpty()))
				{
					if (bBanFromSession)
					{
						BanPlayerFromMatch(WorldContextObject, PlayerId);
					}

					return true;
				}
			}
		}
	}

	return false;
}

bool UKronosStatics::BanPlayerFromMatch(const UObject* WorldContextObject, const FUniqueNetIdRepl& PlayerId)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		if (World->GetNetMode() == NM_Client)
		{
			UE_LOG(LogKronos, Error, TEXT("KronosStatics: BanPlayerFromMatch was called client side. Only the server has authority to ban players from matches."));
			return false;
		}

		UKronosOnlineSession* OnlineSession = GetKronosOnlineSession(WorldContextObject);
		if (OnlineSession)
		{
			return OnlineSession->BanPlayerFromSession(NAME_GameSession, *PlayerId.GetUniqueNetId());
		}
	}

	return false;
}

bool UKronosStatics::IsPlayerBannedFromMatch(const UObject* WorldContextObject, const FUniqueNetIdRepl& PlayerId)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		UKronosOnlineSession* OnlineSession = GetKronosOnlineSession(WorldContextObject);
		if (OnlineSession)
		{
			return OnlineSession->IsPlayerBannedFromSession(NAME_GameSession, *PlayerId.GetUniqueNetId());
		}
	}

	return false;
}

bool UKronosStatics::SetHostReservation(const UObject* WorldContextObject, const FKronosReservation& Reservation)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		UKronosReservationSubsystem* ReservationSubsystem = World->GetGameInstance()->GetSubsystem<UKronosReservationSubsystem>();
		return ReservationSubsystem->SetHostReservation(Reservation);
	}

	return false;
}

bool UKronosStatics::SetHostReservations(const UObject* WorldContextObject, const TArray<FKronosReservation>& Reservations)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		UKronosReservationSubsystem* ReservationSubsystem = World->GetGameInstance()->GetSubsystem<UKronosReservationSubsystem>();
		return ReservationSubsystem->SetHostReservations(Reservations);
	}

	return false;
}

TArray<FKronosReservation> UKronosStatics::CopyRegisteredReservations(const UObject* WorldContextObject, bool bCleanupReservations)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		UKronosReservationSubsystem* ReservationSubsystem = World->GetGameInstance()->GetSubsystem<UKronosReservationSubsystem>();
		return ReservationSubsystem->CopyRegisteredReservations(bCleanupReservations);
	}

	return TArray<FKronosReservation>();
}

bool UKronosStatics::ReconfigureMaxReservations(const UObject* WorldContextObject, const int32 MaxReservations)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		UKronosReservationSubsystem* ReservationSubsystem = World->GetGameInstance()->GetSubsystem<UKronosReservationSubsystem>();
		return ReservationSubsystem->ReconfigureMaxReservations(MaxReservations);
	}

	return false;
}

bool UKronosStatics::CompleteReservation(const UObject* WorldContextObject, const APlayerController* PlayerController)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		if (PlayerController)
		{
			APlayerState* PlayerState = PlayerController->GetPlayerState<APlayerState>();
			if (PlayerState)
			{
				UKronosReservationSubsystem* ReservationSubsystem = World->GetGameInstance()->GetSubsystem<UKronosReservationSubsystem>();
				return ReservationSubsystem->CompleteReservation(PlayerState->GetUniqueId());
			}
		}
	}

	return false;
}

bool UKronosStatics::CompleteReservationById(const UObject* WorldContextObject, const FUniqueNetIdRepl& PlayerId)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		UKronosReservationSubsystem* ReservationSubsystem = World->GetGameInstance()->GetSubsystem<UKronosReservationSubsystem>();
		return ReservationSubsystem->CompleteReservation(PlayerId);
	}

	return false;
}

bool UKronosStatics::IsReservationHost(const UObject* WorldContextObject)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		UKronosReservationSubsystem* ReservationSubsystem = World->GetGameInstance()->GetSubsystem<UKronosReservationSubsystem>();
		return ReservationSubsystem->IsReservationHost();
	}

	return false;
}

bool UKronosStatics::PlayerHasReservation(const UObject* WorldContextObject, const FUniqueNetIdRepl& PlayerId)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		UKronosReservationSubsystem* ReservationSubsystem = World->GetGameInstance()->GetSubsystem<UKronosReservationSubsystem>();
		return ReservationSubsystem->PlayerHasReservation(PlayerId);
	}

	return false;
}

AKronosReservationHost* UKronosStatics::GetReservationHost(const UObject* WorldContextObject)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		UKronosReservationSubsystem* ReservationSubsystem = World->GetGameInstance()->GetSubsystem<UKronosReservationSubsystem>();
		return ReservationSubsystem->GetHostBeacon();
	}

	return nullptr;
}

FKronosReservation UKronosStatics::MakeReservationForPrimaryPlayer(const UObject* WorldContextObject)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		UKronosReservationSubsystem* ReservationSubsystem = World->GetGameInstance()->GetSubsystem<UKronosReservationSubsystem>();
		return ReservationSubsystem->MakeReservationForPrimaryPlayer();
	}

	return FKronosReservation();
}

FKronosReservation UKronosStatics::MakeReservationForParty(const UObject* WorldContextObject)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		UKronosReservationSubsystem* ReservationSubsystem = World->GetGameInstance()->GetSubsystem<UKronosReservationSubsystem>();
		return ReservationSubsystem->MakeReservationForParty();
	}

	return FKronosReservation();
}

FKronosReservation UKronosStatics::MakeReservationForGamePlayers(const UObject* WorldContextObject)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		UKronosReservationSubsystem* ReservationSubsystem = World->GetGameInstance()->GetSubsystem<UKronosReservationSubsystem>();
		return ReservationSubsystem->MakeReservationForGamePlayers();
	}

	return FKronosReservation();
}

void UKronosStatics::KickPlayerFromParty(const UObject* WorldContextObject, const FUniqueNetIdRepl& PlayerId, bool bBanFromSession)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		UKronosPartySubsystem* PartySubsystem = World->GetGameInstance()->GetSubsystem<UKronosPartySubsystem>();
		PartySubsystem->KickPlayerFromParty(PlayerId, FText::GetEmpty(), bBanFromSession);
	}
}

bool UKronosStatics::BanPlayerFromParty(const UObject* WorldContextObject, const FUniqueNetIdRepl& PlayerId)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		if (IsPartyLeader(WorldContextObject))
		{
			UKronosOnlineSession* OnlineSession = GetKronosOnlineSession(WorldContextObject);
			if (OnlineSession)
			{
				return OnlineSession->BanPlayerFromSession(NAME_PartySession, *PlayerId.GetUniqueNetId());
			}
		}
	}

	return false;
}

bool UKronosStatics::IsInParty(const UObject* WorldContextObject)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		UKronosPartySubsystem* PartySubsystem = World->GetGameInstance()->GetSubsystem<UKronosPartySubsystem>();
		return PartySubsystem->IsInParty();
	}

	return false;
}

bool UKronosStatics::IsPartyLeader(const UObject* WorldContextObject)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		UKronosPartySubsystem* PartySubsystem = World->GetGameInstance()->GetSubsystem<UKronosPartySubsystem>();
		return PartySubsystem->IsPartyLeader();
	}

	return false;
}

bool UKronosStatics::IsEveryClientInParty(const UObject* WorldContextObject)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		UKronosPartySubsystem* PartySubsystem = World->GetGameInstance()->GetSubsystem<UKronosPartySubsystem>();
		return PartySubsystem->IsEveryClientInParty();
	}

	return false;
}

bool UKronosStatics::IsPlayerBannedFromParty(const UObject* WorldContextObject, const FUniqueNetIdRepl& PlayerId)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		UKronosOnlineSession* OnlineSession = GetKronosOnlineSession(WorldContextObject);
		if (OnlineSession)
		{
			return OnlineSession->IsPlayerBannedFromSession(NAME_PartySession, *PlayerId.GetUniqueNetId());
		}
	}

	return false;
}

bool UKronosStatics::IsPartyLeaderMatchmaking(const UObject* WorldContextObject)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		UKronosPartySubsystem* PartySubsystem = World->GetGameInstance()->GetSubsystem<UKronosPartySubsystem>();
		return PartySubsystem->IsPartyLeaderMatchmaking();
	}

	return false;
}

int32 UKronosStatics::GetPartySize(const UObject* WorldContextObject)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		UKronosPartySubsystem* PartySubsystem = World->GetGameInstance()->GetSubsystem<UKronosPartySubsystem>();
		return PartySubsystem->GetPartySize();
	}

	return 1;
}

int32 UKronosStatics::GetPartyEloAverage(const UObject* WorldContextObject)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		UKronosPartySubsystem* PartySubsystem = World->GetGameInstance()->GetSubsystem<UKronosPartySubsystem>();
		return PartySubsystem->GetPartyEloAverage();
	}

	return 0;
}

int32 UKronosStatics::GetNumPlayersInParty(const UObject* WorldContextObject)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		UKronosPartySubsystem* PartySubsystem = World->GetGameInstance()->GetSubsystem<UKronosPartySubsystem>();
		return PartySubsystem->GetNumPlayersInParty();
	}

	return 0;
}

int32 UKronosStatics::GetMaxNumPlayersInParty(const UObject* WorldContextObject)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		UKronosPartySubsystem* PartySubsystem = World->GetGameInstance()->GetSubsystem<UKronosPartySubsystem>();
		return PartySubsystem->GetMaxNumPlayersInParty();
	}

	return 0;
}

AKronosPartyHost* UKronosStatics::GetPartyHost(const UObject* WorldContextObject)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		UKronosPartySubsystem* PartySubsystem = World->GetGameInstance()->GetSubsystem<UKronosPartySubsystem>();
		return PartySubsystem->GetHostBeacon();
	}

	return nullptr;
}

AKronosPartyClient* UKronosStatics::GetPartyClient(const UObject* WorldContextObject, const FUniqueNetIdRepl& PlayerId)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		UKronosPartySubsystem* PartySubsystem = World->GetGameInstance()->GetSubsystem<UKronosPartySubsystem>();
		if (PartySubsystem->IsInParty())
		{
			return PartySubsystem->GetPartyClient(PlayerId);
		}
	}

	return nullptr;
}

AKronosPartyState* UKronosStatics::GetPartyState(const UObject* WorldContextObject)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		UKronosPartySubsystem* PartySubsystem = World->GetGameInstance()->GetSubsystem<UKronosPartySubsystem>();
		return PartySubsystem->GetPartyState();
	}

	return nullptr;
}

AKronosPartyPlayerState* UKronosStatics::GetPartyPlayerState(const UObject* WorldContextObject, const FUniqueNetIdRepl& PlayerId)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		UKronosPartySubsystem* PartySubsystem = World->GetGameInstance()->GetSubsystem<UKronosPartySubsystem>();
		if (PartySubsystem->IsInParty())
		{
			return PartySubsystem->GetPartyPlayerState(PlayerId);
		}
	}

	return nullptr;
}

TArray<AKronosPartyPlayerState*> UKronosStatics::GetPartyPlayerStates(const UObject* WorldContextObject)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		UKronosPartySubsystem* PartySubsystem = World->GetGameInstance()->GetSubsystem<UKronosPartySubsystem>();
		if (PartySubsystem->IsInParty())
		{
			return PartySubsystem->GetPartyPlayerStates();
		}
	}

	return TArray<AKronosPartyPlayerState*>();
}

TArray<FUniqueNetIdRepl> UKronosStatics::GetPartyPlayerUniqueIds(const UObject* WorldContextObject)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		UKronosPartySubsystem* PartySubsystem = World->GetGameInstance()->GetSubsystem<UKronosPartySubsystem>();
		if (PartySubsystem->IsInParty())
		{
			return PartySubsystem->GetPartyPlayerUniqueIds();
		}
	}

	return TArray<FUniqueNetIdRepl>();
}

bool UKronosStatics::HasLastPartyInfo(const UObject* WorldContextObject)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		UKronosPartySubsystem* PartySubsystem = World->GetGameInstance()->GetSubsystem<UKronosPartySubsystem>();
		return PartySubsystem->GetLastPartyInfo().IsValid();
	}

	return false;
}

FKronosLastPartyInfo UKronosStatics::GetLastPartyInfo(const UObject* WorldContextObject)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		UKronosPartySubsystem* PartySubsystem = World->GetGameInstance()->GetSubsystem<UKronosPartySubsystem>();
		return PartySubsystem->GetLastPartyInfo();
	}

	return FKronosLastPartyInfo();
}

bool UKronosStatics::IsFriend(const UObject* WorldContextObject, const FUniqueNetIdRepl& FriendId, const FString& ListName)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		UKronosFriendsSubsystem* FriendsSubsystem = World->GetGameInstance()->GetSubsystem<UKronosFriendsSubsystem>();
		return FriendsSubsystem->IsFriend(*FriendId.GetUniqueNetId(), ListName);
	}

	return false;
}

bool UKronosStatics::ShowGameInviteUI()
{
	IOnlineSubsystem* OnlineSubsystem = IOnlineSubsystem::Get();
	if (OnlineSubsystem)
	{
		IOnlineExternalUIPtr ExternalUIInterface = OnlineSubsystem->GetExternalUIInterface();
		if (ExternalUIInterface.IsValid())
		{
			return ExternalUIInterface->ShowInviteUI(0, NAME_GameSession);
		}
	}

	return false;
}

bool UKronosStatics::ShowPartyInviteUI()
{
	IOnlineSubsystem* OnlineSubsystem = IOnlineSubsystem::Get();
	if (OnlineSubsystem)
	{
		IOnlineExternalUIPtr ExternalUIInterface = OnlineSubsystem->GetExternalUIInterface();
		if (ExternalUIInterface.IsValid())
		{
			return ExternalUIInterface->ShowInviteUI(0, NAME_PartySession);
		}
	}

	return false;
}

bool UKronosStatics::ShowProfileUI(const UObject* WorldContextObject, const FUniqueNetIdRepl& PlayerId)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		IOnlineSubsystem* OnlineSubsystem = IOnlineSubsystem::Get();
		if (OnlineSubsystem)
		{
			IOnlineExternalUIPtr ExternalUIInterface = OnlineSubsystem->GetExternalUIInterface();
			if (ExternalUIInterface.IsValid())
			{
				FUniqueNetIdPtr Requestor = World->GetGameInstance()->GetPrimaryPlayerUniqueIdRepl().GetUniqueNetId();
				FUniqueNetIdPtr Requestee = PlayerId.GetUniqueNetId();

				return ExternalUIInterface->ShowProfileUI(*Requestor, *Requestee);
			}
		}
	}

	return false;
}

bool UKronosStatics::GetGameSessionSettings(const UObject* WorldContextObject, FKronosSessionSettings& SessionSettings)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		UKronosOnlineSession* OnlineSession = GetKronosOnlineSession(WorldContextObject);
		if (OnlineSession)
		{
			return OnlineSession->GetSessionSettings(NAME_GameSession, SessionSettings);
		}
	}

	return false;
}

bool UKronosStatics::GetPartySessionSettings(const UObject* WorldContextObject, FKronosSessionSettings& SessionSettings)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		UKronosOnlineSession* OnlineSession = GetKronosOnlineSession(WorldContextObject);
		if (OnlineSession)
		{
			return OnlineSession->GetSessionSettings(NAME_PartySession, SessionSettings);
		}
	}

	return false;
}

bool UKronosStatics::GetGameSessionSettingInt32(const UObject* WorldContextObject, FName Key, int32& Value)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		UKronosOnlineSession* OnlineSession = GetKronosOnlineSession(WorldContextObject);
		if (OnlineSession)
		{
			return OnlineSession->GetSessionSetting(NAME_GameSession, Key, Value);
		}
	}

	return false;
}

bool UKronosStatics::GetGameSessionSettingFString(const UObject* WorldContextObject, FName Key, FString& Value)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		UKronosOnlineSession* OnlineSession = GetKronosOnlineSession(WorldContextObject);
		if (OnlineSession)
		{
			return OnlineSession->GetSessionSetting(NAME_GameSession, Key, Value);
		}
	}

	return false;
}

bool UKronosStatics::GetGameSessionSettingFloat(const UObject* WorldContextObject, FName Key, float& Value)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		UKronosOnlineSession* OnlineSession = GetKronosOnlineSession(WorldContextObject);
		if (OnlineSession)
		{
			return OnlineSession->GetSessionSetting(NAME_GameSession, Key, Value);
		}
	}

	return false;
}

bool UKronosStatics::GetGameSessionSettingBool(const UObject* WorldContextObject, FName Key, bool& Value)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		UKronosOnlineSession* OnlineSession = GetKronosOnlineSession(WorldContextObject);
		if (OnlineSession)
		{
			return OnlineSession->GetSessionSetting(NAME_GameSession, Key, Value);
		}
	}

	return false;
}

bool UKronosStatics::GetPartySessionSettingInt32(const UObject* WorldContextObject, FName Key, int32& Value)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		UKronosOnlineSession* OnlineSession = GetKronosOnlineSession(WorldContextObject);
		if (OnlineSession)
		{
			return OnlineSession->GetSessionSetting(NAME_PartySession, Key, Value);
		}
	}

	return false;
}

bool UKronosStatics::GetPartySessionSettingFString(const UObject* WorldContextObject, FName Key, FString& Value)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		UKronosOnlineSession* OnlineSession = GetKronosOnlineSession(WorldContextObject);
		if (OnlineSession)
		{
			return OnlineSession->GetSessionSetting(NAME_PartySession, Key, Value);
		}
	}

	return false;
}

bool UKronosStatics::GetPartySessionSettingFloat(const UObject* WorldContextObject, FName Key, float& Value)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		UKronosOnlineSession* OnlineSession = GetKronosOnlineSession(WorldContextObject);
		if (OnlineSession)
		{
			return OnlineSession->GetSessionSetting(NAME_PartySession, Key, Value);
		}
	}

	return false;
}

bool UKronosStatics::GetPartySessionSettingBool(const UObject* WorldContextObject, FName Key, bool& Value)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		UKronosOnlineSession* OnlineSession = GetKronosOnlineSession(WorldContextObject);
		if (OnlineSession)
		{
			return OnlineSession->GetSessionSetting(NAME_PartySession, Key, Value);
		}
	}

	return false;
}

FUniqueNetIdRepl UKronosStatics::GetSessionUniqueId(const FKronosSearchResult& SearchResult)
{
	IOnlineSubsystem* OnlineSubsystem = IOnlineSubsystem::Get();
	if (OnlineSubsystem)
	{
		IOnlineSessionPtr SessionInterface = OnlineSubsystem->GetSessionInterface();
		if (SessionInterface.IsValid())
		{
			return SessionInterface->CreateSessionIdFromString(SearchResult.OnlineResult.GetSessionIdStr());
		}
	}

	static FUniqueNetIdRepl EmptyId = FUniqueNetIdRepl();
	return EmptyId;
}

int32 UKronosStatics::MakeKronosMatchmakingFlags(const bool bNoHost, const bool bSkipReservation, const bool bSkipEloChecks)
{
	uint8 Result = 0;
	if (bNoHost) Result |= static_cast<uint8>(EKronosMatchmakingFlags::NoHost);
	if (bSkipReservation) Result |= static_cast<uint8>(EKronosMatchmakingFlags::SkipReservation);
	if (bSkipEloChecks) Result |= static_cast<uint8>(EKronosMatchmakingFlags::SkipEloChecks);

	return Result;
}

bool UKronosStatics::IsTearingDownWorld(const UObject* WorldContextObject)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		return World->bIsTearingDown;
	}

	return false;
}

const FUniqueNetIdRepl& UKronosStatics::GetPlayerUniqueId(const APlayerState* Player)
{
	if (Player)
	{
		return Player->GetUniqueId();
	}

	static FUniqueNetIdRepl EmptyId = FUniqueNetIdRepl();
	return EmptyId;
}

APlayerState* UKronosStatics::GetPlayerStateFromUniqueId(const UObject* WorldContextObject, const FUniqueNetIdRepl& PlayerId)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		if (!PlayerId.IsValid())
		{
			UE_LOG(LogKronos, Error, TEXT("KronosStatics: GetPlayerStateFromUniqueId called with invalid player id."));
			return nullptr;
		}

		AGameStateBase* GameState = World->GetGameState();
		if (GameState)
		{
			for (APlayerState* PlayerState : GameState->PlayerArray)
			{
				if (PlayerState->GetUniqueId() == PlayerId)
				{
					return PlayerState;
				}
			}
		}
	}

	return nullptr;
}

APlayerController* UKronosStatics::GetPlayerControllerFromUniqueId(const UObject* WorldContextObject, const FUniqueNetIdRepl& PlayerId)
{
	if (!PlayerId.IsValid())
	{
		UE_LOG(LogKronos, Error, TEXT("KronosStatics: GetPlayerControllerFromUniqueId called with invalid player id."));
		return nullptr;
	}

	APlayerState* PlayerState = GetPlayerStateFromUniqueId(WorldContextObject, PlayerId);
	if (PlayerState)
	{
		return PlayerState->GetOwner<APlayerController>();
	}

	return nullptr;
}
