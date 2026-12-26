#include "StartupGameMode.h"
#include "Menu.h"
#include "GameFramework/PlayerController.h"
#include "UObject/ConstructorHelpers.h"

AStartupGameMode::AStartupGameMode()
{
    DefaultPawnClass = nullptr;
    static ConstructorHelpers::FClassFinder<UMenu> Menu(TEXT("/MultiPlayerSessions/WBP_Menu"));
    MenuClass = Menu.Class;
}

void AStartupGameMode::BeginPlay()
{
    Super::BeginPlay();
    APlayerController* Controller = GetWorld()->GetFirstPlayerController();
    if (Controller && Controller->IsLocalController() && MenuClass)
    {
        UMenu* Menu = CreateWidget<UMenu>(Controller, MenuClass);
        Menu->MenuSetup(2, TEXT("FreeForAll"), TEXT("/Game/Maps/Lobby"));
        UE_LOG(LogTemp, Display, TEXT("Blaster: startup menu ready"));
    }
}
