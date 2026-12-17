#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "Blaster/BlasterTypes/TurningInPlace.h"
#include "BlasterAnimInstance.generated.h"

class ABlasterCharacter;

UCLASS()
class BLASTER_API UBlasterAnimInstance : public UAnimInstance
{
    GENERATED_BODY()

public:
    virtual void NativeInitializeAnimation() override;
    virtual void NativeUpdateAnimation(float DeltaTime) override;

private:
    UPROPERTY(BlueprintReadOnly, Category = "Character",
        meta = (AllowPrivateAccess = "true"))
    TObjectPtr<ABlasterCharacter> BlasterCharacter;

    UPROPERTY(BlueprintReadOnly, Category = "Movement",
        meta = (AllowPrivateAccess = "true"))
    float Speed = 0.f;

    UPROPERTY(BlueprintReadOnly, Category = "Movement",
        meta = (AllowPrivateAccess = "true"))
    bool bIsInAir = false;

    UPROPERTY(BlueprintReadOnly, Category = "Movement",
        meta = (AllowPrivateAccess = "true"))
    bool bIsAccelerating = false;

    UPROPERTY(BlueprintReadOnly, Category = "Movement",
        meta = (AllowPrivateAccess = "true"))
    bool bWeaponEquipped = false;

    class AWeapon* EquippedWeapon;

    UPROPERTY(BlueprintReadOnly, Category = "Movement",
        meta = (AllowPrivateAccess = "true"))
    bool bIsCrouched = false;

    UPROPERTY(BlueprintReadOnly, Category = "Movement",
        meta = (AllowPrivateAccess = "true"))
    bool bAiming = false;

    UPROPERTY(BlueprintReadOnly, Category = "Movement",
        meta = (AllowPrivateAccess = "true"))
    float YawOffset;

    UPROPERTY(BlueprintReadOnly, Category = "Movement",
        meta = (AllowPrivateAccess = "true"))
    float Lean;

    FRotator CharacterRotationLastFrame;
    FRotator CharacterRotation;
    FRotator DeltaRotation;

    UPROPERTY(BlueprintReadOnly, Category = "Movement",
        meta = (AllowPrivateAccess = "true"))
    float AO_Yaw;

    UPROPERTY(BlueprintReadOnly, Category = "Movement",
        meta = (AllowPrivateAccess = "true"))
    float AO_Pitch;

    UPROPERTY(BlueprintReadOnly, Category = "Movement",
        meta = (AllowPrivateAccess = "true"))
    FTransform LeftHandTransform;

    UPROPERTY(BlueprintReadOnly, Category = "Movement",
        meta = (AllowPrivateAccess = "true"))
    ETurningInPlace TurningInPlace;

    UPROPERTY(BlueprintReadOnly, Category = "Movement",
        meta = (AllowPrivateAccess = "true"))
    FRotator RightHandRotation;

    UPROPERTY(BlueprintReadOnly, Category = "Movement",
        meta = (AllowPrivateAccess = "true"))
    bool bLocallyControlled;

    UPROPERTY(BlueprintReadOnly, Category = "Movement",
        meta = (AllowPrivateAccess = "true"))
     bool bRotateRootBone;

    UPROPERTY(BlueprintReadOnly, Category = "Movement",
        meta = (AllowPrivateAccess = "true"))
    bool bElimmed;

    UPROPERTY(BlueprintReadOnly, Category = "Movement",
        meta = (AllowPrivateAccess = "true"))
    bool bUseFABRIK;

    UPROPERTY(BlueprintReadOnly, Category = "Movement",
        meta = (AllowPrivateAccess = "true"))
    bool bUseAimOffsets;

    UPROPERTY(BlueprintReadOnly, Category = "Movement",
        meta = (AllowPrivateAccess = "true"))
    bool bTransformRightHand;
};
