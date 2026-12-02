# Google Play readiness — 4 November 2026

## Result

The new Free and Pro release bundles build and validate successfully. This is
not a production-sale approval: package registration, store setup, privacy
publication, AdMob app approval, and Android device acceptance remain necessary.

## Owner decisions implemented

- Separate Free (`com.mixpractice.studio`) and paid Pro
  (`com.mixpractice.studio.pro`) listings.
- Pro starts at THB 299 and will later change to THB 599. No change date was
  supplied; no price or future schedule has been saved in Play Console.
- Free uses Google AdMob rather than the Shopee sponsor overlay.
- Pro has all 32 tracks and eight FX slots at build time, with no ad SDK,
  advertising ID permission, in-app billing dependency, or serial/restore form.
- Free is eight tracks/two FX slots with project saving. Android no longer uses
  the desktop trial/serial license mechanism.

## Build and artifact evidence

`bundleFreeRelease`, `bundleProRelease`, `assembleFreeDebug` and
`assembleProDebug` succeeded, including release vital lint checks.

| Item | Free | Pro |
| --- | --- | --- |
| Version | 1.0.3 / code 4 | 1.0.3 / code 4 |
| Minimum / target SDK | 29 / 36 | 29 / 36 |
| Release debuggable / testOnly | false / false | false / false |
| ARM64 and ARMv7 ELF PT_LOAD alignment | 16,384 bytes | 16,384 bytes |
| Bundletool validation | Passed | Passed |
| JAR signature verification | Passed | Passed |
| Billing permission | Absent | Absent |
| AdMob metadata / AD_ID | Present | Absent |
| AAB bytes | 27,233,530 | 21,680,811 |

Free SHA-256:
`9ac13e1805e343f1b46314aee903a087ff0f3e3a5e5c29c46266efd27d65211c`

Pro SHA-256:
`883942e737b58de11013b9fda6478ca07da63f1cb19f8ed3b530b533c31afa6f`

Copies and machine-readable validation are in `dist/play-release-20261104`.
The old workspace-root AAB was preserved and must not be uploaded as this release.
Bundletool 1.18.1 was run with the compatible cached aapt2-proto 8.2.2 dependency
for manifest inspection/validation. Google Play's server-side checks are separate.

## Tests

- Rebuilt desktop Core and UI test executables after the changes.
- DSP/transport: 80/80 tests, 161,845 checks, zero failures.
- Audio file playback CTest: passed.
- Console state round trip/export: 4,590 parameters, zero failures.
- Apple document staging: all nine checks passed when allowed to use the macOS
  file coordination service. The restricted execution initially failed three
  checks; this was an execution-environment limitation, not an Android result.
- No Android phone was connected during the final device inventory. No claim is
  made that the new editions or advertising were executed on physical Android.

## Advertising implementation and account observations

The owner's AdMob account is approved. The existing Android app ID and
interstitial unit match the production IDs used by Free. The AdMob app itself
is marked as needing review, with ads limited until a store listing is linked.
No European/US consent messages were shown as configured in the inspected
Privacy & messaging overview.

Free requests an updated UMP consent status before initializing/requesting ads.
Loaded ads never display automatically. A loaded interstitial may show once per
process session, after at least three minutes, when the user presses STOP while
audio was playing. Startup and navigation do not trigger ads. Setup exposes
privacy options. Debug uses Google sample inventory; release has no sample-ad
fallback. The SDK controls skip/close timing; five seconds is not guaranteed.

This is code and build evidence. Live fill, consent UI, offline behavior, audio
focus around an ad, and production ad revenue have not been verified.

## Console progress

The owner completed trader and phone verification during this session. The
account's Create app entry became available.

The Free package's eligible SHA-256 public certificate matches the existing
signed APK. A minimal, locally signed ownership APK containing Google's account
identifier was uploaded and submitted. The Pro package was registered separately
with the same public certificate. Google initially displayed Under review, then
confirmed **Registered** for both package names during this session. Evidence:
`dist/play-release-20261104/packages-registered.jpg`. The ownership upload is not
a published app release.

The owner explicitly approved Play App Signing terms and the developer-policy /
US-export declarations for creating both draft app listings. Both listings were
created in Thai: Free app ID `4974071182355915402`, Pro app ID
`4974085887619916405` (paid download). Version 1.0.3 / code 4 AAB files were
uploaded to their internal-test draft releases. No production rollout or paid
sale was launched.

The new personal account's dashboard explicitly requires at least 12 closed-test
participants for at least 14 consecutive days before applying for production
access. The console reported zero participants at inspection time. Internal
testing does not satisfy this closed-testing requirement.

The Pro monetization page requires a merchant payments profile. The owner
reported completing setup, but refreshing the Play payments page still showed
Create payments profile, and revisiting Pro monetization still showed Set up a
merchant account. The THB 299 price therefore remains unsaved. The owner must
complete/verify the Play merchant setup directly; the AdMob payments profile is
a separate context. No date for the THB 599 change has been provided.

Both internal-test draft releases now display version 4 (1.0.3), API 29+,
target SDK 36 and a Saved changes confirmation. Names are `1.0.3 Free - Internal
test` and `1.0.3 Pro - Internal test`; Thai release notes were saved. Evidence:
`dist/play-release-20261104/free-uploaded-draft.jpg` and
`dist/play-release-20261104/pro-uploaded-draft.jpg`.

## Remaining release blockers

1. Complete merchant payments setup and configure Pro pricing. Keep the two
   internal-test releases as drafts until testers and release details are ready.
2. Publish an accurate HTTPS privacy policy. The URL previously documented at
   `premtodev08710.github.io/multiplatform_mixer/privacy-policy.html` returned
   GitHub's site-not-found page. The existing policy also describes in-app
   purchases that these new Android editions no longer use.
3. Complete separate Data safety disclosures. Both editions retain installation
   telemetry; Free additionally uses the Mobile Ads SDK. IDs alone are not a
   complete disclosure of that SDK's data practices.
4. Inspect deployed Firestore rules before production. The local rules permit
   unauthenticated telemetry reads/writes and unrestricted `pro_licenses`
   access. Deployment was not checked and production rules were not changed.
5. Configure applicable AdMob regional messages, link the Free Play listing,
   complete app approval/app-ads.txt, and run consent/advertising tests with test
   inventory.
6. Complete store descriptions, real Android screenshots, feature graphic,
   contact details, content rating, target audience, app access and distribution.
7. Confirm the appropriate JUCE 8 distribution license and notices.
8. Test the new build on Android, especially long two-/32-track playback and
   the previously reported distortion case, file imports, save/reopen,
   background/foreground, and audio focus. Begin with internal testing.
9. Complete the account's required closed test (12 participants / 14 days) and
   apply for production access. Current access does not allow immediate sale.

See `PLAY_CONSOLE_GUIDE.md` for build paths, pricing and submission steps.
