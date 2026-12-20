#include "BluBoardPawn.h"
#include "Camera/CameraComponent.h"
#include "Components/BoxComponent.h"
#include "Components/InputComponent.h"
#include "Components/SceneComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/PoseableMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Animation/AnimSequence.h"
#include "GameFramework/SpringArmComponent.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"

ABluBoardPawn::ABluBoardPawn()
{
    PrimaryActorTick.bCanEverTick = true;
    AutoPossessPlayer = EAutoReceiveInput::Player0;
    Collision = CreateDefaultSubobject<UBoxComponent>(TEXT("BoardCollision"));
    SetRootComponent(Collision);
    Collision->SetBoxExtent(FVector(72, 28, 7));
    Collision->SetCollisionProfileName(TEXT("Pawn"));

    RiderRig = CreateDefaultSubobject<USceneComponent>(TEXT("BoardRig"));
    RiderRig->SetupAttachment(Collision);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Sphere(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
    static ConstructorHelpers::FObjectFinder<USkeletalMesh> Manny(TEXT("/Game/Characters/Mannequins/Meshes/SKM_Manny_Simple.SKM_Manny_Simple"));
    auto AddShape = [this](const TCHAR* Name, UStaticMesh* Mesh, FVector Position, FVector Scale, FRotator Rotation)
    {
        UStaticMeshComponent* Component = CreateDefaultSubobject<UStaticMeshComponent>(Name);
        Component->SetupAttachment(RiderRig);
        Component->SetStaticMesh(Mesh);
        Component->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Component->SetRelativeLocation(Position);
        Component->SetRelativeScale3D(Scale);
        Component->SetRelativeRotation(Rotation);
        return Component;
    };
    UStaticMeshComponent* Hull = AddShape(TEXT("Hull"), Sphere.Object, FVector::ZeroVector, FVector(1.55, .57, .14), FRotator::ZeroRotator);
    UStaticMeshComponent* Stripe = AddShape(TEXT("DeckStripe"), Cube.Object, FVector(0,0,6), FVector(1.05,.09,.025), FRotator::ZeroRotator);
    UStaticMeshComponent* FinL = AddShape(TEXT("FinLeft"), Cube.Object, FVector(-54,-23,0), FVector(.40,.15,.07), FRotator(0,-15,0));
    UStaticMeshComponent* FinR = AddShape(TEXT("FinRight"), Cube.Object, FVector(-54,23,0), FVector(.40,.15,.07), FRotator(0,15,0));
    UStaticMeshComponent* JetL = AddShape(TEXT("JetLeft"), Sphere.Object, FVector(-72,-16,-1), FVector(.14,.12,.12), FRotator::ZeroRotator);
    UStaticMeshComponent* JetR = AddShape(TEXT("JetRight"), Sphere.Object, FVector(-72,16,-1), FVector(.14,.12,.12), FRotator::ZeroRotator);
    Hull->SetCastShadow(true);

    Rider = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("MannySource"));
    Rider->SetupAttachment(RiderRig);
    Rider->SetSkeletalMesh(Manny.Object);
    Rider->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Rider->SetRelativeLocation(FVector(0,0,7));
    Rider->SetRelativeRotation(FRotator(0,-65,0));
    Rider->SetVisibility(false, false);
    Rider->SetHiddenInGame(true);
    Rider->VisibilityBasedAnimTickOption = EVisibilityBasedAnimTickOption::AlwaysTickPoseAndRefreshBones;

    RiderPose = CreateDefaultSubobject<UPoseableMeshComponent>(TEXT("Manny"));
    RiderPose->SetupAttachment(RiderRig);
    RiderPose->SetSkinnedAssetAndUpdate(Manny.Object);
    RiderPose->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    RiderPose->SetRelativeLocation(FVector(0,0,7));
    RiderPose->SetRelativeRotation(FRotator(0,-65,0));
    RiderPose->SetCastShadow(true);

    CameraArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraArm"));
    CameraArm->SetupAttachment(Collision);
    CameraArm->SetRelativeLocation(FVector(0,0,100));
    CameraArm->SetRelativeRotation(FRotator(-12,0,0));
    CameraArm->TargetArmLength = 390.f;
    CameraArm->bDoCollisionTest = false;
    CameraArm->bEnableCameraLag = true;
    CameraArm->CameraLagSpeed = 10.f;
    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraArm, USpringArmComponent::SocketName);
}

