// Copyright 2022-2023 Horizon Games. All Rights Reserved.

#include "KronosPartySubsystem.h"
#include "KronosMatchmakingSubsystem.h"
#include "KronosOnlineSession.h"
#include "Beacons/KronosPartyListener.h"
#include "Beacons/KronosPartyHost.h"
#include "Beacons/KronosPartyClient.h"
#include "Beacons/KronosPartyState.h"
#include "Beacons/KronosPartyPlayerState.h"
#include "KronosConfig.h"
#include "Kronos.h"
#include "LobbyBeaconPlayerState.h"
#include "OnlineSubsystem.h"
#include "Interfaces/OnlineSessionInterface.h"

void UKronosPartySubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	// Initialize last party info to empty state.
	LastPartyInfo = FKronosLastPartyInfo();
}

bool UKronosPartySubsystem::InitPartyBeaconHost(const int32 MaxNumPlayers)
{
	KRONOS_LOG(LogKronos, Log, COLOR_DARK_CYAN, TEXT("KronosPartySubsystem: Creating party beacon host..."));

	// Create party listener.
	PartyBeaconListener = GetWorld()->SpawnActor<AKronosPartyListener>(GetDefault<UKronosConfig>()->PartyListenerClass);
	if (PartyBeaconListener)
	{
		if (PartyBeaconListener->InitHost())
		{
			UE_LOG(LogKronos, Verbose, TEXT("Beacon host listener initialized."));

			// Create party host.
			PartyBeaconHost = GetWorld()->SpawnActor<AKronosPartyHost>(GetDefault<UKronosConfig>()->PartyHostClass);
			if (PartyBeaconHost)
			{
				if (PartyBeaconHost->Init(NAME_PartySession))
				{
					UE_LOG(LogKronos, Verbose, TEXT("Beacon host initialized."));

					PartyBeaconListener->RegisterHost(PartyBeaconHost);
					PartyBeaconHost->SetupLobbyState(MaxNumPlayers);
					PartyBeaconListener->PauseBeaconRequests(false);

					PartyBeaconHost->OnInitialized();

					// Create a client for the party host.
					if (InitPartyBeaconClientForHost())
					{
						KRONOS_LOG(LogKronos, Log, COLOR_DARK_CYAN, TEXT("KronosPartySubsystem: Party created!"));
						return true;
					}
				}
			}
		}
	}

	UE_LOG(LogKronos, Error, TEXT("KronosPartySubsystem: InitPartyBeaconHost failed."));
	return false;
}

bool UKronosPartySubsystem::InitPartyBeaconClientForHost()
{
	UE_LOG(LogKronos, Log, TEXT("KronosPartySubsystem: Creating party beacon client for host..."));

	IOnlineSubsystem* OnlineSubsystem = IOnlineSubsystem::Get();
	if (OnlineSubsystem)
	{
		IOnlineSessionPtr SessionInterface = OnlineSubsystem->GetSessionInterface();
		if (SessionInterface.IsValid())
		{
			PartyBeaconClient = GetWorld()->SpawnActor<AKronosPartyClient>(GetDefault<UKronosConfig>()->PartyClientClass);
			if (PartyBeaconClient)
			{
				FNamedOnlineSession* PartySession = SessionInterface->GetNamedSession(NAME_PartySession);
				if (PartySession)
				{
					PartyBeaconClient->SetDestSessionId(PartySession->GetSessionIdStr());
					PartyBeaconClient->SetBeaconOwner(PartyBeaconHost);

					PartyBeaconClient->OnConnected();

					// We have to check if the party client is valid after OnConnected() because in PIE the login will fail, and the client will receive a network error.
					// Once the network error is received the client will initiate the leave party process immediately, destroying all party beacons and leaving the party session.
					if (IsValid(PartyBeaconClient))
					{
						PartyBeaconHost->OnClientConnected(PartyBeaconClient, nullptr);

						UE_LOG(LogKronos, Log, TEXT("KronosPartySubsystem: Beacon client initialized for party host."));
						return true;
					}
				}
			}
		}
	}

	UE_LOG(LogKronos, Error, TEXT("KronosPartySubsystem: InitPartyBeaconClientForHost failed."));
	return false;
}

