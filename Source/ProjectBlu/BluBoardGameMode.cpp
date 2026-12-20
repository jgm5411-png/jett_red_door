#include "BluBoardGameMode.h"
#include "BluBoardPawn.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "GameFramework/PlayerController.h"

ABluBoardGameMode::ABluBoardGameMode()
{
    DefaultPawnClass = ABluBoardPawn::StaticClass();
    HUDClass = ABluBoardHUD::StaticClass();
}

void ABluBoardHUD::DrawHUD()
{
    Super::DrawHUD();
    const ABluBoardPawn* Board = PlayerOwner ? Cast<ABluBoardPawn>(PlayerOwner->GetPawn()) : nullptr;
    if (!Board || !Canvas || !GEngine) return;

    const float S = FMath::Clamp(Canvas->ClipX / 1280.f, 0.7f, 2.f);
    const float W = Canvas->ClipX;
    const float H = Canvas->ClipY;

    const FLinearColor PanelBg(0.02f, 0.06f, 0.10f, 0.84f);
    const FLinearColor TrackBg(0.08f, 0.14f, 0.19f, 0.92f);
    const FLinearColor Cyan(0.20f, 0.92f, 0.88f, 1.f);
    const FLinearColor Green(0.18f, 0.90f, 0.45f, 1.f);
    const FLinearColor Gold(1.0f, 0.72f, 0.22f, 1.f);
    const FLinearColor Red(1.0f, 0.24f, 0.18f, 1.f);
    const FLinearColor Muted(0.68f, 0.80f, 0.86f, 1.f);

    // Subtle red edge flash on wipeout or high overload
    if (Board->bIsWipedOut || Board->Overload > 75.f)
    {
        const float Alpha = Board->bIsWipedOut ? 0.22f : ((Board->Overload - 75.f) / 25.f) * 0.14f;
        DrawRect(FLinearColor(1.f, 0.18f, 0.12f, Alpha), 0.f, 0.f, W, H);
    }

    // Top-left header card: Speed + Gear + Live State
    DrawRect(PanelBg, 24*S, 24*S, 310*S, 84*S);
    DrawRect(Board->bInRedline ? Red : (Board->bInSweetSpot ? Green : Cyan), 24*S, 24*S, 5*S, 84*S);

    DrawText(FString::Printf(TEXT("GEAR %d / %d    %03.0f km/h"), Board->Gear, Board->MaxGear, Board->Speed * 0.036f),
        FLinearColor::White, 42*S, 34*S, GEngine->GetMediumFont(), 1.25f*S, false);

    FString ModeTag = TEXT("CRUISE");
    FLinearColor ModeColor = Muted;
    if (Board->bIsWipedOut) { ModeTag = TEXT("WIPED OUT"); ModeColor = Red; }
    else if (Board->bIsBoosting) { ModeTag = TEXT("BOOSTING!  WATCH OVERLOAD"); ModeColor = Gold; }
    else if (Board->bIsDrifting) { ModeTag = FString::Printf(TEXT("DRIFTING  %.0f°"), FMath::Abs(Board->SlipAngleDeg)); ModeColor = Cyan; }
    else if (Board->bInRedline) { ModeTag = TEXT("REDLINE! EASE OFF GAS"); ModeColor = Red; }
    else if (Board->bInSweetSpot) { ModeTag = Board->Gear < Board->MaxGear ? TEXT("SWEET SPOT — SHIFT UP (RB / E)") : TEXT("SWEET SPOT — FEATHER GAS"); ModeColor = Green; }
    else if (Board->bBoostLocked) { ModeTag = TEXT("BOOST LOCKED — COOL DOWN"); ModeColor = Gold; }

    DrawText(ModeTag, ModeColor, 42*S, 68*S, GEngine->GetSmallFont(), 1.05f*S, false);

    // Top-right card: Wipeout counter
    DrawRect(PanelBg, W - 200*S, 24*S, 176*S, 54*S);
    DrawText(FString::Printf(TEXT("WIPEOUTS  %d"), Board->WipeoutCount),
        Board->WipeoutCount > 0 ? Gold : Muted, W - 184*S, 40*S, GEngine->GetMediumFont(), 1.0f*S, false);

    // Bottom-left gauges: Pulse (with sweet spot & redline zones), Overload, Balance
    const float PanelX = 24*S;
    const float PanelY = H - 178*S;
    const float BarX = PanelX + 18*S;
    const float BarW = 280*S;
    const float BarH = 12*S;

    DrawRect(PanelBg, PanelX, PanelY, 316*S, 140*S);

    // 1. PULSE (RPM) gauge with colored zone backdrop
    const float PulseY = PanelY + 30*S;
    DrawText(FString::Printf(TEXT("PULSE  %.0f%%"), Board->Pulse * 100.f),
        Board->bInRedline ? Red : (Board->bInSweetSpot ? Green : FLinearColor::White),
        BarX, PanelY + 10*S, GEngine->GetSmallFont(), 0.95f*S, false);
    DrawRect(TrackBg, BarX, PulseY, BarW, BarH);
    DrawRect(FLinearColor(0.10f, 0.45f, 0.24f, 0.9f), BarX + BarW * Board->SweetSpotMin, PulseY, BarW * (Board->SweetSpotMax - Board->SweetSpotMin), BarH);
    DrawRect(FLinearColor(0.55f, 0.12f, 0.10f, 0.9f), BarX + BarW * Board->SweetSpotMax, PulseY, BarW * (1.f - Board->SweetSpotMax), BarH);
    const FLinearColor PulseColor = Board->bInRedline ? Red : (Board->bInSweetSpot ? Green : Cyan);
    DrawRect(PulseColor, BarX, PulseY + 2*S, BarW * FMath::Clamp(Board->Pulse, 0.f, 1.f), BarH - 4*S);
    // Needle marker
    DrawRect(FLinearColor::White, BarX + BarW * FMath::Clamp(Board->Pulse, 0.f, 1.f) - 2*S, PulseY - 3*S, 4*S, BarH + 6*S);

    // 2. OVERLOAD gauge
    const float OverY = PanelY + 72*S;
    DrawText(FString::Printf(TEXT("ENERGY OVERLOAD  %.0f%%"), Board->Overload),
        Board->Overload > 65.f ? Red : (Board->Overload > 35.f ? Gold : Muted),
        BarX, PanelY + 52*S, GEngine->GetSmallFont(), 0.95f*S, false);
    DrawRect(TrackBg, BarX, OverY, BarW, BarH);
    const FLinearColor OverColor = Board->Overload > 65.f ? Red : (Board->Overload > 35.f ? Gold : Cyan);
    DrawRect(OverColor, BarX, OverY, BarW * FMath::Clamp(Board->Overload / 100.f, 0.f, 1.f), BarH);

    // 3. BALANCE gauge
    const float BalY = PanelY + 114*S;
    DrawText(FString::Printf(TEXT("BALANCE  %.0f%%"), Board->Balance),
        Board->Balance < 35.f ? Red : (Board->Balance < 60.f ? Gold : Muted),
        BarX, PanelY + 94*S, GEngine->GetSmallFont(), 0.95f*S, false);
    DrawRect(TrackBg, BarX, BalY, BarW, BarH);
    const FLinearColor BalColor = Board->Balance < 35.f ? Red : (Board->Balance < 60.f ? Gold : Cyan);
    DrawRect(BalColor, BarX, BalY, BarW * FMath::Clamp(Board->Balance / 100.f, 0.f, 1.f), BarH);

    // Center notification banner
    if (Board->StatusTimeRemaining > 0.f && !Board->StatusMessage.IsEmpty())
    {
        const float BannerW = 460*S;
        const float BannerH = Board->StatusSubtext.IsEmpty() ? 46*S : 68*S;
        const float BannerX = (W - BannerW) * 0.5f;
        const float BannerY = 100*S;
        DrawRect(PanelBg, BannerX, BannerY, BannerW, BannerH);
        DrawRect(Board->bStatusIsWarning ? Red : Green, BannerX, BannerY, BannerW, 4*S);
        DrawText(Board->StatusMessage, Board->bStatusIsWarning ? Red : FLinearColor::White,
            BannerX + 20*S, BannerY + 12*S, GEngine->GetMediumFont(), 1.15f*S, false);
        if (!Board->StatusSubtext.IsEmpty())
        {
            DrawText(Board->StatusSubtext, Muted,
                BannerX + 20*S, BannerY + 40*S, GEngine->GetSmallFont(), 0.95f*S, false);
        }
    }

    // Bottom controls strip
    DrawText(TEXT("W/RT Gas   S/LT Brake   A D/Stick Steer   X/F Boost   E/RB Shift Up   Q/LB Shift Down   Space/B Drift   R/A Reset"),
        FLinearColor(0.88f, 0.94f, 0.96f, 0.9f), 355*S, H - 30*S, GEngine->GetSmallFont(), 0.88f*S, false);
}
