# Google Play release guide — 4 November 2026

## Agreed product model

| Listing | Package | Price | Limits | Advertising |
| --- | --- | --- | --- | --- |
| Mix Practice Studio | `com.mixpractice.studio` | Free | 8 tracks, 2 FX slots; project saving available | AdMob interstitial |
| Mix Practice Studio Pro | `com.mixpractice.studio.pro` | THB 299 initially; THB 599 later | 32 tracks, 8 FX slots | None |

These are separate paid/free listings, not an in-app lifetime purchase. Neither
Android edition includes Play Billing. Do not create `mps_pro_lifetime` for this
release. The date for changing the Pro price has not been specified.

Pro is unlocked in the native build and has no advertising SDK, AdMob metadata,
advertising ID permission, serial activation form, or in-app purchase/restore UI.
The Free app links to the Pro Play listing without showing a hard-coded price.
Free does not activate the desktop 14-day trial or import desktop licenses.

## Build

Requirements: Java 17, Gradle 8.13, AGP 8.13.2, Android SDK 36, build tools 36,
NDK 27.1.12297006 and CMake 3.22.1.

```sh
cd android
./gradlew bundleFreeRelease bundleProRelease assembleFreeRelease assembleProRelease
```

Outputs under `android/app/build/outputs`:

- `bundle/freeRelease/app-free-release.aab`
- `bundle/proRelease/app-pro-release.aab`
- `apk/free/release/app-free-release.apk`
- `apk/pro/release/app-pro-release.apk`

Version code 4 / version name 1.0.3; target API 36; minimum API 29.
Both native ABIs must be rebuilt with 16 KB ELF load-segment alignment.
Do not upload the old workspace-root AAB (version 1.0.2, target API 34,
Billing 7.1.1, 4 KB native alignment).

The existing signing certificate must remain consistent for the Free package.
Keep the keystore private. Never upload a keystore or its passwords to Play;
package registration uses the public certificate and a signed APK only.
Do not distribute the paid Pro APK through public GitHub releases.

## Free advertising behavior

- Existing production interstitial: `ca-app-pub-7548699861335461/5536980202`.
- Debug builds request Google's sample interstitial; release builds request only
  the production unit. No fallback to sample inventory in release.
- UMP updates consent at launch and gates SDK initialization/requests on
  `canRequestAds()`. Configure and publish the corresponding regional messages
  in AdMob before distributing in regions that require them.
- Preloading never opens an ad. No startup or screen-navigation ads.
- At most one interstitial per process session, on a user pressing STOP while
  audio was playing, after at least three minutes. No-fill does not block mixing.
- Setup contains an advertising privacy-options entry point.
- Closing/countdown behavior belongs to the Google SDK; do not promise a fixed
  five-second skip time.

AdMob account approval does not establish app approval. The app currently needs
its Play listing linked and an app review. Verify app-ads.txt at the developer
website shown in the Play listing.

## Before submitting for review

1. Register both package names in Android developer verification. For an existing
   package, prove ownership with its eligible signing certificate and the signed
   APK requested by the console.
2. Create two app listings in Thai. Choose Free for the original package and Paid
   for `.pro`. App Signing terms and legal declarations require owner approval.
3. Configure the Pro paid-download price as THB 299. Do not publish Pro as Free;
   a published free listing cannot later be converted into a paid listing.
4. Publish a current privacy policy and app terms at stable HTTPS URLs. The old
   GitHub Pages URL in the previous guide returns 404; do not submit it.
5. Complete store descriptions, icon, feature graphic, real Android screenshots,
   support contact, category, age rating, target audience, app access and Data
   safety separately for Free and Pro.
6. Declare advertising for Free and no advertising for Pro. Both currently send
   installation/device/app-usage telemetry to Firestore, so Pro must not claim
   that it collects no data merely because it has no ads.
7. Review deployed Firestore security. Local rules permit unauthenticated reads
   and writes to telemetry, and unrestricted access to `pro_licenses`. This is
   source evidence, not verification of the deployed rules. Do not change the
   production rules without checking the dashboard's authentication requirements.
8. Confirm the appropriate JUCE 8 license and third-party notices for distribution.
9. Use internal testing first. On Android 16, verify file import, Thai filenames,
   long two-/32-track playback, save/reopen, background/foreground, audio outputs,
   Free limits and Pro entitlements, and that Pro makes zero advertising requests.
10. Test Free ads with a debug build and test inventory, including consent,
    rejection/privacy options, offline/no-fill and the STOP timing. Never click
    live ads for testing.

## Sources checked

- [Target API requirements](https://support.google.com/googleplay/android-developer/answer/11926878)
- [Paid/free pricing rules](https://support.google.com/googleplay/android-developer/answer/6334373)
- [16 KB compatibility](https://developer.android.com/guide/practices/page-sizes)
- [UMP integration](https://developers.google.com/admob/android/privacy)
- [Mobile Ads data disclosure](https://developers.google.com/admob/android/privacy/play-data-disclosure)
- [Trader declaration](https://support.google.com/googleplay/android-developer/answer/17594752)
