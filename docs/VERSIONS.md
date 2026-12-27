# Version map / Версии и контрольные суммы

**Internal candidate artifact identifiers only; there are no firmware downloads in this repository.** Filename `UNTESTED` is historical artifact naming; Stable factory V3 subsequently passed the limited physical trial. SHA256 is an identity check, not a signature, safety guarantee, or redistribution permission.

| Variant | Artifact | Bytes | SHA-256 |
|---|---|---:|---|
| Stable r2 V3 | `openwrt-xiaomi-rd15-20261227-stable-r2-PUBLIC-LUCI-V3-UNTESTED-factory.ubi` | 23461888 | `f6fd423e5db24201190c6e1b0275c48d674779b82312e8f6482df350f8d867a6` |
| Stable r2 V3 | `openwrt-xiaomi-rd15-20261227-stable-r2-PUBLIC-LUCI-V3-UNTESTED-sysupgrade.bin` | 23462196 | `733cf7a3ae86519552e592cb4b342c9ddab5ca32f16ad12f43d56b4a6405c390` |
| MANUAL-EARLY V3 | `openwrt-xiaomi-rd15-20261226-manual-early-PUBLIC-LUCI-V3-UNTESTED-factory.ubi` | 23461888 | `442508312b550529551d6103afe450cc73b0a1485cf341434df11617baa768ac` |
| MANUAL-EARLY V3 | `openwrt-xiaomi-rd15-20261226-manual-early-PUBLIC-LUCI-V3-UNTESTED-sysupgrade.bin` | 23462196 | `c8c463ff6e11008afbae96497a69ad632ff712fbb6b7b5595f10bbc1587e1a68` |
| November V3 | `openwrt-xiaomi-rd15-25.12.6-november-PUBLIC-LUCI-V3-UNTESTED-factory.ubi` | 19005440 | `68ec661379a4c69ed0cdb80e380fcb00d784e4f0208be8fbe4f8db59cd439656` |
| November V3 | `openwrt-xiaomi-rd15-25.12.6-november-PUBLIC-LUCI-V3-UNTESTED-sysupgrade.bin` | 19005753 | `aa534891163383a8092f1aa1bebbbdb74b4977be6c85e53764915da8af1c0c6c` |

All 6 artifacts were packed twice byte-for-byte identical from cached source-derived stages. UBI/FIT/rootfs metadata verified. Each variant completed 31 static checks plus actual ARM UCI/rc.common/procd/rpcd/uhttpd/px5g/Dropbear workflows in isolated QEMU (synthetic netifd LAN metadata only). No hardware emulation claim. Stable factory V3 physically tested only; the `sysupgrade.bin` files are packaging outputs, not approved for installation on hardware.

Source provenance: December RomikB `333ac3ea394d00db4f8d6386ad72f459e076e2b1` / QSDK kernel source commit `c2ca06284375ae9af06de73ea309065cc1be6e7b`, stock donor 1.0.111. November local candidate `a4354f643f93bda7a61823b8031b349bd915e733`, OpenWrt v25.12.6 base `64900e756efa667774214f9c6b17c113222e01f7`, donor 1.0.106. These are provenance identifiers from build records, not evidence that local commits are in public GitHub. Images used an ARMv7 Cortex-A7 toolchain and QSDK Linux 5.4.213. The Stable r2 rebuild applied three Linux patches under `source/kernel-patches/`. Full cold build remains unverified.
