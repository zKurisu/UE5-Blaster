// Fill out your copyright notice in the Description page of Project Settings.

#include "Menu.h"
#include "Brushes/SlateRoundedBoxBrush.h"
#include "Components/Button.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/TextBlock.h"
#include "Engine/Engine.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "OnlineSubsystem.h"
#include "OnlineSessionSettings.h"
#include "MultiplayerSessionsSubsystem.h"
#include "TimerManager.h"

void UMenu::MenuSetup(int32 NumberOfPublicConnections, FString TypeOfMatch, FString LobbyPath)
{
    PathToLobby = FString::Printf(TEXT("%s?listen"), *LobbyPath);
    NumPublicConnections = NumberOfPublicConnections;
    MatchType = TypeOfMatch;
    const TArray<FName> Buttons = {TEXT("HostButton"), TEXT("JoinButton"), TEXT("QuitButton")};
    for (int32 Index = 0; Index < Buttons.Num(); ++Index)
    {
        UButton* Button = Cast<UButton>(GetWidgetFromName(Buttons[Index]));
        if (!Button) continue;
        if (UCanvasPanelSlot* SlotData = Cast<UCanvasPanelSlot>(Button->Slot))
        {
            SlotData->SetAnchors(FAnchors(0.085f, 0.52f));
            SlotData->SetAlignment(FVector2D::ZeroVector);
            SlotData->SetAutoSize(false);
            SlotData->SetPosition(FVector2D(0.f, Index * 86.f));
            SlotData->SetSize(FVector2D(350.f, 70.f));
        }
        FButtonStyle Style = Button->GetStyle();
        Style.Normal = FSlateRoundedBoxBrush(Index == 0 ? FLinearColor(0.06f, 0.83f, 0.76f) : FLinearColor(0.008f, 0.027f, 0.055f, 0.94f), 6.f);
        Style.Hovered = FSlateRoundedBoxBrush(FLinearColor(1.f, 0.32f, 0.12f), 6.f);
        Style.Pressed = Style.Hovered;
        Button->SetStyle(Style);
        if (UTextBlock* Label = Cast<UTextBlock>(Button->GetContent()))
        {
            FSlateFontInfo Font = Label->GetFont();
            Font.Size = 25;
            Label->SetFont(Font);
            Label->SetColorAndOpacity(Index == 0 ? FLinearColor(0.005f, 0.025f, 0.05f) : FLinearColor::White);
        }
    }
    AddToViewport();
    SetVisibility(ESlateVisibility::Visible);
    SetIsFocusable(true);

    UWorld* World = GetWorld();
    if (World)
    {
        APlayerController* PlayerController = World->GetFirstPlayerController();
        if (PlayerController)
        {
            FInputModeUIOnly InputModeData;
            InputModeData.SetWidgetToFocus(TakeWidget());
            InputModeData.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
            PlayerController->SetInputMode(InputModeData);
            PlayerController->SetShowMouseCursor(true);
        }
    }

    if (FParse::Param(FCommandLine::Get(), TEXT("LocalDuel")))
    {
        FTimerHandle AutoClick;
        if (FParse::Param(FCommandLine::Get(), TEXT("DuelHost")))
        {
            World->GetTimerManager().SetTimer(AutoClick, this, &UMenu::HostButtonClicked, 5.f, false);
        }
        else if (FParse::Param(FCommandLine::Get(), TEXT("DuelJoin")))
        {
            World->GetTimerManager().SetTimer(AutoClick, this, &UMenu::JoinButtonClicked, 5.f, false);
        }
        return;
    }

    UGameInstance* GameInstance = GetGameInstance();
    if (GameInstance)
    {
        MultiplayerSessionsSubsystem = GameInstance->GetSubsystem<UMultiplayerSessionsSubsystem>();
    }

    if (MultiplayerSessionsSubsystem)
    {
        MultiplayerSessionsSubsystem->MultiplayerOnCreateSessionComplete.AddDynamic(this, &ThisClass::OnCreateSession);
        MultiplayerSessionsSubsystem->MultiplayerOnFindSessionsComplete.AddUObject(this, &ThisClass::OnFindSessions);
        MultiplayerSessionsSubsystem->MultiplayerOnJoinSessionComplete.AddUObject(this, &ThisClass::OnJoinSession);
        MultiplayerSessionsSubsystem->MultiplayerOnDestroySessionComplete.AddDynamic(this, &ThisClass::OnDestroySession);
        MultiplayerSessionsSubsystem->MultiplayerOnStartSessionComplete.AddDynamic(this, &ThisClass::OnStartSession);
    }
}

