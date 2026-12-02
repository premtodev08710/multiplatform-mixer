// Mix Practice Studio - Android AdMob Interstitial Manager
#pragma once

#include <juce_core/juce_core.h>

namespace mps
{

/**
 * Manages Google AdMob Interstitial Ads on Android via JNI.
 *
 * Preloads after consent. Android Free may show one ad when the user stops
 * playback, after at least three minutes of use. Never shows a launch ad.
 */
class AdMobManager
{
public:
    //==========================================================================
    // ADMOB CONFIGURATION
    //==========================================================================
    static constexpr const char* kAdMobAppId           = "ca-app-pub-7548699861335461~9574543547";
    static constexpr const char* kInterstitialAdUnitId = "ca-app-pub-7548699861335461/5536980202";

    /** Kept false: initialization preloads without displaying an ad. */
    static constexpr bool kShowOnAppLaunch = false;

    /** Minimum session duration before a user-initiated STOP can display an ad. */
    static constexpr int kScreenSwitchCooldownMinutes = 3;
    static constexpr juce::int64 kScreenSwitchCooldownMs =
        static_cast<juce::int64> (kScreenSwitchCooldownMinutes) * 60LL * 1000LL;

    AdMobManager() = default;
    ~AdMobManager() = default;

    /**
     * Initializes the AdMob SDK on Android and preloads the first interstitial ad.
     * Should be called from the main UI thread.
     */
    void initialize (bool showOnFirstLoad = kShowOnAppLaunch);

    /**
     * Called only after STOP has stopped previously active audio playback.
     * Java enforces consent, foreground state, minimum session duration and
     * the once-per-session limit. Preloading never invokes this method.
     */
    void notifyPlaybackStopped();

private:
    bool initialized = false;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (AdMobManager)
};

} // namespace mps
