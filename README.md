## RTL8XXXU Drivers

![Monitor mode](https://img.shields.io/badge/monitor%20mode-supported-brightgreen.svg)
![Frame injection](https://img.shields.io/badge/frame%20injection-supported-brightgreen.svg)
![Mesh mode](https://img.shields.io/badge/mesh%20mode-unknown-lightgrey.svg)
![Android](https://img.shields.io/badge/android-supported-blue.svg)
![NetHunter](https://img.shields.io/badge/NetHunter-supported-red.svg)

Upstream driver from https://github.com/gregkh/linux for Realtek 802.11n USB wireless adapters, backported for kernels 3.10 – 4.9 with Android & NetHunter support.

## Supported Chipsets

| Chipset | STA | Monitor & Injection | AP Mode | Concurrent (STA+AP) |
| :--- | :---: | :---: | :---: | :---: |
| **RTL8188EU** | Yes | Yes | No | No |
| **RTL8188FU** | Yes | Yes | Yes | Yes |
| **RTL8192CU** | Yes | Yes | No | No |
| **RTL8192EU** | Yes | Yes | Yes | No |
| **RTL8192FU** | Yes | Yes | Yes | No |
| **RTL8710BU** | Yes | Yes | Yes | No |
| **RTL8723AU** | Yes | Yes | No | No |
| **RTL8723BU** | Yes | Yes | Yes | No |

## Implement your own kernel

### Kernel < 4.4

Clone into drivers/net/wireless/rtl8xxxu inside your kernel source:

```bash
git clone https://github.com/naosil/rtl8xxxu drivers/net/wireless/rtl8xxxu 
```

Add to drivers/net/wireless/Kconfig:

```kconfig
source "drivers/net/wireless/rtl8xxxu/Kconfig"
```

Add to drivers/net/wireless/Makefile:

```makefile
obj-$(CONFIG_RTL8XXXU) += rtl8xxxu/
```

### Kernel ≥ 4.4

Remove the outdated built-in driver and replace it with this repository:

```bash
rm -rf drivers/net/wireless/realtek/rtl8xxxu
git clone https://github.com/naosil/rtl8xxxu drivers/net/wireless/realtek/rtl8xxxu 
```

### Kconfig

Enable these options in your defconfig, then compile your kernel:

```kconfig
CONFIG_CFG80211_WEXT=y
CONFIG_MAC80211=y
CONFIG_USB=y
CONFIG_RTL8XXXU=y
CONFIG_RTL8XXXU_UNTESTED=y
```
## Firmware

This driver requires external Realtek firmware binaries. You can install them systemlessly using the wireless firmware magisk module 

**Module:** https://github.com/naosil/wfm

## Monitor and Injection

Switch the adapter into monitor mode:

```
$ airmon-ng check kill
$ ip link set <interface> down
$ iw dev <interface> set type monitor
$ ip link set <interface> up
```

Test packet injection capability:

```
$ aireplay-ng --test <interface>
```

Return to managed mode:

```
$ ip link set <interface> down
$ iw dev <interface> set type managed
$ ip link set <interface> up
```

## Reporting Issues

If you encounter driver panics, firmware errors, or injection failures, please open an issue on GitHub with your kernel version and USB ID (`uname -a` and `lsusb`).
Attach the full **dmesg**, **logcat**, and any relevant **tool logs** to help reproduce and fix the problem.

