#include "SFPLocalizationCore.h"
#include <cassert>
#include <iostream>
using namespace SFPLocalizationCore;
int main()
{
    const std::array<std::string,13> Cultures={{"de-DE","en-US","fr-FR","it-IT","es-ES","ja-JP","ko-KR","pl-PL","pt-BR","ru-RU","zh-Hans","zh-Hant","uk-UA"}};
    for (int I=0; I<13; ++I) assert(LanguageIndex(Cultures[I])==I);
    assert(LanguageIndex("zh_TW")==11); assert(LanguageIndex("zh-HK")==11);
    assert(LanguageIndex("zh-CN")==10); assert(LanguageIndex("zh")==10);
    assert(LanguageIndex("pt-PT")==8); assert(LanguageIndex("unknown")==1);
    for (const Entry& E : Entries)
        for (int L=0;L<13;++L)
            if (Select(E.Text[0],E.Text[1],Cultures[L]) != E.Text[L])
            { std::cerr<<"Catalog mismatch "<<E.Text[0]<<" lang "<<Cultures[L]<<"\n"; return 1; }
    for (const Entry& E : Entries)
        for (int L=1; L<13; ++L)
            assert(Translate(E.Text[L],Cultures[L]) == E.Text[L]);
    assert(Translate("Plan „Knoten und Maschinen“ gespeichert","fr-FR")=="Plan “Knoten und Maschinen” enregistré");
    assert(Translate("Plan „Crude Oil“ geladen","ja-JP")=="計画 “Crude Oil” を読込");
    assert(Translate("Clock max. 170% · Sloops/machine 2","fr-FR")=="Cadence max. 170% · Sloops/machine 2");
    assert(Translate("Page 2 / 7","uk-UA")=="Сторінка 2 / 7");
    assert(Translate("MyPlan — 2 end products","es-ES")=="MyPlan — 2 productos finales");
    assert(Translate("Knotenfabrik","en-US")=="Knotenfabrik");
    const std::string Quoted="„Knoten“ und „Maschinen“";
    assert(Translate(Quoted,"en-US")=="„Knoten“ and „Maschinen“");
    const auto German=std::string("EXTERNE ROHSTOFFE\nBruttoerzeugung: 100 MW\n");
    const auto English=Translate(German,"en-US");
    assert(English.find("Bruttoerzeugung")==std::string::npos);
    assert(Translate("Maximum aus meinen vorhandenen Eingängen","zh-CN") != Translate("Maximum aus meinen vorhandenen Eingängen","zh-TW"));
    assert(Translate("Maximum aus meinen vorhandenen Eingängen","de-DE")=="Maximum aus meinen vorhandenen Eingängen");
    std::cout<<"localization: 13 cultures, complete catalog, formatted values, protected names, percent escaping PASS\n";
}
