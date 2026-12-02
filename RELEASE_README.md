# Mix Practice Studio — คู่มืออัปเดตและการตั้งค่า Android

อัปเดตเอกสาร: 4 พฤศจิกายน 2026

## รุ่นแอพและ Google Play

| รายการ | Free | Pro |
| --- | --- | --- |
| ชื่อ | Mix Practice Studio | Mix Practice Studio Pro |
| Application ID | com.mixpractice.studio | com.mixpractice.studio.pro |
| Play app ID | 4974071182355915402 | 4974085887619916405 |
| Gradle flavor | free | pro |
| สิทธิ์ | 8 tracks / 2 FX; บันทึกโปรเจกต์ได้ | 32 tracks / 8 FX; ไม่มีโฆษณา |
| รูปแบบรายได้ | ดาวน์โหลดฟรี + AdMob | จ่ายก่อนดาวน์โหลด ไม่มีซื้อปลดล็อกในแอพ |

บัญชีนักพัฒนา: `ptd` / developer ID `5142166225694675238`

Pro วางแผนราคาเริ่มต้น 299 บาท แล้วเปลี่ยนเป็น 599 บาทภายหลัง ยังไม่ได้กำหนดวันเปลี่ยนราคา และยังไม่ได้ยืนยันบันทึกราคาใน Console เพราะหน้าระบบยังขอโปรไฟล์ผู้ขาย

## อัปเดตเวอร์ชัน

เวอร์ชันปัจจุบัน Android: **1.0.3 / versionCode 4**

1. แก้ `android/app/build.gradle`: เพิ่ม `versionCode` ให้สูงกว่าที่เคยอัปโหลด และเปลี่ยน `versionName`
2. แก้ `CMakeLists.txt`: ค่า `JUCE_VERSION` ในบล็อก `if(ANDROID)` ให้ตรงกับ `versionName` ของ Android อย่าสับสนกับเลขเวอร์ชัน desktop/iOS ที่ประกาศแยกอยู่
3. ตรวจข้อความรุ่น/เอกสารและ release notes ที่เกี่ยวข้อง
4. สร้างทั้ง Free และ Pro ตรวจ Application ID ก่อนอัปโหลดทุกครั้ง
5. อัปโหลดเป็นฉบับร่างทดสอบก่อน แล้วทดสอบบน Android จริงก่อนเปิดตัว

ห้ามเปลี่ยน Application ID ของแอพที่เผยแพร่แล้วเพื่อทำอัปเดต เพราะจะถือเป็นคนละแอพ เก็บคีย์เซ็นเดิมไว้ด้วย

## เครื่องมือสร้างแอพ

- Java 17, Gradle 8.13, Android Gradle Plugin 8.13.2
- compileSdk / targetSdk 36, minSdk 29
- NDK `27.1.12297006`, CMake `3.22.1`
- ABI: `arm64-v8a`, `armeabi-v7a`
- รองรับ 16 KB: `ANDROID_SUPPORT_FLEXIBLE_PAGE_SIZES=ON` และ linker `max-page-size=16384`

การตั้งค่าอยู่ใน `android/app/build.gradle`, `android/build.gradle`, `android/gradle/wrapper/gradle-wrapper.properties` และ `CMakeLists.txt`

```sh
cd android
# กำหนด JAVA_HOME ให้เป็น Java 17 ของเครื่องที่ใช้งาน
./gradlew bundleFreeRelease bundleProRelease assembleFreeRelease assembleProRelease
# บิลด์ทดสอบใช้โฆษณาตัวอย่าง Google
./gradlew assembleFreeDebug assembleProDebug
```

ผลลัพธ์:

- `android/app/build/outputs/bundle/freeRelease/app-free-release.aab`
- `android/app/build/outputs/bundle/proRelease/app-pro-release.aab`
- `android/app/build/outputs/apk/free/release/app-free-release.apk`
- `android/app/build/outputs/apk/pro/release/app-pro-release.apk`

ไฟล์สำหรับ Play คือ AAB; debug APK มีไว้ทดสอบ ไม่ใช่ไฟล์เผยแพร่ ระวัง debug ใช้ Application ID เดียวกับ release จึงอาจติดตั้งทับแอพเดิมได้

## คีย์เซ็นแอพ — สำคัญมาก

ไฟล์เริ่มต้น: `android/keystore/release.keystore`

Alias เริ่มต้น: `mixpractice`

ลายนิ้วมือใบรับรองสาธารณะ SHA-256:

```text
A9:92:57:36:49:1C:94:22:93:5F:D0:BF:B0:26:DB:E7:7D:DA:F5:84:DA:E7:D4:33:15:F9:A7:00:0B:17:A7:3A
```

ตัวแปรที่ Gradle รองรับ:

| ตัวแปร | ความหมาย |
| --- | --- |
| ANDROID_KEYSTORE_PATH | ที่อยู่ keystore; แนะนำ absolute path |
| ANDROID_KEYSTORE_PASSWORD | รหัสผ่าน keystore |
| ANDROID_KEY_ALIAS | alias ของคีย์ |
| ANDROID_KEY_PASSWORD | รหัสผ่าน private key |

