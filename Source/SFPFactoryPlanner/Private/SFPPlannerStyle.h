#pragma once
#include "CoreMinimal.h"
#include "Styling/CoreStyle.h"
#include "Styling/SlateTypes.h"
#include "Brushes/SlateRoundedBoxBrush.h"
#include "Brushes/SlateDynamicImageBrush.h"
#include "Interfaces/IPluginManager.h"
#include "Misc/Paths.h"
#include "Framework/Application/SlateApplication.h"
#include "Rendering/SlateRenderer.h"

// Owned by this module only: never mutate CoreStyle or another mod's widgets.
namespace SFPPlannerStyle
{
inline const FLinearColor Background(0.009f,0.014f,0.023f,1);
inline const FLinearColor Header(0.015f,0.024f,0.039f,1);
inline const FLinearColor Panel(0.023f,0.035f,0.053f,1);
inline const FLinearColor PanelRaised(0.040f,0.058f,0.080f,1);
inline const FLinearColor Outline(0.085f,0.125f,0.165f,1);
inline const FLinearColor Orange(0.92f,0.34f,0.09f,1);
inline const FLinearColor Yellow(0.97f,0.66f,0.29f,1);
inline const FLinearColor Cyan(0.08f,0.76f,0.87f,1);
inline const FLinearColor Text(0.91f,0.95f,0.98f,1);
inline const FLinearColor MutedText(0.49f,0.61f,0.70f,1);
inline const FSlateBrush* Card()
{
    static const FSlateRoundedBoxBrush Brush(FLinearColor::White,8.0f,Outline,1.0f);
    return &Brush;
}
inline const FButtonStyle& Button()
{
    static const FButtonStyle Style = []{
        FButtonStyle S = FCoreStyle::Get().GetWidgetStyle<FButtonStyle>(TEXT("Button"));
        S.SetNormal(FSlateRoundedBoxBrush(PanelRaised,6.0f,Outline,1.0f));
        S.SetHovered(FSlateRoundedBoxBrush(FLinearColor(0.065f,0.10f,0.14f,1),6.0f,Cyan,1.0f));
        S.SetPressed(FSlateRoundedBoxBrush(Panel,6.0f,Cyan,1.0f));
        S.SetDisabled(FSlateRoundedBoxBrush(Header,6.0f));
        S.SetNormalPadding(FMargin(12,8)); S.SetPressedPadding(FMargin(12,8));
        S.SetNormalForeground(Text); S.SetHoveredForeground(FLinearColor::White);
        S.SetPressedForeground(Cyan); S.SetDisabledForeground(MutedText);
        return S;
    }();
    return Style;
}
inline const FButtonStyle& PrimaryButton()
{
    static const FButtonStyle Style = []{
        FButtonStyle S = Button();
        S.SetNormal(FSlateRoundedBoxBrush(FLinearColor(0.018f,0.21f,0.27f,1),6.0f,Cyan,1.0f));
        S.SetHovered(FSlateRoundedBoxBrush(FLinearColor(0.028f,0.30f,0.37f,1),6.0f,Cyan,1.0f));
        return S;
    }(); return Style;
}
inline const FTextBlockStyle& Body()
{
    static const FTextBlockStyle Style = FTextBlockStyle()
        .SetFont(FCoreStyle::GetDefaultFontStyle(TEXT("Regular"),11)).SetColorAndOpacity(Text);
    return Style;
}
inline const FEditableTextBoxStyle& Input()
{
    static const FEditableTextBoxStyle Style = []{
        FEditableTextBoxStyle S = FCoreStyle::Get().GetWidgetStyle<FEditableTextBoxStyle>(TEXT("NormalEditableTextBox"));
        S.SetBackgroundImageNormal(FSlateRoundedBoxBrush(Background,5.0f,Outline,1.0f));
        S.SetBackgroundImageHovered(FSlateRoundedBoxBrush(Background,5.0f,MutedText,1.0f));
        S.SetBackgroundImageFocused(FSlateRoundedBoxBrush(Background,5.0f,Cyan,1.0f));
        S.SetForegroundColor(Text); S.SetBackgroundColor(FLinearColor::White);
        S.SetPadding(FMargin(10,8));
        return S;
    }(); return Style;
}
inline const FSearchBoxStyle& Search()
{
    static const FSearchBoxStyle Style = []{
        FSearchBoxStyle S = FCoreStyle::Get().GetWidgetStyle<FSearchBoxStyle>(TEXT("SearchBox"));
        S.SetTextBoxStyle(Input()); return S;
    }(); return Style;
}
inline const FCheckBoxStyle& Check()
{
    static const FCheckBoxStyle Style = []{
        FCheckBoxStyle S = FCoreStyle::Get().GetWidgetStyle<FCheckBoxStyle>(TEXT("Checkbox"));
        S.SetUncheckedImage(FSlateRoundedBoxBrush(Background,3.0f,Outline,1.0f));
        S.SetUncheckedHoveredImage(FSlateRoundedBoxBrush(Background,3.0f,Cyan,1.0f));
        FSlateBrush Mark = S.CheckedImage; Mark.TintColor = Cyan;
        S.SetCheckedImage(Mark); S.SetCheckedHoveredImage(Mark); S.SetCheckedPressedImage(Mark);
        return S;
    }(); return Style;
}
inline const FScrollBarStyle& ScrollBar()
{
    static const FScrollBarStyle Style = []{
        FScrollBarStyle S = FCoreStyle::Get().GetWidgetStyle<FScrollBarStyle>(TEXT("ScrollBar"));
        S.SetNormalThumbImage(FSlateRoundedBoxBrush(Outline,4.0f));
        S.SetHoveredThumbImage(FSlateRoundedBoxBrush(MutedText,4.0f));
        S.SetDraggedThumbImage(FSlateRoundedBoxBrush(Cyan,4.0f)); return S;
    }(); return Style;
}
inline const FComboBoxStyle& Combo()
{
    static const FComboBoxStyle Style = []{
        FComboBoxStyle S = FCoreStyle::Get().GetWidgetStyle<FComboBoxStyle>(TEXT("ComboBox"));
        FComboButtonStyle B = S.ComboButtonStyle;
        B.SetButtonStyle(Button()); S.SetComboButtonStyle(B);
        return S;
    }(); return Style;
}
inline const FTableRowStyle& Row()
{
    static const FTableRowStyle Style = []{
        FTableRowStyle S = FCoreStyle::Get().GetWidgetStyle<FTableRowStyle>(TEXT("TableView.Row"));
        S.SetEvenRowBackgroundBrush(FSlateRoundedBoxBrush(Panel,4.0f));
        S.SetOddRowBackgroundBrush(FSlateRoundedBoxBrush(Header,4.0f));
        S.SetEvenRowBackgroundHoveredBrush(FSlateRoundedBoxBrush(PanelRaised,4.0f));
        S.SetOddRowBackgroundHoveredBrush(FSlateRoundedBoxBrush(PanelRaised,4.0f));
        S.SetActiveBrush(FSlateRoundedBoxBrush(FLinearColor(0.025f,0.15f,0.20f,1),4.0f,Cyan,1.0f));
        S.SetInactiveBrush(FSlateRoundedBoxBrush(PanelRaised,4.0f,Outline,1.0f));
        S.SetTextColor(Text); S.SetSelectedTextColor(FLinearColor::White);
        return S;
    }(); return Style;
}
inline const FSlateBrush* Logo()
{
    static TSharedPtr<FSlateDynamicImageBrush> Brush;
    if (!Brush.IsValid())
    {
        const auto Plugin = IPluginManager::Get().FindPlugin(TEXT("SFPFactoryPlanner"));
        if (Plugin.IsValid() && FSlateApplication::IsInitialized())
        {
            const FName Resource(*FPaths::Combine(Plugin->GetBaseDir(),TEXT("Resources/PlannerLogo.png")));
            const FIntPoint Size = FSlateApplication::Get().GetRenderer()->GenerateDynamicImageResource(Resource);
            if (Size.X > 0 && Size.Y > 0)
                Brush = MakeShared<FSlateDynamicImageBrush>(Resource, FVector2D(128,128));
        }
    }
    return Brush.IsValid() ? Brush.Get() : FCoreStyle::Get().GetBrush(TEXT("NoBrush"));
}
}