bool UKronosPartySubsystem::InitPartyBeaconClient()
{
	KRONOS_LOG(LogKronos, Log, COLOR_DARK_CYAN, TEXT("KronosPartySubsystem: Creating party beacon client..."));

	IOnlineSubsystem* OnlineSubsystem = IOnlineSubsystem::Get();
	if (OnlineSubsystem)
	{
		IOnlineSessionPtr SessionInterface = OnlineSubsystem->GetSessionInterface();
		if (SessionInterface.IsValid())
		{
			FNamedOnlineSession* PartySession = SessionInterface->GetNamedSession(NAME_PartySession);
			if (PartySession)
			{
				FString ConnectString;
				if (SessionInterface->GetResolvedConnectString(NAME_PartySession, ConnectString, NAME_BeaconPort))
				{
					PartyBeaconClient = GetWorld()->SpawnActor<AKronosPartyClient>(GetDefault<UKronosConfig>()->PartyClientClass);
					if (PartyBeaconClient)
					{
						FURL ConnectURL = FURL(nullptr, *ConnectString, TRAVEL_Absolute);
						if (PartyBeaconClient->InitClient(ConnectURL))
						{
							KRONOS_LOG(LogKronos, Log, COLOR_DARK_CYAN, TEXT("KronosPartySubsystem: Beacon client initialized. Connecting..."));

							PartyBeaconClient->SetDestSessionId(PartySession->GetSessionIdStr());
							PartyBeaconClient->ClientConnectingToParty();
							return true;
						}
					}
				}
			}
		}
	}

	UE_LOG(LogKronos, Error, TEXT("KronosPartySubsystem: InitPartyBeaconClient failed."));
	return false;
}

void UKronosPartySubsystem::LeaveParty(const FOnDestroySessionCompleteDelegate& CompletionDelegate)
{
	// User requested leave party with no intention of reconnecting later
	// so we'll clear the last party information now.
	ClearLastPartyInfo();
	LeavePartyInternal(CompletionDelegate);
}

void UKronosPartySubsystem::LeavePartyInternal(const FOnDestroySessionCompleteDelegate& CompletionDelegate)
{
	KRONOS_LOG(LogKronos, Log, COLOR_DARK_CYAN, TEXT("KronosPartySubsystem: Leaving party..."));

	// Disconnect from the party.
	DestroyPartyBeacons();

	// Leave the session.
	UKronosOnlineSession* OnlineSession = Cast<UKronosOnlineSession>(GetGameInstance()->GetOnlineSession());
	if (OnlineSession)
	{
		KRONOS_LOG(LogKronos, Log, COLOR_DARK_CYAN, TEXT("Destroying PartySession..."));
		OnlineSession->DestroySession(NAME_PartySession, CompletionDelegate);
	}
}

void UKronosPartySubsystem::DestroyPartyBeacons()
{
	KRONOS_LOG(LogKronos, Log, COLOR_DARK_CYAN, TEXT("KronosPartySubsystem: Destroying party beacons..."));

	// Clean up party client beacon.
	if (PartyBeaconClient)
	{
		// Clean up party state.
		// Note that on client side the party state may already be in pending kill state due to the net driver destroying it.
		AKronosPartyState* PartyState = PartyBeaconClient->GetPartyState();
		if (IsValid(PartyState))
		{
			const bool bNetForce = true;
			PartyState->Destroy(bNetForce);
		}

		PartyBeaconClient->DestroyBeacon();
		PartyBeaconClient = nullptr;
	}

	// Clean up party host beacon.
	if (PartyBeaconHost)
	{
		PartyBeaconHost->Destroy();
		PartyBeaconHost = nullptr;
	}
	
	// Clean up party listener.
	if (PartyBeaconListener)
	{
		PartyBeaconListener->DestroyBeacon();
		PartyBeaconListener = nullptr;
	}

	OnDisconnectedFromParty.Broadcast();
}

