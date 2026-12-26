# Terminus-iPad9 — iPad 9 (iPadOS 27.0.1 / 24A446)

 مبني على [Revealer-team/Terminus](https://github.com/Revealer-team/Terminus) مع بروفايل
 **iPad12,1 / 24A446** مولَّد من `kernelcache.release.ipad12p` الحقيقي باستخدام
 [c22dev/OffsetFinder2](https://github.com/c22dev/OffsetFinder2).

 الهدف: توفير kernel read/write (ANE F2 plane-ID bug) يعمل على **iPad 9 (Wi-Fi, `iPad12,1`, A13/T8030)**
 بنظام **iPadOS 27.0.1 (24A446)** كبديل عن المسار الخاص بـ `lara-f2` الذي يدعم فقط `iPhone17,5 / 24A435`.

> **تنبيه مهم:** البروفايل مُشتق من الكيرنل كاش دون تجربة على جهاز حقيقي (لا أملك iPad ولا Mac).
> يجب تشغيل `RUN TESTS` على جهازك للتحقق (`KRW PROOF PASS`). إن فشل `krw_init` في فحص
> `host_statistics64`، أعد البناء بالمتغير `fixup-plus-8000` الموضح أدناه.

---

## لماذا لا يكفي تعديل `isunsupported.swift` في `lara-f2`؟

`lara-f2` ليس «تطبيقًا عامًا + ملف أوفستات»: نواة الاستغلال `lara/kexploit/libkrw.m`،
وقوالب `.hwx` (`f2leak_tpl.hwx`, `leak23.hwx`)، و68 أوفستًا، وRemoteCall/VFS/sandbox
كلها مرتبطة بـ `iPhone17,5 / iPhone 16e` و`AppleH16ANEInterface` على `24A435`
(انظر `docs/PORTING_LARA_F2.md`). لذلك استخدمنا **Terminus** كطبقة kernel R/W
(وهي نفس الثغرة وتدعم 27.0–27.2.1) وأضفنا لها بروفايل iPad 9؛ وهي أقرب نقطة عمل فعلية
لبناء تطبيق lara فوقها لاحقًا عبر واجهة `krw_*`.

## الجهاز المدعوم

| الحقل | القيمة |
|---|---|
| الجهاز | iPad 9 Wi-Fi (`iPad12,1`, board `J181AP`, A13 / T8030) |
| النظام | iPadOS 27.0.1 (`24A446`) |
| الكيرنل | `Darwin Kernel Version 27.0.0 ... RELEASE_ARM64_T8030` |
| ANE kext | `com.apple.driver.AppleH11ANEInterface` (HWX subtype 3 / h12) |
| IPSW | `iPad_10.2_2021_27.0.1_24A446_Restore.ipsw` (`sha256: 5310baca...f0da6`) |
| البروفايل | `ipad12,1-24A446` في `sources/krw/target_profile.m` |
| الأوفستات | `offsets/iPad12,1 27.0.1 24A446.h` + `device_profiles/ipad12,1-24a446.json` |

> إذا كان جهازك **iPad 9 Cellular (`iPad12,2`)** أو بناءً مختلفًا عن `24A446`،
> لا يعمل هذا البروفايل؛ أولّد لك بروفايلًا جديدًا من الـ IPSW الخاص بجهازك.

## بناء IPA عبر GitHub Actions (بدون Mac)

المستودع يحتوي `.github/workflows/build-ipad9.yml`:

1. افتح **Actions → Build Terminus-iPad9 IPA → Run workflow**.
2. اختر `variant`:
   - `fixup-plus-8000` (الافتراضي): عناوين `host_statistics64` المُتحقَّق منها على جهازك
     (`+0x8000` فوق اشتقاق OffsetFinder2).
   - `kernelcache-exact`: العناوين الخام من OffsetFinder2 (`base = __TEXT - 0x8000`)؛
     فشلت على الجهاز في فحص `PROOF_BULK`.
3. اختر `signing`:
   - `auto`: يوقّع الـ IPA إذا أضفت الأسرار أدناه، وإلا ينتج IPA غير موقّع.
   - `unsigned`: IPA غير موقّع لتوقيعه محليًا بـ Sideloadly / AltStore.
   - `signed`: يُجبر التوقيع ويفشل إن لم تكن الأسرار مضبوطة.
4. حمّل الـ IPA من **Artifacts**.

### توقيع IPA داخل GitHub (اختياري)

أضف في **Settings → Secrets and variables → Actions → New repository secret**:

| السر | المحتوى |
|---|---|
| `SIGNING_P12` | شهادة `Apple Development` بصيغة `.p12` مضمّنة بـ base64 |
| `SIGNING_P12_PASSWORD` | كلمة مرور الـ `.p12` |
| `SIGNING_PROVISION_PROFILE` | ملف `.mobileprovision` الذي يحتوي على UDID جهازك، بصيغة base64 |
| `SIGNING_IDENTITY` | *(اختياري)* اسم الشهادة مثل `iPhone Developer: ...`؛ يُؤخذ تلقائيًا إن تُرك فارغًا |

لتحويل ملف إلى base64 على Windows:
```powershell
[Convert]::ToBase64String([IO.File]::ReadAllBytes("cert.p12")) | Set-Clipboard
```
ثم فعّل **Developer Mode** على iPad (Settings → Privacy & Security → Developer Mode) قبل التثبيت.

## البناء محليًا على macOS

```bash
xcodebuild -project Terminus.xcodeproj -scheme Terminus -configuration Release \
  -sdk iphoneos -destination 'generic/platform=iOS' archive
```
الافتراضي الآن هو `+0x8000`؛ لاستخدام العناوين الخام أضف `GCC_PREPROCESSOR_DEFINITIONS='$(inherited) IPAD9_FIXUP_BASE_KERNELCACHE_EXACT=1'`. يعمل البناء على Xcode 26.x أو 27 (تم استبدال اعتماد `krw.m` على ترويسات `vm_statistics64` بتخطيط iOS 27 مستقل عن الـ SDK، مع `-target arm64-apple-ios27.0`).

## البناء عبر Codemagic

الملف `codemagic.yaml` في جذر المستودع يعرّف 3 workflows:
- `build-ipad9-unsigned`: IPA غير موقّع بعناوين `+0x8000` (الافتراضي المؤكَّد على جهازك؛ اختر هذا).
- `build-ipad9-kernelcache-exact-unsigned`: العناوين الخام من OffsetFinder2 (للمقارنة فقط).
- `build-ipad9-signed`: يوقّع الـ IPA باستخدام Environment Group باسم `terminus_signing` يحوي `SIGNING_P12` و`SIGNING_P12_PASSWORD` و`SIGNING_PROVISION_PROFILE` و`SIGNING_IDENTITY` الاختياري.

اربط المستودع في Codemagic واختر الـ workflow المناسب.

## التحقق على الجهاز

افتح التطبيق واضغط **RUN TESTS**:
- `PASS` + `Kernel base` / `Kernel slide` + `Capabilities: 0xbff` ⇒ البروفايل يعمل.
- إن ظهر خطأ في `error 59 / bad program image` ⇒ جهاز A13 يحتاج مسار **compiler-clone transport**
  بمعمارية `h12` ورمز MLIR `h12g` (موثّق في README الخاص بـ OffsetFinder2).
- إن فشل فحص `host_statistics64` ⇒ جرّب بناء `build-ipad9-kernelcache-exact-unsigned`
  (`-DIPAD9_FIXUP_BASE_KERNELCACHE_EXACT=1`).

### نتيجة الاختبار الحقيقي على iPad12,1 / 24A446 (ديسمبر 2026)

تأكّدت على الجهاز صحة الأجزاء الأساسية من البروفايل:
```
HWX_LAYOUT native_read maps=0x52bc,0x53cc,0x54dc,0x55ec common_index=16 capacity=32
HWX_LAYOUT zero maps=0x45f0/0x4724
templates verified (read/write_max/write_exact/zero64) hwx_subtype=3
KASLR RESOLVED slide=0x00000000403a0000 base=0xfffffff0473ac000
EXACT_SCRATCH READY writes=82 fixed_copyout_relay=ready
KASLR PASS ... exact_store=ready fixed_copyout_relay=ready
KRW_API INIT ready capabilities=0xbff
```
أي أن هندسة حاملات ANE، والـ scratch، والـ templates، والـ staticKernelBase/traceRingCounter كلها صحيحة.

لكن اختبار `PROOF_BULK` فشل في خطوة إعادة توجيه ack:
```
KBULK END partial=1 pointer_restored=1 ack_ready=0
FAIL ... acknowledgement cache observed 0x0000000000000008
       instead of 0xfffffff04afb98ec; cleanup=PASS
```
القيمة `0xfffffff04afb98ec` هي بالضبط `bulkReadDataBase + slide` من البروفايل الافتراضي؛ أي أن عناوين `host_statistics64` data bases تحتاج الإزاحة `+0x8000` (كما في بروفايل `iphone12,8-24A446` المُتحقَّق منه). **الحل:**ابنِ وثبّت `build-ipad9-unsigned` (الافتراضي أصبح `+0x8000`) ثم أعد `RUN TESTS`؛ من المتوقع أن يظهر `KRW PROOF PASS`.

## إعادة توليد الأوفستات

```bash
pip3 install capstone
brew install blacktop/tap/ipsw
git clone https://github.com/c22dev/OffsetFinder2.git ../OffsetFinder2
./scripts/generate_profile.sh
```

---

## English summary

This repo adds an `iPad12,1 / 24A446` (iPad 9 Wi-Fi, A13, iPadOS 27.0.1)
target profile to Revealer-team/Terminus. Offsets were generated with
c22dev/OffsetFinder2 from the real `iPad_10.2_2021_27.0.1_24A446_Restore.ipsw`
kernelcache. ANE carrier geometry (235/236, 91/92, postLink 0, `read_h12_template`,
`zero_h12_template`, capabilities `0xbff`) is adopted from Terminus' hardware-validated
`iphone12,8-24A446` row (identical A13/H12 ANE generation and build); the three
`host_statistics64` data bases have a compile-time `+0x8000` alternative if the
chained-fixup derivation fails on device. A macOS GitHub Actions workflow builds
a signed or unsigned IPA. **Not yet hardware-verified** — run `RUN TESTS` on device.

## Credits & license

- [Revealer-team/Terminus](https://github.com/Revealer-team/Terminus) — exploit and public `krw_*` API (GPLv3)
- [c22dev/OffsetFinder2](https://github.com/c22dev/OffsetFinder2) — automatic profile generation (GPLv3; credit: c22dev)
- [0xjohnny](https://x.com/0xjohnny) — the ANE kernel exploit
- [Ping-2o/lara-f2](https://github.com/Ping-2o/lara-f2) — reference for the post-exploit toolbox
- License: GPLv3 (see `LICENSE.txt`)
