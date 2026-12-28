# Xiaomi Router BE3600 RD15 — local WireGuard throughput (Stable r2)

**Measured 28 December 2026 on a single RD15.** This is a local benchmark of the existing private Stable r2 firmware; no reflashing, public V3 firmware equivalence claim, WAN test, or third-party service was involved. Results apply to this configuration and workload, not guaranteed maximum throughput.

## Hardware and software
- Xiaomi Router BE3600 2.5G, hardware RD15, IPQ5332, ARMv7 (32-bit), four logical CPUs; reported maximum CPU frequency 1.1 GHz.
- OpenWrt 25.12-20261226 r0-333ac3e, QSDK Linux 5.4.213-r2; module `wireguard.ko` package `kmod-wireguard-5.4.213.1.0.20220627-r1`, tools 1.0.20260223. Kernel module vermagic `5.4.213 SMP preempt mod_unload ARMv7 p2v8`. Module SHA-256 `62d789bb6615bef0bbdce6ef926fea0e8860749135487bb69fcb95e61bd31d57`.
- Local peer: x86-64 OpenWrt 24.10.4 / Linux 6.6.110, 4 logical CPUs, native WireGuard tools 1.0.20210914. Both RD15 Ethernet links negotiated 1000 Mbps; the path used a local 1GbE Ethernet LAN. This is not a 2.5G test.
- iperf3 3.22 (RD15) / 3.17.1 (peer). TCP receiver goodput in decimal Mbps. 6-second measured runs after 1-second warm-up, 3 repetitions with one parallel TCP stream (P1), one exploratory run with four streams (P4), in each direction. RD15 initiated the control connection; reverse mode sends data from peer to RD15. 48 completed runs. One interrupted preliminary raw trial was discarded before the WG setup, not counted; all completed runs are retained in the CSV. P4 is not a repeated median.
- Raw IPv4/IPv6 reference and all four independent outer/inner family combinations. IPv6 outer is **link-local on the same LAN**, not WAN IPv6. Inner IPv4 and IPv6 used temporary point-to-point test routes; no default route advertised. WG MTU 1420 for both outer families. Both peers' actual outer endpoints and inner ping confirmed; WG transfer counters increased during measured runs. No change to persistent configuration or production tunnels. Temporary peer on gateway inside isolated namespace with no default route or IP forwarding; RD15 has no network namespace support and used only temporary exact host routes. Temporary random keys never reused. All test objects removed afterwards.
- CPU busy (%) calculated from `/proc/stat` deltas (all 4 cores, idle+iowait excluded), including background and test overhead; busiest-core number is the maximum of individual per-run averaged core percentages, not peak instantaneous usage. NSS/PPE/ECM modules loaded; sampled aggregate IPv4/IPv6 PPE accelerated TCP/UDP/total count was zero during the test, so WG hardware offload was **not demonstrated**. These measurements do not directly prove every packet's acceleration path.

## Results
P1 = median (min–max), Mbps. P4 = single exploratory measurement. TX = from RD15, RX = to RD15. Busy-core max and aggregate CPU shown for P1.

| Test | P1 TX Mbps | P1 RX Mbps | P4 TX Mbps | P4 RX Mbps | CPU TX / RX median | Busiest core TX / RX max |
|---|---:|---:|---:|---:|---:|---:|
| Raw TCP IPv4 | 755.9 (613.4–768.2) | 925.7 (890.1–925.7) | 903.5 | 924.5 | 24.2% / 33.1% | 52.7% / 73.6% |
| Raw TCP IPv6 | 833.3 (829.9–864.5) | 907.6 (900.0–911.4) | 924.4 | 907.7 | 27.4% / 35.1% | 61.9% / 68.4% |
| WG IPv4 outer / IPv4 inner | 454.0 (452.6–458.5) | 452.3 (450.7–452.6) | 411.1 | 434.8 | 46.3% / 48.7% | 85.0% / 85.6% |
| WG IPv4 outer / IPv6 inner | 439.5 (436.6–443.5) | 440.4 (440.2–440.6) | 391.6 | 414.4 | 46.1% / 49.6% | 84.8% / 85.5% |
| WG IPv6 outer / IPv4 inner | 441.0 (437.1–444.1) | 422.1 (420.0–422.8) | 399.1 | 379.1 | 45.4% / 55.2% | 84.8% / 86.1% |
| WG IPv6 outer / IPv6 inner | 431.3 (418.1–443.0) | 414.5 (413.7–415.2) | 396.7 | 366.5 | 45.9% / 54.3% | 84.1% / 86.6% |

Native WireGuard P1 medians across the four combinations: **TX 431.3–454.0 Mbps, RX 414.5–452.3 Mbps**. Raw IPv4 P1 reference medians 755.9/925.7 Mbps. Results should not be extrapolated to WAN or all hardware.

## Other transport implementations — not measured
- WireGuard plus obfuscated/wrapped UDP transport: not installed on this ARMv7 firmware. A peer-side implementation exists but no verified compatible local executable was available on the RD15 or in the relevant saved build artifacts; the earlier verified artifact for another CPU architecture is not compatible. N/A; a peer-only or synthetic substitute would be misleading.
- AmneziaWG: package/module/tool absent in the current firmware; archived compatibility notes are not a working installed implementation. No verified compatible existing ARMv7 binaries found. N/A.
- Other relay/encapsulation stacks: no equivalent local pair on current firmware, not benchmarked. Presence of a socket relay is not evidence that a specific obfuscated transport was tested. No external traffic or attempt to bypass operator controls. No untested binaries, package changes or temporary installations.

## Limitations
This is one local benchmark, not a standardized lab certification or VPN service speed test. No public V3 Wi-Fi/MLO/2.5G result, no WAN latency/congestion/reliability comparison, no UDP loss/jitter claims, no obfuscation throughput claim. P1 measured repeated short TCP transfers, P4 one exploratory run, not sustained thermal stability. Active background services were not stopped. CPU includes background, transfer-counter deltas include the WG control/ACK overhead. Retain the raw private telemetry locally; the included [results.csv](results.csv) contains only anonymized numbers.
