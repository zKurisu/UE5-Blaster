#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "StartupGameMode.generated.h"

UCLASS()
class BLASTER_API AStartupGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    AStartupGameMode();

protected:
    virtual void BeginPlay() override;

private:
    UPROPERTY()
    TSubclassOf<class UMenu> MenuClass;
};
