// Fill out your copyright notice in the Description page of Project Settings.


#include "LobbyGameMode.h"
#include "TimerManager.h"

void ALobbyGameMode::PostLogin(APlayerController* NewPlayer)
{
    Super::PostLogin(NewPlayer);

    UE_LOG(LogTemp, Display, TEXT("Blaster: Lobby %d/%d"), GetNumPlayers(), RequiredPlayers);
    if (GetNumPlayers() >= RequiredPlayers && !GetWorldTimerManager().IsTimerActive(TravelTimer))
    {
        GetWorldTimerManager().SetTimer(TravelTimer, this, &ThisClass::StartDuel, 5.f, false);
    }
}

void ALobbyGameMode::Logout(AController* Exiting)
{
    Super::Logout(Exiting);
    if (GetNumPlayers() < RequiredPlayers)
    {
        GetWorldTimerManager().ClearTimer(TravelTimer);
    }
}

void ALobbyGameMode::StartDuel()
{
    if (GetNumPlayers() >= RequiredPlayers)
    {
        bUseSeamlessTravel = true;
        GetWorld()->ServerTravel(TEXT("/Game/Maps/BlasterMap"));
    }
}

