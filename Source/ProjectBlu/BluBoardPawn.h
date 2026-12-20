#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "BluBoardPawn.generated.h"

class UBoxComponent;
class USceneComponent;
class UStaticMeshComponent;
class USkeletalMeshComponent;
class UPoseableMeshComponent;
class USpringArmComponent;
class UCameraComponent;

UCLASS()
class PROJECTBLU_API ABluBoardPawn : public APawn
{
    GENERATED_BODY()

public:
    ABluBoardPawn();
    virtual void Tick(float DeltaSeconds) override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Board")
    float Speed = 0.f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Board")
    float Energy = 100.f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Board")
    float Balance = 100.f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Board")
    bool bBoostLocked = false;

    // Push-and-pull stick-shift state
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Board|Shift")
    int32 Gear = 1;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Board|Shift")
    float Pulse = 0.f;          // 0..1 RPM-like pulse gauge
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Board|Shift")
    float Overload = 0.f;       // 0..100 redline energy heat; 100 = wipeout
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Board|Shift")
    bool bInSweetSpot = false;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Board|Shift")
    bool bInRedline = false;

    // Drift & boost state
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Board|Drift")
    bool bIsDrifting = false;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Board|Drift")
    float SlipAngleDeg = 0.f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Board|Boost")
    bool bIsBoosting = false;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Board|Wipeout")
    bool bIsWipedOut = false;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Board|Wipeout")
    int32 WipeoutCount = 0;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Board|Wipeout")
    FString StatusMessage;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Board|Wipeout")
    FString StatusSubtext;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Board|Wipeout")
    float StatusTimeRemaining = 0.f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Board|Wipeout")
    bool bStatusIsWarning = false;

    // Core tuning
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Board|Tuning")
    float CruiseSpeed = 1800.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Board|Tuning")
    float BoostSpeed = 2600.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Board|Tuning")
    float Acceleration = 950.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Board|Tuning")
    float TurnRate = 85.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Board|Tuning")
    float HoverHeight = 70.f;

    // Shift / push-pull tuning
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Board|Tuning|Shift")
    int32 MaxGear = 4;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Board|Tuning|Shift")
    float SweetSpotMin = 0.60f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Board|Tuning|Shift")
    float SweetSpotMax = 0.85f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Board|Tuning|Shift")
    float RedlineBuildRate = 34.f;      // Overload/sec when pinned above SweetSpotMax
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Board|Tuning|Shift")
    float OverloadCoolRate = 28.f;      // Overload/sec recovered when pulling back
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Board|Tuning|Boost")
    float BoostSpeedBonus = 420.f;      // Extra cm/s above gear ceiling while boosting
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Board|Tuning|Boost")
    float BoostOverloadRate = 26.f;     // Extra overload/sec while boosting

    // Drift & balance tuning
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Board|Tuning|Drift")
    float HighSpeedTurnThreshold = 1150.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Board|Tuning|Drift")
    float UnDriftedTurnBalanceDrain = 68.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Board|Tuning|Drift")
    float DriftTurnMultiplier = 1.38f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Board|Tuning|Drift")
    float DriftMinSpeed = 600.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Board|Tuning|Wipeout")
    float WipeoutDuration = 1.4f;

protected:
    virtual void BeginPlay() override;

    UPROPERTY(VisibleAnywhere, Category="Board")
    TObjectPtr<UBoxComponent> Collision;
    UPROPERTY(VisibleAnywhere, Category="Board")
    TObjectPtr<USceneComponent> RiderRig;
    UPROPERTY(VisibleAnywhere, Category="Board")
    TObjectPtr<USkeletalMeshComponent> Rider;
    UPROPERTY(VisibleAnywhere, Category="Board")
    TObjectPtr<UPoseableMeshComponent> RiderPose;
    UPROPERTY(VisibleAnywhere, Category="Board")
    TObjectPtr<USpringArmComponent> CameraArm;
    UPROPERTY(VisibleAnywhere, Category="Board")
    TObjectPtr<UCameraComponent> FollowCamera;

private:
    float Throttle = 0.f;
    float Brake = 0.f;
    float Steer = 0.f;
    float Bank = 0.f;
    float PitchVisual = 0.f;
    float Clock = 0.f;
    float WipeoutTimer = 0.f;
    float GraceTimer = 0.f;
    float SyncBurstTimer = 0.f;
    float DriftChargeTime = 0.f;
    float PoseCrouch = 0.f;
    float PoseLeanSide = 0.f;
    float PoseLeanFwd = 0.f;
    float PoseArmSpread = 0.f;
    bool bBoostHeld = false;
    bool bDriftHeld = false;
    bool bWasDrifting = false;
    FVector VelocityDir = FVector::ForwardVector;
    FTransform StartTransform;

    float GetGearTopSpeed(int32 InGear) const;
    float GetGearFloorSpeed(int32 InGear) const;
    float GetGearAccelMultiplier(int32 InGear) const;
    void SetStatus(const FString& Title, const FString& Subtext, float Duration, bool bWarning);
    void TriggerWipeout(const FString& Title, const FString& Subtext);
    void UpdateRiderPose(float Dt);

    void SetThrottle(float Value);
    void SetBrake(float Value);
    void SetSteer(float Value);
    void BoostPressed();
    void BoostReleased();
    void ShiftUpPressed();
    void ShiftDownPressed();
    void DriftPressed();
    void DriftReleased();
    void ResetBoard();
};
