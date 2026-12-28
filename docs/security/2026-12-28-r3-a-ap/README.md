# RD15 r3-A-AP: selective kernel security backports

**28 December 2026 · Xiaomi BE3600 RD15 only · source-only update**

A privately built RD15 AP image using Linux QSDK 5.4.213 and seven selected backports was tested on physical RD15 hardware. The candidate kept the previous private AP filesystem contents and configuration, with the hardened kernel and a dormant additional userspace component. No new service or tunnel was enabled. The installation was tested, explicitly confirmed, and successfully rebooted. This report does not distribute that image or component.

## Four additional kernel fixes

The four files in `patches/` are the exact unmodified upstream stable patch inputs used in the build. Their bytes were independently compared with upstream commit exports (4/4 matches). This verifies the patch inputs, not every local applied-tree difference or the complete corresponding source of the firmware.

| Area | Fix | Exact upstream stable commit |
|---|---|---|
| IPv6 fragmentation | Reference lifetime correction | [Linux 5.4.227](https://github.com/gregkh/linux/commit/6b6d3be3661bff2746cab26147bd629aa034e094) |
| Traffic scheduler | CVE-2023-0590, qdisc lifetime correction | [Linux 4.19.300](https://github.com/gregkh/linux/commit/f782929b90b5ac88d4445c853949d9efa6db6bae) |
| Unix sockets | CVE-2023-4622, queue synchronization | [Linux 5.4.255](https://github.com/gregkh/linux/commit/4821df2ffe38d629170edc266e65fa05970e0745) |
| UBI | CVE-2023-31085, erase block validation | [Linux 5.4.258](https://github.com/gregkh/linux/commit/c6d358387632a6d45b3e5d4c310cfec1bde59423) |

The existing three backports of CVE-2022-47929, CVE-2023-32233 and CVE-2024-1086 were retained. The published 4.19 qdisc patch was selected for source-context compatibility with the QSDK tree; it changes the same operations as the corresponding upstream fix. These are selected fixes, not a complete security audit or an update to a newer supported kernel.

## Verified scope

- Exact hardened kernel FIT reproduced byte-for-byte; device tree and packaged kernel modules unchanged. Offline checks confirmed matching kernel release, module ABI/export metadata and selected structure layouts.
- ARM userspace service/startup checks passed in QEMU; the physical RD15 subsequently booted the exact hardened kernel.
- The prior private AP profile was restored, with all 47 configuration files matching byte-for-byte; original authenticated SSH and HTTPS management worked on both wired paths.
- After confirmation and one controlled reboot: both wired ports negotiated 1 Gbit/s; both 2.4 GHz and 5 GHz radios had authorized clients with increasing bidirectional traffic counters. The reserve stock slot remained unchanged. No new tunnel or additional running service was observed.

These observations are for one physical RD15. They do not prove compatibility with RD16, RD16B, RN06 or other models. No 2.5 Gbit/s, MLO, extended thermal/load, filtering or WAN throughput tests were performed. Vendor Qualcomm OpenSSL remains 1.1.1l; the proposed 1.1.1w update was **not integrated**. Linux 5.4.213 remains an old kernel with unresolved security risks.

## Publication scope

This is a small **source-only** patch subset and test report, not a complete corresponding-source tree, not a cold-build reproduction, and not an installable release. No firmware image, compiled software, closed vendor material, private configuration, credentials or installation procedure is included. The exact upstream patch attribution and license notices are preserved; see `licenses/README.md` and `SHA256SUMS`. The full donor/software redistribution question remains unresolved. Do not treat this report as authorization to distribute or flash a binary.
