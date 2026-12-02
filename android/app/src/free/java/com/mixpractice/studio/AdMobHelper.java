package com.mixpractice.studio;

import android.app.Activity;
import android.content.pm.ApplicationInfo;
import android.os.Handler;
import android.os.Looper;
import android.os.SystemClock;
import android.widget.Toast;
import com.google.android.gms.ads.AdRequest;
import com.google.android.gms.ads.FullScreenContentCallback;
import com.google.android.gms.ads.AdError;
import com.google.android.gms.ads.LoadAdError;
import com.google.android.gms.ads.MobileAds;
import com.google.android.gms.ads.interstitial.InterstitialAd;
import com.google.android.gms.ads.interstitial.InterstitialAdLoadCallback;
import com.google.android.ump.ConsentInformation;
import com.google.android.ump.ConsentRequestParameters;
import com.google.android.ump.UserMessagingPlatform;
import java.lang.ref.WeakReference;

/** Free listing only. Consent first; at most one ad at a user-initiated stop. */
public final class AdMobHelper {
    private static final String PRODUCTION_ID = "ca-app-pub-7548699861335461/5536980202";
    private static final String TEST_ID = "ca-app-pub-3940256099942544/1033173712";
    private static final Handler MAIN = new Handler(Looper.getMainLooper());
    private static final long SESSION_START = SystemClock.elapsedRealtime();
    private static WeakReference<Activity> current = new WeakReference<>(null);
    private static ConsentInformation consent;
    private static InterstitialAd loadedAd;
    private static boolean resumed, initializing, initialized, loading, shown, showing;
    private static int generation;

    private static boolean usable(Activity activity) {
        return activity != null && !activity.isFinishing() && !activity.isDestroyed();
    }

    public static void onResume(Activity activity) {
        current = new WeakReference<>(activity);
        resumed = true;
    }

    public static void onPause() { resumed = false; }

    public static void onDestroy(Activity activity) {
        if (current.get() == activity) {
            generation++;
            current.clear();
            loadedAd = null;
            loading = false;
            resumed = false;
        }
    }

    // Signature retained for the native bridge; startup display is intentionally ignored.
    public static void initialize(Activity activity, String adUnitId, boolean showOnFirstLoad, long cooldownMs) {
        MAIN.post(() -> {
            if (!usable(activity) || shown) return;
            current = new WeakReference<>(activity);
            consent = UserMessagingPlatform.getConsentInformation(activity);
            consent.requestConsentInfoUpdate(activity, new ConsentRequestParameters.Builder().build(), () -> {
                if (!usable(activity)) return;
                UserMessagingPlatform.loadAndShowConsentFormIfRequired(activity, error -> initializeAds());
            }, error -> initializeAds());
            initializeAds(); // Previous consent may allow requests; guarded against duplicates.
        });
    }

    private static void initializeAds() {
        if (consent == null || !consent.canRequestAds() || shown) return;
        Activity activity = current.get();
        if (!usable(activity)) return;
        if (initialized) { preload(); return; }
        if (initializing) return;
        initializing = true;
        MobileAds.initialize(activity.getApplicationContext(), status -> MAIN.post(() -> {
            initializing = false;
            initialized = true;
            preload();
        }));
    }

    private static void preload() {
        Activity activity = current.get();
        if (!usable(activity) || loading || shown || loadedAd != null || consent == null || !consent.canRequestAds()) return;
        loading = true;
        final int requestGeneration = generation;
        boolean debug = (activity.getApplicationInfo().flags & ApplicationInfo.FLAG_DEBUGGABLE) != 0;
        // Release builds never fall back to sample inventory.
        InterstitialAd.load(activity.getApplicationContext(), debug ? TEST_ID : PRODUCTION_ID,
            new AdRequest.Builder().build(), new InterstitialAdLoadCallback() {
                @Override public void onAdLoaded(InterstitialAd ad) {
                    if (requestGeneration != generation) return;
                    loading = false;
                    loadedAd = ad; // Loading never triggers display.
                }
                @Override public void onAdFailedToLoad(LoadAdError error) {
                    if (requestGeneration != generation) return;
                    loading = false;
                    loadedAd = null;
                }
            });
    }

    public static void maybeShowInterstitial(Activity activity, long cooldownMs) {
        Runnable action = () -> {
            if (!usable(activity) || !resumed || showing || shown || loadedAd == null
                || consent == null || !consent.canRequestAds()
                || SystemClock.elapsedRealtime() - SESSION_START < Math.max(180000L, cooldownMs)) return;
            InterstitialAd ad = loadedAd;
            loadedAd = null;
            showing = true;
            ad.setFullScreenContentCallback(new FullScreenContentCallback() {
                @Override public void onAdShowedFullScreenContent() { shown = true; }
                @Override public void onAdDismissedFullScreenContent() { showing = false; }
                @Override public void onAdFailedToShowFullScreenContent(AdError error) { showing = false; }
            });
            ad.show(activity);
        };
        if (Looper.myLooper() == Looper.getMainLooper()) action.run();
        else MAIN.post(action);
    }

    public static void showPrivacyOptions(Activity activity) {
        MAIN.post(() -> {
            if (!usable(activity)) return;
            consent = UserMessagingPlatform.getConsentInformation(activity);
            if (consent.getPrivacyOptionsRequirementStatus() == ConsentInformation.PrivacyOptionsRequirementStatus.REQUIRED) {
                loadedAd = null;
                UserMessagingPlatform.showPrivacyOptionsForm(activity, error -> initializeAds());
            } else {
                Toast.makeText(activity, "ไม่มีตัวเลือกความยินยอมเพิ่มเติมสำหรับภูมิภาคนี้", Toast.LENGTH_LONG).show();
            }
        });
    }
}