ไม่บันทึกรหัสผ่านจริงใน README นี้ โปรเจกต์เดิมยังมีค่า fallback ใน signingConfigs ของ `android/app/build.gradle`; ควรย้ายไป secret manager/CI secrets ก่อนแบ่งปันซอร์ส และอย่าคัดลอกค่าเหล่านั้นลงเอกสารสาธารณะ

สำรอง keystore และรหัสผ่านแยกกันในที่ปลอดภัย ห้ามส่ง private key/keystore ไปกับไฟล์แอพหรือแนบในรายงาน การลงทะเบียนชื่อแพ็กเกจใช้ public certificate และ APK ที่เซ็นแล้วเท่านั้น

Play App Signing อาจใช้ app signing key ของ Google แยกจาก upload key นี้ ก่อนอัปเดตให้ตรวจใน Console > ความสมบูรณ์ของแอพ ว่าบัญชีต้องการใบรับรอง upload key ใด อย่าสรุปว่าทั้งสองคีย์เหมือนกัน

## AdMob — เฉพาะ Free

- App ID: `ca-app-pub-7548699861335461~9574543547`
- Production interstitial: `ca-app-pub-7548699861335461/5536980202`
- Google test interstitial: `ca-app-pub-3940256099942544/1033173712`

รหัสเหล่านี้เป็นรหัสสาธารณะสำหรับเชื่อม SDK ไม่ใช่ private key

ไฟล์ที่เกี่ยวข้อง:

- `android/app/src/free/AndroidManifest.xml`: AdMob App ID และ AD_ID permission
- `android/app/src/free/java/com/mixpractice/studio/AdMobHelper.java`: รหัสหน่วยโฆษณา, UMP consent, โหลด/แสดงโฆษณา
- `android/app/src/pro/java/com/mixpractice/studio/AdMobHelper.java`: ตัวแทนที่ไม่เรียก SDK โฆษณา
- `Source/Network/AdMobManager.h` และ `.cpp`: สะพาน JNI / เวลาเริ่มอนุญาตให้แสดง
- `Source/UI/TransportBar.cpp`, `Source/UI/MainComponent.cpp`: เรียกเมื่อกด STOP ขณะเดิมกำลังเล่น
- `Source/UI/SetupScreen.cpp`: ตัวเลือกความเป็นส่วนตัวโฆษณา และลิงก์ไป Pro

พฤติกรรมปัจจุบัน: ขอ consent ก่อนร้องขอโฆษณา, โหลดล่วงหน้าโดยไม่แสดงทันที, แสดงได้สูงสุดหนึ่งครั้งต่อ process session หลังใช้งานอย่างน้อย 3 นาที เมื่อผู้ใช้กด STOP ขณะเสียงกำลังเล่น ไม่มีโฆษณาตอนเปิดแอพหรือเปลี่ยนหน้า Google เป็นผู้ควบคุมเวลาปุ่มปิด ไม่รับประกันข้ามได้ใน 5 วินาที

Debug ใช้ test inventory; release ใช้ production เท่านั้น ไม่มี test fallback ใน release อย่าคลิกโฆษณาจริงเพื่อทดสอบ

ก่อนใช้งานจริง: ลิงก์แอพ Free กับ Play listing, ให้ AdMob ตรวจแอพ, ตรวจ app-ads.txt และสร้าง regional consent messages ใน Privacy & messaging บัญชี AdMob ได้รับอนุมัติแล้ว แต่การอนุมัติบัญชีไม่เท่ากับอนุมัติแอพ

## Free / Pro และระบบสิทธิ์

- Gradle ส่ง `MPS_ANDROID_PRO=OFF/ON` ไป CMake ตาม flavor
- CMake แปลงเป็น `MPS_PRO_VERSION=0/1`
- `Source/Core/AppEdition.h` กำหนดความสามารถของแต่ละรุ่น
- Android Free ไม่ใช้ trial/serial license ของ desktop
- ทั้งสอง Android flavor ไม่รวม Play Billing; ไฟล์ PlayBillingHelper เดิมถูก exclude จาก source set
- Pro ไม่รวม SDK โฆษณา, AdMob metadata หรือ AD_ID permission

ไม่ต้องสร้างสินค้า `mps_pro_lifetime` สำหรับรูปแบบขายปัจจุบัน การเปลี่ยนราคา 299 → 599 ทำในราคาดาวน์โหลดของแอพ Pro ใน Console ไม่ต้องแก้ราคาในโค้ด

## Firebase และข้อมูลสถิติ

Project / Hosting site: `pad-mix`

- `android/app/src/main/java/com/mixpractice/studio/TelemetryHelper.java`: telemetry ฝั่ง Java และ app version จาก package metadata
- `Source/Network/InstallTelemetry.h` และ `.cpp`: telemetry ฝั่ง C++
- `firebase.json`: hosting และที่อยู่ rules
- `firestore.rules`: กฎสิทธิ์ข้อมูล
- `dashboard/`: เว็บไซต์และหน้าจัดการ

