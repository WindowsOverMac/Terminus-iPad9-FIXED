# Porting lara-f2 features onto iPad 9 / 24A446

`Ping-2o/lara-f2` is **not** portable to `iPad12,1` by editing `isunsupported.swift`
or adding an offsets JSON. This note records exactly why, and the concrete path
to reuse its post-exploit features on top of the Terminus backend shipped here.

## What is locked to `iPhone17,5` / `24A435`

| Component | Hard-coded dependency |
|---|---|
| `lara/kexploit/libkrw.m` | `AppleH16ANEInterface` (T8140), `f2leak_tpl.hwx` / `leak23.hwx` (294,912 B), CVE-2026-132412 decmpfs leak sel0 return sites, stack offsets `S+0x590` / `S+0x6a8` / `S+0x6b0`, `g_ANEDriver` + `kernel_pmap` static addresses, 24A435 symbol table |
| `lara/kexploit/offsets_profile.m` | fail-closed `lara_profile_init()` requiring exact `iPhone17,5` + 68 `lara_offsets` + `carrier_offsets`, completeness 68/68; bundled JSONs only for 24A435 / 24A437 / 24B115 / 24B156 / 24C69 |
| `lara/kexploit/offsets.m` / `TaskRop/` | 24A435 `vm_map_entry`, `proc_ro`, `thread`/`task`, `lck_mtx_lock` spill slots (`fp-0x48`) |
| `lara/kexploit/pe/vfs.m`, `pe/sbx.m`, `pe/apfs.m`, `decrypt.m`, `ota.m` | 24A435 `namecache`, `vnode`, `mbuf`, sandbox kext offsets |
| `isunsupported.swift` | gates exploit to `iPhone17,5` / iOS 27.0.0 |

Changing only the device gate makes `lara_profile_init()` fail closed and, even if
bypassed, would call the wrong kernel addresses.

## What this repository provides instead

Terminus implements the same ANE plane-ID (`0x581`) bug for iOS/iPadOS 27.0–27.2.1
with a **public, exact-build gated `krw_*` API** (`sources/krw/krw.h`):

```
krw_init(logger) / krw_deinit()
krw_kreadbuf(kaddr, buf, size) / krw_kwritebuf(kaddr, buf, size)
krw_kwrite64_exact / krw_kzero64 / krw_kmax64
krw_run_probe() / krw_run_bulk_probe() / krw_info()
```

plus `ipad12,1-24A446` in `sources/krw/target_profile.m` and the `read_h12_template` /
`zero_h12_template` / `write_max_template` / `write_exact6_template` carriers.

## Bridge path (laraTERMINUS-style)

A future lara UI port on iPad 9 should **replace `lara/kexploit/libkrw.m`**, not patch it:

1. Implement the `lara/kexploit/libkrw.h` surface (`krw_init`, `kread64/32/16/8`,
   `kread_buf`, `kwrite64/32/16/8`, `kwrite_buf`, `kslide`, `kbase`, `krw_is_kptr`) by
   translating to Terminus `krw_kreadbuf` / `krw_kwritebuf` (RMW for sub-qword widths)
   and `krw_info().kernelSlide` / `kernelBase`.
2. Replace the `krw_bridge.h` `ds_*` wrappers' calls to F2-specific `krw_pin_slide()`
   and `g_ANEDriver` with Terminus initialization and `krw_info()`.
3. Derive a fresh **68-entry `lara_offsets` + `carrier_offsets` JSON** for
   `iPad12,1 / 24A446` from the exact iPad 9 kernelcache (struct member offsets and
   symbol addresses; these cannot be copied from `iPhone17,5 / 24A435`).
4. Update `isunsupported.swift` to allow `iPad12,1 / 27.0.1 (24A446)` **only** after
   `lara_profile_init()` succeeds for that exact pair.
5. Re-derive RemoteCall / VFS / sandbox / decrypt layout constants from the iPad 9
   24A446 kernelcache before enabling those features; keep them fail-closed.

Until steps 3–5 are done, the safest working feature set on iPad 9 is the Terminus
kernel R/W primitive + proof shipped in this repository.

## Reproducing the profile

```bash
./scripts/generate_profile.sh
```
It invokes c22dev/OffsetFinder2 with `device_profiles/ipad12,1-24a446.json`
and writes `offsets/iPad12,1 27.0.1 24A446.h`.
