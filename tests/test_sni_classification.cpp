// Regression tests for SNI -> application classification.
// Build: g++ -std=c++17 -Iinclude tests/test_sni_classification.cpp src/types.cpp -o test_sni
#include "types.h"
#include <iostream>
#include <vector>
#include <utility>

using namespace DPI;

int main() {
    const std::vector<std::pair<std::string, AppType>> cases = {
        // Bug fix: these used to be misclassified as Twitter/X because
        // "netflix.com" contains "x.com" and "microsoft.com" contains "t.co".
        {"www.netflix.com",   AppType::NETFLIX},
        {"www.microsoft.com", AppType::MICROSOFT},
        // Real X/Twitter domains must still match.
        {"x.com",             AppType::TWITTER},
        {"api.x.com",         AppType::TWITTER},
        {"t.co",              AppType::TWITTER},
        {"twitter.com",       AppType::TWITTER},
        // Other apps
        {"www.youtube.com",   AppType::YOUTUBE},
        {"www.facebook.com",  AppType::FACEBOOK},
        {"web.telegram.org",  AppType::TELEGRAM},
        {"t.me",              AppType::TELEGRAM},
        {"open.spotify.com",  AppType::SPOTIFY},
        {"github.com",        AppType::GITHUB},
        // Unknown SNI stays generic HTTPS
        {"example.org",       AppType::HTTPS},
    };
    int failed = 0;
    for (const auto& [sni, expected] : cases) {
        AppType got = sniToAppType(sni);
        if (got != expected) {
            std::cout << "FAIL: " << sni << " -> " << appTypeToString(got)
                      << " (expected " << appTypeToString(expected) << ")\n";
            ++failed;
        }
    }
    std::cout << (cases.size() - failed) << "/" << cases.size() << " tests passed\n";
    return failed ? 1 : 0;
}