ทั้ง Free และ Pro ยังมี telemetry เช่น install UUID, รุ่นอุปกรณ์, OS, เวอร์ชันแอพ และจำนวนเปิดใช้งาน การไม่มีโฆษณาไม่ได้แปลว่าไม่เก็บข้อมูล ต้องกรอก Data safety ให้ตรงกับแต่ละรุ่น

Firebase client API key ที่อยู่ในซอร์สไม่ใช่ admin credential และไม่ใช่ตัวควบคุมสิทธิ์แทน Firestore rules ห้ามใส่ service-account private key ลงในแอพ

**ต้องตรวจระบบจริงก่อนขาย:** local rules เปิดให้อ่าน/เขียน telemetry โดยไม่ยืนยันตัวตน และเปิด `pro_licenses` กว้าง ยังไม่ได้ยืนยันว่า deployed rules ตรงกับไฟล์นี้ อย่า deploy rules โดยไม่ตรวจการเข้าสู่ระบบของ dashboard ก่อน

## Google Play — สิ่งที่ยังต้องทำ

- ทั้งสอง package ลงทะเบียนแล้ว และสร้าง app listing แล้ว
- AAB 1.0.3 / code 4 อัปโหลดและบันทึกเป็นฉบับร่าง internal testing ทั้งสองแอพ ยังไม่เปิดขายและยังไม่เปิดตัวรุ่นทดสอบ
- ตรวจ/ทำ Play merchant payments profile ให้สมบูรณ์ แล้วบันทึกราคา Pro 299 บาท การรับเงิน AdMob กับ Play merchant เป็นคนละส่วน
- วันปรับเป็น 599 บาทยังไม่กำหนด ไม่มีการตั้งเวลาอัตโนมัติไว้
- บัญชีนี้ต้อง closed testing อย่างน้อย 12 คน ต่อเนื่องอย่างน้อย 14 วัน ก่อนสมัคร production access
- ทำ Store listing, screenshots จาก Android จริง, feature graphic, content rating, audience, app access, ads declaration, Data safety และ trader confirmation ของแต่ละแอพ
- ลิงก์ privacy เดิม `https://premtodev08710.github.io/multiplatform_mixer/privacy-policy.html` เป็น 404 อย่านำไปส่ง ต้องประกาศนโยบายใหม่ให้ตรงกับ Free/Pro ที่ไม่มี IAP
- ตรวจสิทธิ์ใช้งาน JUCE 8 และ third-party notices ก่อนจำหน่าย

## ทดสอบก่อนอัปโหลดทุกครั้ง

```sh
cmake --build build-mac --target MixPracticeCoreTests UiSnapshotTest AppleAudioStagingTests -j 4
ctest --test-dir build-mac --output-on-failure
build-mac/UiSnapshotTest --console-state-tests
```

macOS document staging ต้องใช้บริการ file coordination ของระบบ การรันภายใต้ข้อจำกัดสิทธิ์อาจให้ผลล้มเหลว ต้องแยกจากบั๊กแอพจริง

ทดสอบ Android จริง: นำเข้าไฟล์/ชื่อไทย, เล่นสองแทร็กและ 32 แทร็กระยะยาว, เสียงแตกกรณีเดิม, save/reopen, background/foreground, เปลี่ยน output, Free limits, Pro ไม่มี ad requests, consent/privacy options, offline/no-fill และเสียงหลังปิดโฆษณา

## CI และหลักฐานรุ่นนี้

`.github/workflows/build-all.yml` สร้างทั้ง Free/Pro แต่เผยแพร่ผ่าน GitHub Release เฉพาะ Free อย่านำ Pro APK ไปแจกใน release สาธารณะ และตรวจ trigger ของ workflow ก่อน push เพราะมีขั้นตอนอัปโหลด GitHub Release อัตโนมัติ

- `PLAY_CONSOLE_GUIDE.md`: ขั้นตอนส่งแอพ
- `docs/audits/google-play-readiness-2026-11-04.md`: ผลตรวจและข้อจำกัด
- `dist/play-release-20261104/`: AAB ที่อัปโหลด, validation.json และภาพหลักฐาน (โฟลเดอร์นี้ถูก gitignore)

Free AAB SHA-256: `9ac13e1805e343f1b46314aee903a087ff0f3e3a5e5c29c46266efd27d65211c`

Pro AAB SHA-256: `883942e737b58de11013b9fda6478ca07da63f1cb19f8ed3b530b533c31afa6f`

ห้ามใช้ AAB เก่าที่ root (`MixPracticeStudio.aab`) แทนไฟล์ใหม่โดยดูจากชื่ออย่างเดียว ไฟล์เก่าเดิมเป็น 1.0.2 / API 34 และถูกเก็บไว้ไม่เขียนทับ
