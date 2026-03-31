// Copyright 2022-2023 Horizon Games. All Rights Reserved.

#include "Widgets/KronosMatchmakingStateWidget.h"
#include "KronosMatchmakingSubsystem.h"

void UKronosMatchmakingStateWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	UKronosMatchmakingSubsystem* MatchmakingSubsystem = GetWorld()->GetGameInstance()->GetSubsystem<UKronosMatchmakingSubsystem>();
	MatchmakingSubsystem->OnStartMatchmakingComplete.AddDynamic(this, &ThisClass::OnMatchmakingStarted);
	MatchmakingSubsystem->OnCancelMatchmakingComplete.AddDynamic(this, &ThisClass::OnMatchmakingCanceled);
	MatchmakingSubsystem->OnMatchmakingComplete.AddDynamic(this, &ThisClass::OnMatchmakingComplete);
	MatchmakingSubsystem->OnMatchmakingUpdated.AddDynamic(this, &ThisClass::OnMatchmakingUpdated);
}

void UKronosMatchmakingStateWidget::OnMatchmakingStarted()
{
	K2_OnMatchmakingStarted();
}

void UKronosMatchmakingStateWidget::OnMatchmakingCanceled()
{
	K2_OnMatchmakingCanceled();
}

void UKronosMatchmakingStateWidget::OnMatchmakingComplete(const FName SessionName, const EKronosMatchmakingCompleteResult Result)
{
	K2_OnMatchmakingComplete(Result);
}

void UKronosMatchmakingStateWidget::OnMatchmakingUpdated(const EKronosMatchmakingState MatchmakingState, const int32 MatchmakingTime)
{
	K2_OnMatchmakingUpdated(MatchmakingState, MatchmakingTime);
}