void UKronosPartySubsystem::KickPlayerFromParty(const FUniqueNetIdRepl& UniqueId, const FText& Reason, bool bBanPlayerFromSession)
{
	if (PartyBeaconClient && IsPartyLeader())
	{
		PartyBeaconClient->KickPlayer(UniqueId, Reason);

		if (bBanPlayerFromSession)
		{
			UKronosOnlineSession* OnlineSession = Cast<UKronosOnlineSession>(GetGameInstance()->GetOnlineSession());
			if (OnlineSession)
			{
				OnlineSession->BanPlayerFromSession(NAME_PartySession, *UniqueId.GetUniqueNetId());
			}
		}
	}
}

void UKronosPartySubsystem::SetPartyLeaderMatchmaking(bool bMatchmaking)
{
	if (IsPartyLeader())
	{
		PartyBeaconHost->ProcessPartyLeaderMatchmaking(bMatchmaking);
	}
}

void UKronosPartySubsystem::UpdateLastPartyInfo()
{
	IOnlineSubsystem* OnlineSubsystem = IOnlineSubsystem::Get();
	if (OnlineSubsystem)
	{
		IOnlineSessionPtr SessionInterface = OnlineSubsystem->GetSessionInterface();
		if (SessionInterface.IsValid())
		{
			FNamedOnlineSession* NamedPartySession = SessionInterface->GetNamedSession(NAME_PartySession);
			if (NamedPartySession)
			{
				AKronosPartyPlayerState* LocalPlayerState = GetClientBeacon()->GetPartyPlayerState();
				if (LocalPlayerState)
				{
					LastPartyInfo.LastPartyRole = LocalPlayerState->IsPartyLeader() ? EKronosPartyRole::PartyHost : EKronosPartyRole::PartyClient;
					LastPartyInfo.LastPartyHostPlayerId = LocalPlayerState->GetPartyLeaderId();
				}

				LastPartyInfo.LastPartySessionId = NamedPartySession->GetSessionIdStr();
				LastPartyInfo.LastPartyPlayerCount = NamedPartySession->SessionSettings.NumPublicConnections - NamedPartySession->NumOpenPublicConnections;
				LastPartyInfo.LastPartySettings = NamedPartySession->SessionSettings;
			}
		}
	}
}

bool UKronosPartySubsystem::IsInParty() const
{
	return PartyBeaconClient && PartyBeaconClient->IsLoggedIn();
}

bool UKronosPartySubsystem::IsPartyLeader() const
{
	return PartyBeaconHost != nullptr;
}

bool UKronosPartySubsystem::IsEveryClientInParty() const
{
	for (AKronosPartyPlayerState* PartyPlayer : GetPartyPlayerStates())
	{
		if (!PartyPlayer->bInLobby)
		{
			return false;
		}
	}

	return true;
}

bool UKronosPartySubsystem::GetPartyLeaderUniqueId(FUniqueNetIdRepl& OutUniqueId) const
{
	if (IsInParty())
	{
		if (PartyBeaconClient->PlayerState)
		{
			if (PartyBeaconClient->PlayerState->PartyOwnerUniqueId.IsValid())
			{
				OutUniqueId = PartyBeaconClient->PlayerState->PartyOwnerUniqueId;
				return true;
			}
			
			UE_LOG(LogKronos, Error, TEXT("KronosPartySubsystem: Failed to get party leader unique id. Unique id was invalid!"));
			return false;
		}

		UE_LOG(LogKronos, Error, TEXT("KronosPartySubsystem: Failed to get party leader unique id. Client beacon PlayerState was invalid! (Possibly haven't replicated yet.)"));
		return false;
	}

	UE_LOG(LogKronos, Error, TEXT("KronosPartySubsystem: Failed to get party leader unique id. Player is not in party."));
	return false;
}

bool UKronosPartySubsystem::IsPartyLeaderMatchmaking() const
{
	if (IsInParty())
	{
		AKronosPartyState* PartyState = GetPartyState();
		if (PartyState)
		{
			return PartyState->IsPartyLeaderMatchmaking();
		}
	}

	return false;
}

