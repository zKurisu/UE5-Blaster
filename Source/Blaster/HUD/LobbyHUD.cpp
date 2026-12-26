#include "LobbyHUD.h"
#include "Blaster/GameMode/LobbyGameMode.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "GameFramework/GameStateBase.h"
#include "GameFramework/PlayerController.h"

void ALobbyHUD::BeginPlay()
{
    Super::BeginPlay();
    if (FParse::Param(FCommandLine::Get(), TEXT("LocalDuel")))
    {
        FInputModeGameAndUI Input;
        Input.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
        Input.SetHideCursorDuringCapture(false);
        PlayerOwner->SetInputMode(Input);
        PlayerOwner->SetShowMouseCursor(true);
    }
}

void ALobbyHUD::DrawHUD()
{
    Super::DrawHUD();
    const AGameStateBase* State = GetWorld()->GetGameState();
    if (!Canvas || !State) return;

    const int32 Players = State->PlayerArray.Num();
    const bool bReady = Players >= ALobbyGameMode::RequiredPlayers;
    const FString Status = FString::Printf(TEXT("LOBBY    %d / %d     |     %s"), Players, ALobbyGameMode::RequiredPlayers,
        bReady ? TEXT("DEPLOYING") : TEXT("WAITING FOR PLAYER"));
    const float Scale = Canvas->SizeY / 600.f;
    const float Left = 24.f * Scale;
    DrawRect(FLinearColor(0.008f, 0.02f, 0.045f, 0.92f), Left, Left, 322.f * Scale, 42.f * Scale);
    DrawRect(FLinearColor(0.04f, 0.88f, 0.82f), Left, Left, 4.f * Scale, 42.f * Scale);
    DrawText(Status, FLinearColor::White, Left + 15.f * Scale, Left + 12.f * Scale, GEngine->GetMediumFont(), Scale);
}