void ABluBoardPawn::BeginPlay()
{
    Super::BeginPlay();
    StartTransform = GetActorTransform();
    VelocityDir = GetActorForwardVector().GetSafeNormal2D();
    if (UAnimSequence* Idle = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/Characters/Mannequins/Anims/Unarmed/MM_Idle.MM_Idle")))
    {
        Rider->PlayAnimation(Idle, true);
    }
    UMaterialInterface* Dark = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/Board/M_BoardDark.M_BoardDark"));
    UMaterialInterface* Blue = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/Board/M_BoardBlue.M_BoardBlue"));
    UMaterialInterface* Jet = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/Board/M_BoardJet.M_BoardJet"));
    auto SetShapeMaterial = [this](const TCHAR* Name, UMaterialInterface* Material)
    {
        if (!Material) return;
        TArray<UStaticMeshComponent*> Parts;
        GetComponents(Parts);
        for (UStaticMeshComponent* Part : Parts)
            if (Part->GetFName() == FName(Name)) Part->SetMaterial(0, Material);
    };
    SetShapeMaterial(TEXT("Hull"), Dark);
    SetShapeMaterial(TEXT("DeckStripe"), Blue);
    SetShapeMaterial(TEXT("FinLeft"), Blue);
    SetShapeMaterial(TEXT("FinRight"), Blue);
    SetShapeMaterial(TEXT("JetLeft"), Jet);
    SetShapeMaterial(TEXT("JetRight"), Jet);
    SetStatus(TEXT("PUSH & PULL READY"), TEXT("E / RB shift UP in green  ·  X / F boost  ·  Space / B drift fast turns"), 4.5f, false);
}

void ABluBoardPawn::SetupPlayerInputComponent(UInputComponent* Input)
{
    Super::SetupPlayerInputComponent(Input);
    Input->BindAxis(TEXT("BoardThrottle"), this, &ABluBoardPawn::SetThrottle);
    Input->BindAxis(TEXT("BoardBrake"), this, &ABluBoardPawn::SetBrake);
    Input->BindAxis(TEXT("BoardSteer"), this, &ABluBoardPawn::SetSteer);
    Input->BindAction(TEXT("BoardBoost"), IE_Pressed, this, &ABluBoardPawn::BoostPressed);
    Input->BindAction(TEXT("BoardBoost"), IE_Released, this, &ABluBoardPawn::BoostReleased);
    Input->BindAction(TEXT("BoardShiftUp"), IE_Pressed, this, &ABluBoardPawn::ShiftUpPressed);
    Input->BindAction(TEXT("BoardShiftDown"), IE_Pressed, this, &ABluBoardPawn::ShiftDownPressed);
    Input->BindAction(TEXT("BoardDrift"), IE_Pressed, this, &ABluBoardPawn::DriftPressed);
    Input->BindAction(TEXT("BoardDrift"), IE_Released, this, &ABluBoardPawn::DriftReleased);
    Input->BindAction(TEXT("BoardReset"), IE_Pressed, this, &ABluBoardPawn::ResetBoard);
}

float ABluBoardPawn::GetGearTopSpeed(int32 InGear) const
{
    switch (FMath::Clamp(InGear, 1, MaxGear))
    {
        case 1: return 1100.f;
        case 2: return 1750.f;
        case 3: return 2450.f;
        default: return 3150.f;
    }
}

float ABluBoardPawn::GetGearFloorSpeed(int32 InGear) const
{
    switch (FMath::Clamp(InGear, 1, MaxGear))
    {
        case 1: return 0.f;
        case 2: return 720.f;
        case 3: return 1320.f;
        default: return 1950.f;
    }
}

float ABluBoardPawn::GetGearAccelMultiplier(int32 InGear) const
{
    switch (FMath::Clamp(InGear, 1, MaxGear))
    {
        case 1: return 1.25f;
        case 2: return 1.05f;
        case 3: return 0.90f;
        default: return 0.78f;
    }
}

void ABluBoardPawn::SetStatus(const FString& Title, const FString& Subtext, float Duration, bool bWarning)
{
    StatusMessage = Title;
    StatusSubtext = Subtext;
    StatusTimeRemaining = Duration;
    bStatusIsWarning = bWarning;
}

void ABluBoardPawn::TriggerWipeout(const FString& Title, const FString& Subtext)
{
    if (bIsWipedOut || GraceTimer > 0.f) return;
    bIsWipedOut = true;
    WipeoutTimer = WipeoutDuration;
    WipeoutCount++;
    bIsDrifting = false;
    bWasDrifting = false;
    DriftChargeTime = 0.f;
    SyncBurstTimer = 0.f;
    bBoostLocked = true;
    SetStatus(Title, Subtext, WipeoutDuration + 0.8f, true);
}

void ABluBoardPawn::SetThrottle(float Value) { Throttle = FMath::Clamp(Value, 0.f, 1.f); }
void ABluBoardPawn::SetBrake(float Value) { Brake = FMath::Clamp(Value, 0.f, 1.f); }
void ABluBoardPawn::SetSteer(float Value) { Steer = FMath::Clamp(Value, -1.f, 1.f); }
void ABluBoardPawn::BoostPressed() { bBoostHeld = true; }
void ABluBoardPawn::BoostReleased() { bBoostHeld = false; }
void ABluBoardPawn::DriftPressed() { bDriftHeld = true; }
void ABluBoardPawn::DriftReleased() { bDriftHeld = false; }

void ABluBoardPawn::ShiftUpPressed()
{
    if (bIsWipedOut) return;
    if (Gear >= MaxGear)
    {
        SetStatus(TEXT("TOP GEAR"), TEXT("Ease off gas to stay in the green zone!"), 1.0f, false);
        return;
    }
    if (Pulse >= SweetSpotMin && Pulse <= SweetSpotMax)
    {
        // Perfect Blu Sync shift
        Gear++;
        Pulse = 0.40f;
        Overload = FMath::Max(0.f, Overload - 28.f);
        Balance = FMath::Min(100.f, Balance + 14.f);
        Energy = FMath::Min(100.f, Energy + 10.f);
        Speed = FMath::Min(GetGearTopSpeed(Gear), Speed + 240.f);
        SyncBurstTimer = 0.7f;
        bBoostLocked = false;
        SetStatus(FString::Printf(TEXT("PERFECT SYNC  ·  GEAR %d"), Gear), TEXT("Clean surge! Keep pushing and pulling."), 1.3f, false);
    }
    else if (Pulse < SweetSpotMin * 0.75f)
    {
        // Shifted too early — bog down slightly
        Gear++;
        Pulse = 0.20f;
        Speed *= 0.88f;
        SetStatus(TEXT("EARLY SHIFT"), TEXT("Wait for the green zone before shifting up."), 1.2f, false);
    }
    else if (Pulse > SweetSpotMax)
    {
        // Rough redline shift
        Gear++;
        Pulse = 0.56f;
        Overload = FMath::Min(100.f, Overload + 10.f);
        Balance = FMath::Max(10.f, Balance - 12.f);
        SetStatus(TEXT("ROUGH SHIFT"), TEXT("Shifted in redline — balance rattled!"), 1.2f, true);
    }
    else
    {
        // Good shift (just below sweet spot)
        Gear++;
        Pulse = 0.34f;
        Overload = FMath::Max(0.f, Overload - 12.f);
        Speed = FMath::Min(GetGearTopSpeed(Gear), Speed + 90.f);
        SetStatus(FString::Printf(TEXT("SHIFT UP  ·  GEAR %d"), Gear), TEXT(""), 0.9f, false);
    }
}

void ABluBoardPawn::ShiftDownPressed()
{
    if (bIsWipedOut || Gear <= 1) return;
    Gear--;
    Pulse = FMath::Clamp(Pulse + 0.16f, 0.28f, 0.82f);
    Overload = FMath::Max(0.f, Overload - 10.f);
    Speed = FMath::Min(Speed, GetGearTopSpeed(Gear) * 1.06f);
    SetStatus(FString::Printf(TEXT("DOWNSHIFT  ·  GEAR %d"), Gear), TEXT("Torque ready for cornering."), 0.9f, false);
}

void ABluBoardPawn::ResetBoard()
{
    SetActorTransform(StartTransform, false, nullptr, ETeleportType::TeleportPhysics);
    VelocityDir = GetActorForwardVector().GetSafeNormal2D();
    Speed = 0.f;
    Gear = 1;
    Pulse = 0.f;
    Overload = 0.f;
    Energy = 100.f;
    Balance = 100.f;
    bBoostLocked = false;
    bIsBoosting = false;
    bIsDrifting = false;
    bWasDrifting = false;
    bIsWipedOut = false;
    bInSweetSpot = false;
    bInRedline = false;
    WipeoutTimer = 0.f;
    GraceTimer = 0.f;
    SyncBurstTimer = 0.f;
    DriftChargeTime = 0.f;
    SlipAngleDeg = 0.f;
    Bank = 0.f;
    PitchVisual = 0.f;
    PoseCrouch = 0.f;
    PoseLeanSide = 0.f;
    PoseLeanFwd = 0.f;
    PoseArmSpread = 0.f;
    SetStatus(TEXT("BOARD RESET"), TEXT("Ready for launch."), 1.2f, false);
}

void ABluBoardPawn::UpdateRiderPose(float Dt)
{
    if (!Rider || !RiderPose || !RiderPose->GetSkinnedAsset()) return;

    // Start from Manny's live idle pose so subtle breathing stays intact.
    RiderPose->CopyPoseFromSkeletalComponent(Rider);

    const float Speed01 = FMath::Clamp(Speed / 3150.f, 0.f, 1.f);
    const float TurnMag = FMath::Abs(Steer);
    const float LowBal01 = FMath::Clamp((55.f - Balance) / 55.f, 0.f, 1.f);

    float TargetCrouch = 0.30f + 0.32f * Speed01 + (bIsDrifting ? 0.24f : 0.f) + (bIsBoosting ? 0.20f : 0.f) + 0.16f * LowBal01;
    float TargetLeanSide = -Steer * (0.45f + 0.55f * Speed01) * (bIsDrifting ? 1.25f : 0.9f);
    float TargetLeanFwd = Throttle * 0.38f + (bIsBoosting ? 0.52f : 0.f) + (SyncBurstTimer > 0.f ? 0.30f : 0.f) - Brake * 0.55f + (bIsDrifting ? 0.18f : 0.f);
    float TargetArmSpread = 0.14f + 0.38f * TurnMag * Speed01 + (bIsDrifting ? 0.36f : 0.f) + 0.44f * LowBal01;

    if (bIsWipedOut)
    {
        TargetCrouch = 0.92f;
        TargetLeanSide = FMath::Sin(Clock * 15.f) * 0.95f;
        TargetLeanFwd = -0.35f;
        TargetArmSpread = 0.95f;
    }
    else if (LowBal01 > 0.2f || bInRedline)
    {
        const float ShakeAmp = FMath::Max(LowBal01 * 0.28f, bInRedline ? 0.14f : 0.f);
        TargetLeanSide += FMath::Sin(Clock * 17.f) * ShakeAmp;
    }

    PoseCrouch = FMath::FInterpTo(PoseCrouch, FMath::Clamp(TargetCrouch, 0.f, 1.05f), Dt, 8.f);
    PoseLeanSide = FMath::FInterpTo(PoseLeanSide, FMath::Clamp(TargetLeanSide, -1.35f, 1.35f), Dt, 9.f);
    PoseLeanFwd = FMath::FInterpTo(PoseLeanFwd, FMath::Clamp(TargetLeanFwd, -0.7f, 1.15f), Dt, 7.f);
    PoseArmSpread = FMath::FInterpTo(PoseArmSpread, FMath::Clamp(TargetArmSpread, 0.f, 1.1f), Dt, 7.f);

    // Snapshot unmodified component-space transforms before editing hierarchy top-down.
    auto GetRotCS = [this](const FName Bone) { return RiderPose->GetBoneRotationByName(Bone, EBoneSpaces::ComponentSpace).Quaternion(); };
    const FVector BasePelvisLoc = RiderPose->GetBoneLocationByName(TEXT("pelvis"), EBoneSpaces::ComponentSpace);
    const FQuat BasePelvisRot = GetRotCS(TEXT("pelvis"));
    const FQuat BaseThighL = GetRotCS(TEXT("thigh_l"));
    const FQuat BaseThighR = GetRotCS(TEXT("thigh_r"));
    const FQuat BaseCalfL = GetRotCS(TEXT("calf_l"));
    const FQuat BaseCalfR = GetRotCS(TEXT("calf_r"));
    const FQuat BaseFootL = GetRotCS(TEXT("foot_l"));
    const FQuat BaseFootR = GetRotCS(TEXT("foot_r"));
    const FQuat BaseSpine1 = GetRotCS(TEXT("spine_01"));
    const FQuat BaseSpine2 = GetRotCS(TEXT("spine_02"));
    const FQuat BaseSpine3 = GetRotCS(TEXT("spine_03"));
    const FQuat BaseNeck = GetRotCS(TEXT("neck_01"));
    const FQuat BaseHead = GetRotCS(TEXT("head"));
    const FQuat BaseUpperArmL = GetRotCS(TEXT("upperarm_l"));
    const FQuat BaseUpperArmR = GetRotCS(TEXT("upperarm_r"));
    const FQuat BaseLowerArmL = GetRotCS(TEXT("lowerarm_l"));
    const FQuat BaseLowerArmR = GetRotCS(TEXT("lowerarm_r"));

    // Manny mesh CS axes: +Y forward, +X left, +Z up.
    const FVector AxisLeft = FVector::XAxisVector;
    const FVector AxisFwd = FVector::YAxisVector;
    const FVector AxisUp = FVector::ZAxisVector;
    auto RotAxis = [](const FVector& Axis, float Deg) { return FQuat(Axis, FMath::DegreesToRadians(Deg)); };

    // Legs: inside leg presses slightly deeper when carving/bracing a turn.
    const float BaseKneeDeg = 12.f + PoseCrouch * 26.f;
    const float LeftKneeDeg = BaseKneeDeg + FMath::Max(0.f, -Steer) * 7.f;
    const float RightKneeDeg = BaseKneeDeg + FMath::Max(0.f, Steer) * 7.f;

    // Exact leg shortening so Manny's boots stay planted on the board deck at every crouch depth.
    const float PelvisDrop = 84.f * (1.f - FMath::Cos(FMath::DegreesToRadians(BaseKneeDeg)));
    const FQuat PelvisTilt = RotAxis(AxisFwd, PoseLeanSide * 9.f) * RotAxis(AxisLeft, -PoseLeanFwd * 7.f);
    RiderPose->SetBoneLocationByName(TEXT("pelvis"), BasePelvisLoc + FVector(0.f, 0.f, -PelvisDrop), EBoneSpaces::ComponentSpace);
    RiderPose->SetBoneRotationByName(TEXT("pelvis"), (PelvisTilt * BasePelvisRot).Rotator(), EBoneSpaces::ComponentSpace);

    RiderPose->SetBoneRotationByName(TEXT("thigh_l"), (RotAxis(AxisLeft, LeftKneeDeg) * BaseThighL).Rotator(), EBoneSpaces::ComponentSpace);
    RiderPose->SetBoneRotationByName(TEXT("thigh_r"), (RotAxis(AxisLeft, RightKneeDeg) * BaseThighR).Rotator(), EBoneSpaces::ComponentSpace);
    RiderPose->SetBoneRotationByName(TEXT("calf_l"), (RotAxis(AxisLeft, -LeftKneeDeg * 1.0f) * BaseCalfL).Rotator(), EBoneSpaces::ComponentSpace);
    RiderPose->SetBoneRotationByName(TEXT("calf_r"), (RotAxis(AxisLeft, -RightKneeDeg * 1.0f) * BaseCalfR).Rotator(), EBoneSpaces::ComponentSpace);
    // Keep soles planted flat on the board deck.
    RiderPose->SetBoneRotationByName(TEXT("foot_l"), BaseFootL.Rotator(), EBoneSpaces::ComponentSpace);
    RiderPose->SetBoneRotationByName(TEXT("foot_r"), BaseFootR.Rotator(), EBoneSpaces::ComponentSpace);

    // Torso: leans forward on gas/boost, back on brake, and braces laterally into turns.
    const float LeanFwdDeg = -PoseLeanFwd * 24.f;
    const float LeanSideDeg = PoseLeanSide * 22.f;
    const FQuat SpineDelta1 = RotAxis(AxisFwd, LeanSideDeg * 0.35f) * RotAxis(AxisLeft, LeanFwdDeg * 0.35f) * RotAxis(AxisUp, -8.f);
    const FQuat SpineDelta2 = RotAxis(AxisFwd, LeanSideDeg * 0.70f) * RotAxis(AxisLeft, LeanFwdDeg * 0.70f) * RotAxis(AxisUp, -14.f);
    const FQuat SpineDelta3 = RotAxis(AxisFwd, LeanSideDeg * 1.00f) * RotAxis(AxisLeft, LeanFwdDeg * 1.00f) * RotAxis(AxisUp, -18.f);
    RiderPose->SetBoneRotationByName(TEXT("spine_01"), (SpineDelta1 * BaseSpine1).Rotator(), EBoneSpaces::ComponentSpace);
    RiderPose->SetBoneRotationByName(TEXT("spine_02"), (SpineDelta2 * BaseSpine2).Rotator(), EBoneSpaces::ComponentSpace);
    RiderPose->SetBoneRotationByName(TEXT("spine_03"), (SpineDelta3 * BaseSpine3).Rotator(), EBoneSpaces::ComponentSpace);

    // Head tracks forward down the board nose and subtly glances into the turn.
    const float HeadYawDeg = -25.f + Steer * 11.f;
    const FQuat NeckDelta = RotAxis(AxisUp, HeadYawDeg * 0.45f) * RotAxis(AxisFwd, LeanSideDeg * 0.2f);
    const FQuat HeadDelta = RotAxis(AxisUp, HeadYawDeg) * RotAxis(AxisFwd, LeanSideDeg * 0.1f) * RotAxis(AxisLeft, 4.f);
    RiderPose->SetBoneRotationByName(TEXT("neck_01"), (NeckDelta * BaseNeck).Rotator(), EBoneSpaces::ComponentSpace);
    RiderPose->SetBoneRotationByName(TEXT("head"), (HeadDelta * BaseHead).Rotator(), EBoneSpaces::ComponentSpace);

    // Arms raise wider to counterbalance drifts, fast turns, and low balance.
    const float ArmLiftDeg = 14.f + PoseArmSpread * 38.f;
    const float ArmBias = PoseLeanSide * 10.f; // counter-balance slightly toward outside of turn
    const FQuat UpperLDelta = RotAxis(AxisFwd, -(ArmLiftDeg - ArmBias)) * RotAxis(AxisLeft, -8.f) * RotAxis(AxisUp, -16.f);
    const FQuat UpperRDelta = RotAxis(AxisFwd, +(ArmLiftDeg + ArmBias)) * RotAxis(AxisLeft, 8.f) * RotAxis(AxisUp, -16.f);
    RiderPose->SetBoneRotationByName(TEXT("upperarm_l"), (UpperLDelta * BaseUpperArmL).Rotator(), EBoneSpaces::ComponentSpace);
    RiderPose->SetBoneRotationByName(TEXT("upperarm_r"), (UpperRDelta * BaseUpperArmR).Rotator(), EBoneSpaces::ComponentSpace);
    RiderPose->SetBoneRotationByName(TEXT("lowerarm_l"), (RotAxis(AxisLeft, 24.f) * UpperLDelta * BaseLowerArmL).Rotator(), EBoneSpaces::ComponentSpace);
    RiderPose->SetBoneRotationByName(TEXT("lowerarm_r"), (RotAxis(AxisLeft, 24.f) * UpperRDelta * BaseLowerArmR).Rotator(), EBoneSpaces::ComponentSpace);
}

void ABluBoardPawn::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    const float Dt = FMath::Min(DeltaSeconds, 0.05f);
    Clock += Dt;
    GraceTimer = FMath::Max(0.f, GraceTimer - Dt);
    SyncBurstTimer = FMath::Max(0.f, SyncBurstTimer - Dt);
    if (StatusTimeRemaining > 0.f) StatusTimeRemaining = FMath::Max(0.f, StatusTimeRemaining - Dt);

    if (bIsWipedOut)
    {
        WipeoutTimer -= Dt;
        Speed = FMath::FInterpConstantTo(Speed, 0.f, Dt, 1700.f);
        Pulse = FMath::FInterpTo(Pulse, 0.f, Dt, 6.f);
        Overload = FMath::FInterpTo(Overload, 0.f, Dt, 45.f);
        Balance = FMath::FInterpTo(Balance, 75.f, Dt, 45.f);
        SlipAngleDeg = FMath::FInterpTo(SlipAngleDeg, 0.f, Dt, 5.f);

        FVector Destination = GetActorLocation() + VelocityDir * Speed * Dt;
        FHitResult Surface;
        FCollisionQueryParams Params(SCENE_QUERY_STAT(BoardHover), false, this);
        if (GetWorld()->LineTraceSingleByChannel(Surface, Destination + FVector(0,0,130), Destination - FVector(0,0,500), ECC_Visibility, Params))
        {
            const float Height = Surface.ImpactPoint.Z + HoverHeight * 0.72f;
            Destination.Z = FMath::FInterpTo(Destination.Z, Height, Dt, 8.f);
        }
        SetActorLocation(Destination, true);

        const float Wobble = FMath::Sin(Clock * 16.f) * 38.f * FMath::Clamp(WipeoutTimer / WipeoutDuration, 0.f, 1.f);
        Bank = FMath::FInterpTo(Bank, Wobble, Dt, 14.f);
        PitchVisual = FMath::FInterpTo(PitchVisual, -12.f, Dt, 8.f);
        RiderRig->SetRelativeRotation(FRotator(PitchVisual, 0.f, Bank));
        UpdateRiderPose(Dt);
        FollowCamera->SetFieldOfView(FMath::FInterpTo(FollowCamera->FieldOfView, 64.f, Dt, 3.f));

        if (WipeoutTimer <= 0.f)
        {
            bIsWipedOut = false;
            Gear = 1;
            Pulse = 0.18f;
            Overload = 0.f;
            Balance = 78.f;
            Energy = FMath::Max(60.f, Energy);
            bBoostLocked = false;
            GraceTimer = 1.0f;
            VelocityDir = GetActorForwardVector().GetSafeNormal2D();
            SetStatus(TEXT("BACK ONLINE"), TEXT("Gear 1  ·  Feather throttle & drift corners."), 1.5f, false);
        }
        return;
    }

    // 1. Stick-shift Push & Pull (Pulse / RPM + Boost + Overload)
    const float GearTop = GetGearTopSpeed(Gear);
    const float GearFloor = GetGearFloorSpeed(Gear);
    const float SpeedInGear = FMath::Clamp((Speed - GearFloor) / FMath::Max(1.f, GearTop - GearFloor), 0.f, 1.25f);
    bIsBoosting = bBoostHeld && Throttle > 0.1f && Brake < 0.1f && !bBoostLocked && !bIsWipedOut;

    if (Throttle > 0.1f && Brake < 0.1f)
    {
        // Pushing throttle builds Pulse faster when near the top of the gear or boosting
        const float BoostRevBonus = bIsBoosting ? 0.34f : 0.f;
        const float RevRate = (0.34f + 0.42f * SpeedInGear + BoostRevBonus) * Throttle * (Gear == MaxGear && !bIsBoosting ? 0.72f : 1.0f);
        Pulse = FMath::Clamp(Pulse + RevRate * Dt, 0.f, 1.f);
        // Natural ceiling pull if gently feathering throttle without boost
        if (!bIsBoosting && Throttle < 0.75f && Pulse > SweetSpotMax - 0.04f)
        {
            Pulse = FMath::FInterpTo(Pulse, SweetSpotMin + (SweetSpotMax - SweetSpotMin) * (Throttle / 0.75f), Dt, 3.f);
        }
    }
    else
    {
        // Pulling back off gas lets Pulse relax smoothly
        const float RelaxRate = Brake > 0.1f ? 0.95f : 0.46f;
        Pulse = FMath::Clamp(Pulse - RelaxRate * Dt, 0.f, 1.f);
    }

    bInSweetSpot = (Pulse >= SweetSpotMin && Pulse <= SweetSpotMax);
    bInRedline = (Pulse > SweetSpotMax);

    if (bInRedline && Throttle > 0.15f)
    {
        const float RedlineDepth = FMath::Clamp((Pulse - SweetSpotMax) / FMath::Max(0.01f, 1.f - SweetSpotMax), 0.25f, 1.f);
        Overload = FMath::Clamp(Overload + RedlineBuildRate * (0.75f + 0.75f * RedlineDepth) * Throttle * Dt, 0.f, 100.f);
        Energy = FMath::Clamp(Energy - (10.f + 10.f * RedlineDepth) * Dt, 0.f, 100.f);
    }
    else
    {
        // Pulling back cools Overload faster in neutral/coast or green zone
        const float CoolMult = Throttle < 0.15f ? 1.35f : (bInSweetSpot ? 0.65f : 1.0f);
        Overload = FMath::Clamp(Overload - OverloadCoolRate * CoolMult * Dt, 0.f, 100.f);
        Energy = FMath::Clamp(Energy + (Throttle < 0.15f ? 11.f : (bInSweetSpot ? 5.f : 3.f)) * Dt, 0.f, 100.f);
    }

    // Boosting (X / F) adds raw Blu thrust at the cost of faster Overload heat buildup
    if (bIsBoosting)
    {
        Overload = FMath::Clamp(Overload + BoostOverloadRate * Dt, 0.f, 100.f);
        Energy = FMath::Clamp(Energy - 12.f * Dt, 0.f, 100.f);
    }

    bBoostLocked = (Overload >= 75.f || Balance <= 25.f);

    if (Overload >= 100.f)
    {
        TriggerWipeout(TEXT("ENERGY OVERLOAD WIPEOUT"), TEXT("Ease off gas / boost or shift UP in the green zone!"));
        return;
    }

    // 2. Speed & Gear Target
    const float BurstBonus = (SyncBurstTimer > 0.f ? 220.f : 0.f) + (bIsBoosting ? BoostSpeedBonus : 0.f);
    float TargetSpeed = GearTop * FMath::Clamp(Throttle, 0.f, 1.f) + BurstBonus;
    if (bInSweetSpot && Throttle > 0.15f) TargetSpeed += 120.f;
    if (Brake > 0.1f) TargetSpeed = FMath::Lerp(TargetSpeed, 0.f, Brake);

    // Light auto-downshift so players never bog to a halt in high gear
    if (Gear > 1 && Speed < GearFloor * 0.72f)
    {
        Gear--;
        Pulse = FMath::Max(Pulse, 0.30f);
    }

    const float EffectiveAccel = Acceleration * GetGearAccelMultiplier(Gear) * (SyncBurstTimer > 0.f ? 1.55f : 1.f) * (bIsBoosting ? 1.45f : 1.f);
    const float DecelRate = Brake > 0.1f ? 1750.f : (Throttle < 0.1f ? 500.f : EffectiveAccel);
    Speed = FMath::FInterpConstantTo(Speed, TargetSpeed, Dt, DecelRate);

    // 3. Drifting & High-Speed Balance
    const bool bCanDrift = bDriftHeld && Speed > DriftMinSpeed && FMath::Abs(Steer) > 0.08f;
    bIsDrifting = bCanDrift;

    if (bIsDrifting)
    {
        DriftChargeTime += Dt;
        // Gentle carve scrub so drifting is tactical
        if (Throttle > 0.85f) Speed = FMath::Max(DriftMinSpeed, Speed - 120.f * Dt);
    }
    else if (bWasDrifting)
    {
        // Reward releasing a clean sustained carve
        if (DriftChargeTime >= 0.45f && !bInRedline && Balance > 25.f)
        {
            Speed = FMath::Min(GetGearTopSpeed(Gear) + 200.f, Speed + 190.f);
            Balance = FMath::Min(100.f, Balance + 9.f);
            Overload = FMath::Max(0.f, Overload - 10.f);
            SyncBurstTimer = FMath::Max(SyncBurstTimer, 0.45f);
            SetStatus(TEXT("CARVE BOOST!"), TEXT("Clean drift exit!"), 1.0f, false);
        }
        DriftChargeTime = 0.f;
    }
    bWasDrifting = bIsDrifting;

    // Balance physics: hard un-drifted turns at high speed punish balance sharply
    const float HighSpeedFactor = FMath::GetMappedRangeValueClamped(
        FVector2D(HighSpeedTurnThreshold, 2550.f), FVector2D(0.f, 1.f), Speed);
    const float SteerMag = FMath::Abs(Steer);
    if (SteerMag > 0.1f)
    {
        if (bIsDrifting)
        {
            // Proper drift protects balance; feathering gas during drift actually stabilizes it!
            const float DriftBalanceDelta = Throttle < 0.65f ? 14.f : (-8.f * HighSpeedFactor);
            Balance = FMath::Clamp(Balance + DriftBalanceDelta * Dt, 0.f, 100.f);
        }
        else
        {
            // Un-drifted high-speed cornering rapidly eats balance
            const float LowSpeedRecovery = (1.f - HighSpeedFactor) * 10.f;
            const float TurnStress = SteerMag * (HighSpeedFactor * (0.45f + 0.55f * HighSpeedFactor)) * UnDriftedTurnBalanceDrain;
            Balance = FMath::Clamp(Balance + (LowSpeedRecovery - TurnStress) * Dt, 0.f, 100.f);
        }
    }
    else
    {
        // Going straight lets you recover balance smoothly
        Balance = FMath::Clamp(Balance + (bInRedline ? 4.f : 18.f) * Dt, 0.f, 100.f);
    }

    if (Balance <= 0.f)
    {
        TriggerWipeout(TEXT("HIGH-SPEED TURN WIPEOUT"), TEXT("Hold Space / B to drift through fast corners!"));
        return;
    }

    // 4. Steering & Slip Angle Motion
    const float SpeedSteerScale = FMath::Clamp(Speed / CruiseSpeed, 0.22f, 1.f);
    const float EffectiveTurnRate = TurnRate * (bIsDrifting ? DriftTurnMultiplier : 1.f);
    AddActorWorldRotation(FRotator(0.f, Steer * EffectiveTurnRate * SpeedSteerScale * Dt, 0.f));

    const FVector Forward = GetActorForwardVector().GetSafeNormal2D();
    const float GripRate = bIsDrifting ? 2.4f : 9.5f;
    VelocityDir = FMath::VInterpTo(VelocityDir, Forward, Dt, GripRate).GetSafeNormal2D();
    if (VelocityDir.IsNearlyZero()) VelocityDir = Forward;

    const float CrossZ = FVector::CrossProduct(VelocityDir, Forward).Z;
    const float Dot = FMath::Clamp(FVector::DotProduct(VelocityDir, Forward), -1.f, 1.f);
    SlipAngleDeg = FMath::RadiansToDegrees(FMath::Acos(Dot)) * FMath::Sign(CrossZ);

    FVector Destination = GetActorLocation() + VelocityDir * Speed * Dt;
    FHitResult Surface;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(BoardHover), false, this);
    if (GetWorld()->LineTraceSingleByChannel(Surface, Destination + FVector(0,0,130), Destination - FVector(0,0,500), ECC_Visibility, Params))
    {
        const float Height = Surface.ImpactPoint.Z + HoverHeight + FMath::Sin(Clock * 3.f) * 7.f;
        Destination.Z = FMath::FInterpTo(Destination.Z, Height, Dt, 9.f);
    }
    FHitResult Hit;
    SetActorLocation(Destination, true, &Hit);
    if (Hit.bBlockingHit)
    {
        Speed *= 0.45f;
        Balance = FMath::Max(0.f, Balance - 28.f);
        Overload = FMath::Min(100.f, Overload + 12.f);
        if (Balance <= 0.f)
        {
            TriggerWipeout(TEXT("IMPACT WIPEOUT"), TEXT("Watch the slalom markers!"));
            return;
        }
        SetStatus(TEXT("COLLISION"), TEXT("Lost balance & momentum."), 1.0f, true);
    }

    // 5. Visuals & Dynamic Camera
    const float TargetBank = -Steer * (bIsDrifting ? 33.f : 21.f) - (bInRedline ? FMath::Sin(Clock * 24.f) * 3.5f : 0.f);
    const float TargetPitch = FMath::Sin(Clock * 2.5f) * 1.8f + (bIsBoosting || SyncBurstTimer > 0.f ? 5.5f : (Brake > 0.1f ? -4.5f : Throttle * 2.2f));
    Bank = FMath::FInterpTo(Bank, TargetBank, Dt, bIsDrifting ? 8.f : 6.f);
    PitchVisual = FMath::FInterpTo(PitchVisual, TargetPitch, Dt, 7.f);
    RiderRig->SetRelativeRotation(FRotator(PitchVisual, FMath::Clamp(SlipAngleDeg * 0.35f, -14.f, 14.f), Bank));
    UpdateRiderPose(Dt);

    const float TargetFov = 64.f + FMath::Clamp(Speed / 3150.f, 0.f, 1.f) * 14.f + (SyncBurstTimer > 0.f ? 5.f : 0.f) + (bIsBoosting ? 7.f : 0.f);
    FollowCamera->SetFieldOfView(FMath::FInterpTo(FollowCamera->FieldOfView, TargetFov, Dt, 4.f));
    CameraArm->TargetArmLength = FMath::FInterpTo(CameraArm->TargetArmLength, 385.f + (Speed / 3150.f) * 55.f, Dt, 4.f);
}