int32 UKronosPartySubsystem::GetPartySize() const
{
	if (IsInParty())
	{
		return GetNumPlayersInParty();
	}
	
	return 1;
}

int32 UKronosPartySubsystem::GetNumPlayersInParty() const
{
	if (IsInParty())
	{
		if (PartyBeaconClient->LobbyState)
		{
			return PartyBeaconClient->LobbyState->GetNumPlayers();
		}

		else UE_LOG(LogKronos, Error, TEXT("KronosPartySubsystem: Failed to get num players in party. Client beacon LobbyState was invalid! (Possibly haven't replicated yet.)"));
	}

	return 0;
}

int32 UKronosPartySubsystem::GetMaxNumPlayersInParty() const
{
	if (IsInParty())
	{
		if (PartyBeaconClient->LobbyState)
		{
			return PartyBeaconClient->LobbyState->GetMaxPlayers();
		}

		else UE_LOG(LogKronos, Error, TEXT("KronosPartySubsystem: Failed to get max num players in party. Client beacon LobbyState was invalid! (Possibly haven't replicated yet.)"));
	}

	return 0;
}

int32 UKronosPartySubsystem::GetPartyEloAverage() const
{
	if (IsInParty())
	{
		AKronosPartyState* PartyState = PartyBeaconClient->GetPartyState();
		if (PartyState)
		{
			return PartyState->GetPartyEloAverage();
		}
	}

	return 0;
}

AKronosPartyState* UKronosPartySubsystem::GetPartyState() const
{
	if (IsInParty())
	{
		return PartyBeaconClient->GetPartyState();
	}

	return nullptr;
}

AKronosPartyClient* UKronosPartySubsystem::GetPartyClient(const FUniqueNetIdRepl& UniqueId)
{
	if (IsInParty())
	{
		AKronosPartyState* PartyState = GetPartyState();
		if (PartyState)
		{
			return PartyState->GetPartyClient(UniqueId);
		}
	}

	return nullptr;
}

AKronosPartyPlayerState* UKronosPartySubsystem::GetPartyPlayerState(const FUniqueNetIdRepl& UniqueId)
{
	if (IsInParty())
	{
		AKronosPartyState* PartyState = GetPartyState();
		if (PartyState)
		{
			return PartyState->GetPartyPlayerState(UniqueId);
		}
	}

	return nullptr;
}

TArray<AKronosPartyPlayerState*> UKronosPartySubsystem::GetPartyPlayerStates() const
{
	if (IsInParty())
	{
		AKronosPartyState* PartyState = GetPartyState();
		if (PartyState)
		{
			return PartyState->GetPartyPlayerStates();
		}
	}

	return TArray<AKronosPartyPlayerState*>();
}

TArray<FUniqueNetIdRepl> UKronosPartySubsystem::GetPartyPlayerUniqueIds() const
{
	if (IsInParty())
	{
		AKronosPartyState* PartyState = GetPartyState();
		if (PartyState)
		{
			return PartyState->GetPartyPlayerUniqueIds();
		}
	}

	return TArray<FUniqueNetIdRepl>();
}

void UKronosPartySubsystem::DumpPartyState() const
{
	UE_LOG(LogKronos, Log, TEXT("Dumping party state..."));

	if (!IsInParty())
	{
		UE_LOG(LogKronos, Log, TEXT("  Player is not in a party."));
		return;
	}

	AKronosPartyState* PartyState = GetPartyState();
	const TArray<AKronosPartyPlayerState*>& PartyPlayerStates = PartyState->GetPartyPlayerStates();

	for (auto It = PartyPlayerStates.CreateConstIterator(); It; ++It)
	{
		AKronosPartyPlayerState* PlayerState = *It;
		UE_LOG(LogKronos, Log, TEXT("  %d. %s [%s]"), It.GetIndex(), *PlayerState->GetPlayerName().ToString(), PlayerState->IsPartyLeader() ? TEXT("LEADER") : TEXT("CLIENT"));
	}
}
