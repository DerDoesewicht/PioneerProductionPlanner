#pragma once
// No Unreal dependency: the same matcher is exercised by the standalone tests.
#include <algorithm>
#include <array>
#include <cctype>
#include <regex>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace SFPLocalizationCore
{
struct Entry { const char* Text[13]; bool Fragment; };
#include "SFPLocalizationCatalog.inl"

inline int LanguageIndex(std::string Culture)
{
    for (char& C : Culture) C = C == '_' ? '-' : static_cast<char>(std::tolower(static_cast<unsigned char>(C)));
    const auto Base = Culture.substr(0, Culture.find('-'));
    if (Base == "zh")
        return Culture.find("hant") != std::string::npos || Culture.find("-tw") != std::string::npos || Culture.find("-hk") != std::string::npos || Culture.find("-mo") != std::string::npos ? 11 : 10;
    const std::array<std::string, 13> Codes = {{"de","en","fr","it","es","ja","ko","pl","pt","ru","zh-hans","zh-hant","uk"}};
    for (int I = 0; I < 13; ++I) if (Base == Codes[I]) return I;
    return 1;
}

struct Phrase { std::string Source; const Entry* Row; };
struct Pattern { std::regex Matcher; const Entry* Row; };
inline const std::regex& PrintfToken()
{
    static const std::regex Token(R"(%[-+#0]*(?:[0-9]+|\*)?(?:\.(?:[0-9]+|\*))?(?:ll|l|h|z)?[sdfiuoxXgc])");
    return Token;
}
inline std::string LiteralPercents(std::string Text)
{
    std::size_t Pos = 0;
    while ((Pos = Text.find("%%", Pos)) != std::string::npos) { Text.erase(Pos, 1); ++Pos; }
    return Text;
}
inline std::string EscapeRegex(const std::string& Value)
{
    std::string Result;
    for (char C : Value) { if (std::string("\\.^$|()[]{}*+?").find(C) != std::string::npos) Result += '\\'; Result += C; }
    return Result;
}
struct CatalogIndex
{
    std::unordered_map<std::string, const Entry*> Exact;
    std::array<std::unordered_set<std::string>, 13> Translated;
    std::array<std::vector<Phrase>, 256> Fragments;
    std::vector<Pattern> Patterns;
    CatalogIndex()
    {
        for (const Entry& E : Entries)
        {
            Exact.emplace(E.Text[0], &E);
            for (int L=0; L<13; ++L) Translated[L].emplace(E.Text[L]);
        }
        for (const Entry& E : Entries)
        {
            for (int Alias = 0; Alias < 2; ++Alias)
            {
                const std::string Source(E.Text[Alias]);
                if (Source.empty()) continue;
                Exact.emplace(Source, &E);
                std::sregex_iterator It(Source.begin(), Source.end(), PrintfToken()), End;
                if (It != End)
                {
                    std::string Regex = "^"; std::size_t Last = 0;
                    for (; It != End; ++It)
                    {
                        const auto Pos = static_cast<std::size_t>(It->position());
                        Regex += EscapeRegex(LiteralPercents(Source.substr(Last, Pos - Last)));
                        Regex += "([\\s\\S]*?)";
                        Last = Pos + static_cast<std::size_t>(It->length());
                    }
                    Regex += EscapeRegex(LiteralPercents(Source.substr(Last))) + "$";
                    Patterns.push_back({std::regex(Regex), &E});
                }
                else
                    Fragments[static_cast<unsigned char>(Source[0])].push_back({Source, &E});
            }
        }
        for (auto& Bucket : Fragments)
            std::stable_sort(Bucket.begin(), Bucket.end(), [](const Phrase& A, const Phrase& B) { return A.Source.size() > B.Source.size(); });
    }
};
inline const CatalogIndex& Index() { static const CatalogIndex Value; return Value; }
inline std::string Select(const std::string& German, const std::string& English, const std::string& Culture)
{
    const int L = LanguageIndex(Culture);
    if (L == 0) return German;
    const auto It = Index().Exact.find(German);
    return It == Index().Exact.end() ? English : It->second->Text[L];
}
inline bool WordByte(unsigned char C) { return std::isalnum(C) != 0 || C == '_' || C >= 128; }
inline std::string Translate(const std::string& Source, const std::string& Culture)
{
    const int L = LanguageIndex(Culture);
    if (Source.empty() || L == 0) return Source;
    const auto& Data = Index();
    if (Data.Translated[L].count(Source)) return Source;
    const auto Exact = Data.Exact.find(Source);
    if (Exact != Data.Exact.end()) return Exact->second->Text[L];
    // Translate entire formatted messages before fragments. Captured names are
    // substituted literally and are never interpreted as catalog keys.
    for (const Pattern& P : Data.Patterns)
    {
        std::smatch Captures;
        if (!std::regex_match(Source, Captures, P.Matcher)) continue;
        const std::string Format(P.Row->Text[L]); std::string Result;
        std::size_t Last = 0, Arg = 1;
        for (std::sregex_iterator It(Format.begin(), Format.end(), PrintfToken()), End; It != End; ++It)
        {
            const auto Pos = static_cast<std::size_t>(It->position());
            Result += LiteralPercents(Format.substr(Last, Pos - Last));
            Result += Captures[Arg++].str();
            Last = Pos + static_cast<std::size_t>(It->length());
        }
        return Result + LiteralPercents(Format.substr(Last));
    }
    std::string Result;
    for (std::size_t Pos = 0; Pos < Source.size();)
    {
        // Keep all quoted user-entered names untouched, not just the first one.
        const bool GermanQuote = Source.compare(Pos, std::string("„").size(), "„") == 0;
        const bool EnglishQuote = Source.compare(Pos, std::string("“").size(), "“") == 0;
        if (GermanQuote || EnglishQuote)
        {
            const std::string Closing = GermanQuote ? "“" : "”";
            const auto End = Source.find(Closing, Pos + 3);
            if (End != std::string::npos)
            {
                Result += Source.substr(Pos, End + Closing.size() - Pos);
                Pos = End + Closing.size(); continue;
            }
        }
        bool Matched = false;
        for (const Phrase& P : Data.Fragments[static_cast<unsigned char>(Source[Pos])])
        {
            if (Source.compare(Pos, P.Source.size(), P.Source) != 0) continue;
            const auto Next = Pos + P.Source.size();
            if (Pos > 0 && WordByte(P.Source.front()) && WordByte(Source[Pos - 1])) continue;
            if (Next < Source.size() && WordByte(P.Source.back()) && WordByte(Source[Next])) continue;
            Result += P.Row->Text[L]; Pos = Next; Matched = true; break;
        }
        if (!Matched) Result += Source[Pos++];
    }
    return Result;
}
}