void UMenu::NativeDestruct()
{
    MenuTearDown();
    Super::NativeDestruct();
}

void UMenu::HostButtonClicked()
{
    if (FParse::Param(FCommandLine::Get(), TEXT("LocalDuel")))
    {
        if (GetWorld()->ServerTravel(PathToLobby))
        {
            HostButton->SetIsEnabled(false);
            JoinButton->SetIsEnabled(false);
        }
        return;
    }
    HostButton->SetIsEnabled(false);
    if (MultiplayerSessionsSubsystem)
    {
        MultiplayerSessionsSubsystem->CreateSession(NumPublicConnections, MatchType);
    }
}

void UMenu::JoinButtonClicked()
{
    if (FParse::Param(FCommandLine::Get(), TEXT("LocalDuel")))
    {
        GetOwningPlayer()->ClientTravel(TEXT("127.0.0.1:7777"), TRAVEL_Absolute);
        return;
    }
    JoinButton->SetIsEnabled(false);
    if (MultiplayerSessionsSubsystem)
    {
        MultiplayerSessionsSubsystem->FindSessions(10000);
    }
}

bool UMenu::Initialize()
{
    if (!Super::Initialize())
    {
        return false;
    }

    if (HostButton)
    {
        HostButton->OnClicked.AddDynamic(this, &UMenu::HostButtonClicked);
    }
    if (JoinButton)
    {
        JoinButton->OnClicked.AddDynamic(this, &ThisClass::JoinButtonClicked);
    }

    return true;
}

void UMenu::MenuTearDown()
{
    RemoveFromParent();
    UWorld* World = GetWorld();
    if (World)
    {
        APlayerController* PlayerController = World->GetFirstPlayerController();
        if (PlayerController)
        {
            FInputModeGameOnly InputModeData;
            PlayerController->SetInputMode(InputModeData);
            PlayerController->SetShowMouseCursor(false);
        }
    }
}

void UMenu::OnCreateSession(bool bWasSuccessful)
{
    if (bWasSuccessful)
    {
        if (GEngine)
        {
            GEngine->AddOnScreenDebugMessage(
                -1,
                15.f,
                FColor::Yellow,
                FString(TEXT("Session created successfully!"))
            );
        }

        UWorld* World = GetWorld();
        if (World)
        {
            World->ServerTravel(PathToLobby);
        }
    }
    else
    {
        if (GEngine)
        {
            GEngine->AddOnScreenDebugMessage(
                -1,
                15.f,
                FColor::Yellow,
                FString(TEXT("Failed to create session!"))
            );
        }
        HostButton->SetIsEnabled(true);
    }
}
void UMenu::OnFindSessions(const TArray<FOnlineSessionSearchResult>& SessionResults, bool bWasSuccessful)
{
    if (MultiplayerSessionsSubsystem == nullptr)
    {
        return;
    }

    for (auto Result : SessionResults)
    {
        FString SettingsValue;
        Result.Session.SessionSettings.Get(FName("MatchType"), SettingsValue);
        if (SettingsValue == MatchType)
        {
            MultiplayerSessionsSubsystem->JoinSession(Result);
            return;
        }
    }

    if (!bWasSuccessful || SessionResults.Num() == 0)
    {
        JoinButton->SetIsEnabled(true);
    }
}
void UMenu::OnJoinSession(EOnJoinSessionCompleteResult::Type Result)
{
    IOnlineSubsystem* Subsystem = IOnlineSubsystem::Get();
    if (Subsystem)
    {
        IOnlineSessionPtr SessionInterface = Subsystem->GetSessionInterface();
        if (SessionInterface.IsValid())
        {
            FString Address;
            SessionInterface->GetResolvedConnectString(NAME_GameSession, Address);

            APlayerController* PlayerController = GetGameInstance()->GetFirstLocalPlayerController();
            if (PlayerController)
            {
                PlayerController->ClientTravel(Address, ETravelType::TRAVEL_Absolute);
            }

        }
    }

    if (Result != EOnJoinSessionCompleteResult::Success)
    {
        JoinButton->SetIsEnabled(true);
    }
}
void UMenu::OnDestroySession(bool bWasSuccessful)
{
}
void UMenu::OnStartSession(bool bWasSuccessful)
{
}
