# Release gates

- [x] Exact device identity RD15, model exclusion, verified Stable V3 first wired onboarding and unconfirmed stock rollback on one unit.
- [x] Generic V3 rootfs static checks and original ARM rc.common/UCI/procd/px5g/uhttpd/Dropbear tests all three versions; November TLS1.2 explicit only.
- [x] Six artifacts deterministic cached-stage packaging and image identities recorded; no credentials in the selected public-source subset.
- [ ] Full clean cold rebuild from exact source + feed/toolchain pins; corresponding source for all actual GPL/LGPL binaries; reproducibility from clean source rather than cached stages.
- [ ] Individual component license mapping; explicit vendor firmware rights or replace/remove restricted components; appropriate notices.
- [ ] Generic hardware tests for MANUAL-EARLY and November; modern browser TLS negotiation on November; full Stable V3 Wi-Fi/WPA3/MLO, throughput/2.5G, cold boot and recovery.
- [ ] Security maintenance plan for legacy QSDK and vendor OpenSSL.
- [ ] Public binary review and separate owner approval after every remaining gate. The source-only package intentionally contains no firmware files.
- [x] Publisher approved GPL-2.0-only for original project changes; existing Apache-2.0/GPL terms and notices retained. Only this selected source/docs allowlist is approved for publication.
