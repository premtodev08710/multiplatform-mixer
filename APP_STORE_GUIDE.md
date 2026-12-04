# คู่มือส่ง Mix Practice Studio Pro ขึ้น Apple App Store (iOS + macOS)

คู่มือนี้ใช้ **GitHub Actions + Xcode Cloud Signing** เพื่อ Build, Sign และอัปโหลด **Mix Practice Studio Pro (`com.mixpractice.studio.pro`)** ขึ้น **App Store Connect** ทั้ง **iOS** และ **macOS** อัตโนมัติ โดยไม่ต้องติดตั้ง Xcode หรือจัดการไฟล์ `.p12` บนเครื่อง Mac

---

## ขั้นที่ 1: ลงทะเบียน Bundle ID ใน Apple Developer Portal
1. เข้า https://developer.apple.com/account/resources/identifiers/list
2. กด **+** > เลือก **App IDs** > **App** > กด **Continue**
3. กรอกข้อมูล:
   - **Description**: `Mix Practice Studio Pro`
   - **Bundle ID (Explicit)**: `com.mixpractice.studio.pro`
4. กด **Continue** > **Register**
5. จด **Team ID** (ตัวอักษร/ตัวเลข 10 หลัก มุมขวาบนของหน้า Apple Developer Account) เก็บไว้

---

## ขั้นที่ 2: สร้างแอพใน App Store Connect (รองรับทั้ง iOS และ macOS ในแอพเดียว)
1. เข้า https://appstoreconnect.apple.com/apps
2. กด **+** > **New App**
3. กรอกข้อมูล:
   - **Platforms**: ติ๊กทั้ง **iOS** และ **macOS**
   - **Name**: `Mix Practice Studio Pro`
   - **Primary Language**: English (U.S.) หรือ Thai
   - **Bundle ID**: เลือก `com.mixpractice.studio.pro`
   - **SKU**: `com.mixpractice.studio.pro`
   - **User Access**: Full Access
4. กด **Create**

---

## ขั้นที่ 3: สร้าง App Store Connect API Key (สำหรับ GitHub Actions)
1. เข้า **App Store Connect** > **Users and Access** > แท็บ **Integrations** > **App Store Connect API** > **Team Keys**
2. กด **Generate API Key** (`+`):
   - **Name**: `GitHub Actions Release`
   - **Access**: **App Manager** (หรือ **Admin**)
3. กด **Generate** แล้วทำ 3 อย่างนี้ทันที:
   - ดาวน์โหลดไฟล์ **`.p8`** (Apple ให้ดาวน์โหลดได้ครั้งเดียวเท่านั้น)
   - คัดลอก **Key ID** (เช่น `ABC123DEF4`)
   - คัดลอก **Issuer ID** (รูปแบบ UUID ด้านบนตาราง)

---

## ขั้นที่ 4: เพิ่ม 4 Secrets ใน GitHub Repository
ไปที่ GitHub Repo ของคุณ > **Settings** > **Secrets and variables** > **Actions** > **New repository secret** แล้วเพิ่มครบ 4 ค่า:

| Secret Name | ค่าที่ต้องใส่ |
|---|---|
| `APPLE_TEAM_ID` | Team ID 10 หลักจาก Apple Developer Account |
| `ASC_KEY_ID` | Key ID จากขั้นที่ 3 |
| `ASC_ISSUER_ID` | Issuer ID จากขั้นที่ 3 |
| `ASC_PRIVATE_KEY` | เนื้อหาทั้งหมดในไฟล์ `.p8` (รวมบรรทัด `-----BEGIN PRIVATE KEY-----` ถึง `-----END PRIVATE KEY-----`) |

---

## ขั้นที่ 5: สั่ง Build และอัปโหลดขึ้น App Store Connect
1. Push โค้ดล่าสุดขึ้น GitHub (`git add`, `git commit`, `git push`)
2. เปิด GitHub Repo > แท็บ **Actions** > เลือก workflow **Release to Apple App Store (iOS & macOS)**
3. กด **Run workflow**:
   - **platform**: `both` (สร้างและอัปโหลดทั้ง iOS และ macOS พร้อมกัน)
   - **target**: `MixPracticeStudioPro`
   - **build_number**: เว้นว่างไว้ (ระบบจะใช้เลขรัน GitHub Actions อัตโนมัติ)
4. รอประมาณ 15–25 นาที เมื่อสำเร็จ Build จะไปปรากฏใน **App Store Connect > TestFlight** และหน้าเวอร์ชันของทั้ง **iOS** และ **macOS**

---

## ขั้นที่ 6: กรอกข้อมูลหน้าร้านและส่งตรวจ (Submit for Review)
ใน App Store Connect สำหรับแต่ละแพลตฟอร์ม (**iOS App** และ **macOS App**):
1. อัปโหลด **Screenshots** (iPhone 6.7"/6.9", iPad 13", และ macOS 1280x800 หรือ 2880x1800)
2. กรอก **Description**, **Keywords**, **Support URL**, **Privacy Policy URL**
3. ตั้งค่า **App Privacy** (ระบุข้อมูลที่แอพเก็บ เช่น telemetry ถ้ามี หรือไม่ผูกกับตัวตนผู้ใช้)
4. ตั้งราคาใน **Pricing and Availability**
5. เลือก **Build** ที่อัปโหลดมาจากขั้นที่ 5
6. กด **Add for Review** > **Submit to App Review**
