# Xiaomi Router BE3600 2.5G (RD15) — OpenWrt/QSDK, LuCI onboarding V3

**Development report and selected open-source material only. Firmware binaries are not distributed.** Unofficial project, unrelated to Xiaomi or the official OpenWrt release service. [Русский](README.ru.md)

## Scope
Only Xiaomi Router BE3600 2.5G, **hardware model RD15**. Verify the Model sticker and `nvram get model` on the stock OS returns `RD15`. Do not use on RD16, RD16B, RN06/international, BE3600T/BE36T or any other revision; they were not tested. Qualcomm IPQ5332, `qcom,ipq5332-ap-mi04.1-c2`, ARM32 `ipq53xx/ipq53xx_32`, QSDK Linux 5.4.213. The RD15 hardware topology is one 2.5GbE plus three 1GbE ports; only the 1G link and isolated port4 were exercised here, with no measured 2.5G performance. The [manufacturer's global BE3600 page](https://www.mi.com/global/product/xiaomi-router-be3600/specs/) describes the family/international offering, not evidence that RN06 is compatible or that all its specifications are identical to this RD15. Wi-Fi 7/MLO functionality of this build is not established.

| Variant | Generic V3 validation |
|---|---|
| Stable r2 (Dec 27) | Physical isolated wired onboarding, TLS1.3 LuCI, personal password, SSH, unconfirmed software rollback to Xiaomi 1.0.106. |
| MANUAL-EARLY (Dec 26) | Offline actual ARM init/procd/auth tests only; generic V3 untested on hardware. |
| November (25.12.6) | Offline actual ARM tests with TLS1.2 explicitly selected; modern browser negotiation and generic hardware boot unverified. |

All three original private builds had physical evidence, but that is not proof of the generic variants. Stable V3 was tested on a single RD15. Initial connection is port4 only, PC `169.254.15.2/30`, router `169.254.15.1/30`; no DHCP, RA, WLAN or WAN. HTTPS worked about 50 seconds after boot, blank initial LuCI account could set an individual password; until then SSH and plaintext HTTP were closed. After setup the same password authenticated SSH, empty credentials and empty-password reset were denied. Unconfirmed reboot returned the untouched Xiaomi reserve. No automatic slot confirmation. We did not test public V3 Wi-Fi/WPA3/MLO, 2.5G performance, cold boot matrix or broad compatibility.

Stable r2 has three selected security backports (CVE-2022-47929, CVE-2023-32233, CVE-2024-1086), not a security guarantee. Linux 5.4 and vendor OpenSSL 1.1.1l are old; do not expose management to the Internet. Experimental Linux 6.18.39 is excluded.

[Versions and hashes](docs/VERSIONS.md) · [Installation (documented lab trial, not a release)](docs/INSTALLATION.en.md) · [Recovery](docs/RECOVERY.ru.md) · [Local-source build approach](docs/BUILD.md) · [License audit](docs/LICENSE-AUDIT.md).

`source/` provides selected text overlay/config, GPL kernel patches and diagnostic marker source; it is **not complete corresponding source** for the firmware. No stock images, Qualcomm/vendor binary blobs, cached compiled stages, personal configuration or keys are included. Byte-identical packaging was verified from cached source-derived stages, not a clean end-to-end cold build. Credits: RomikB, OpenWrt/LuCI, Linux, Qualcomm Innovation Center/CodeLinaro and upstream contributors. All third-party copyright/licence terms remain applicable.

**28 December update:** [r3-A-AP selective kernel backports and physical validation](docs/security/2026-12-28-r3-a-ap/) (source-only, four additional upstream fixes; no firmware binary).
