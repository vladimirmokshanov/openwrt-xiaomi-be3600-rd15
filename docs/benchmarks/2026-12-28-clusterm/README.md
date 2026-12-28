# Xiaomi BE3600 RD15 — WireGuard / ClusterM v1.6 throughput

28 December 2026 · Physical RD15, Stable 5.4.213-r2-derived experimental build (ARMv7, QSDK Linux 5.4.213). ClusterM upstream release: [v1.6](https://github.com/ClusterM/wg-obfuscator/tree/v1.6), commit `6440304054a27158b6d373545925880f0e51bafb`.

## Results / Результаты

Local isolated 1 GbE link, TCP iperf3; 64 completed measurements: 48 native/raw, 16 ClusterM. P1 is the median of three approximately six-second runs per direction after warm-up; P4 is a single four-stream run. TX and RX are relative to the router. Values are receiver throughput in Mbit/s.

Изолированный локальный канал 1 Гбит/с, TCP iperf3. 64 замера: 48 обычных, 16 с ClusterM. P1 — медиана трёх шестисекундных измерений после прогрева; P4 — один замер в четыре потока. TX/RX — передача/приём относительно роутера, Мбит/с.

| Scenario | P1 TX | P1 RX | P4 TX | P4 RX |
|---|---:|---:|---:|---:|
| raw4 | 897.0 | 820.3 | 940.1 | 930.5 |
| raw6 | 873.4 | 685.8 | 923.6 | 635.3 |
| wg4-4 | 467.3 | 495.5 | 423.0 | 471.0 |
| wg4-6 | 448.0 | 478.3 | 405.0 | 461.4 |
| wg6-4 | 452.4 | 464.0 | 411.5 | 441.3 |
| wg6-6 | 452.0 | 457.5 | 402.6 | 425.8 |
| cluster4-4 | 183.5 | 140.9 | 150.8 | 129.7 |
| cluster4-6 | 182.8 | 140.9 | 147.7 | 134.7 |

Scenario suffixes denote outer and inner IP families respectively; raw4/raw6 have no tunnel. All native and wrapped results in this table were measured on the same experimental build, not combined from the earlier baseline.

With IPv4 outer and IPv4 inner, ClusterM yielded 183.5/140.9 Mbit/s compared with native WireGuard 467.3/495.5 Mbit/s (approximately 61% and 72% lower, respectively). IPv6 inner traffic was tested over IPv4 outer, while outer IPv6 is unsupported in this tested ClusterM release.

ClusterM с внешним и внутренним IPv4 показал 183.5/140.9 Мбит/с против 467.3/495.5 Мбит/с обычного WireGuard. Внешний транспорт IPv6 в проверенной версии ClusterM не поддерживается.

## Scope / Ограничения

- Local throughput test only; no WAN, 2.5 GbE, filtering, or external network tests. Hardware offload was not demonstrated.
- Svarkovsky nolibc was not benchmarked: ARMv7 build failed on missing architecture-specific support. No second image was flashed.
- Original private Stable r2 firmware and configuration were restored and verified after the trial. Experimental firmware binaries are not distributed here; vendor redistribution rights and complete corresponding source remain unresolved.
- CSV contains only sanitized measurement fields, with no network identifiers, credentials, or configuration.

[64 measurement rows (CSV)](results.csv) · [Earlier native WireGuard benchmark](../2026-12-28-wireguard/)
