#include "SFPNumberFormatting.h"
#include "Internationalization/Internationalization.h"
FString FSFPNumberFormatting::Decimal(const double Value, const int32 MaxFractionalDigits)
{
    if(!FMath::IsFinite(Value)) return TEXT("—");
    const int32 Digits=FMath::Clamp(MaxFractionalDigits,0,6);
    const double Threshold=0.5*FMath::Pow(10.0,-Digits);
    const double DisplayValue=FMath::Abs(Value)<Threshold?0.0:Value;
    FNumberFormattingOptions Options;
    Options.SetUseGrouping(true);
    Options.SetMinimumFractionalDigits(0);
    Options.SetMaximumFractionalDigits(Digits);
    return FText::AsNumber(DisplayValue,&Options,FInternationalization::Get().GetCurrentLanguage()).ToString();
}
