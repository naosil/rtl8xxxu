/* SPDX-License-Identifier: GPL-2.0-only */
#ifndef _RTL8XXXU_COMPAT_H
#define _RTL8XXXU_COMPAT_H

#include <linux/version.h>
#include <linux/kernel.h>
#include <linux/bitops.h>
#include <linux/string.h>
#include <linux/etherdevice.h>
#include <linux/leds.h>
#include <linux/workqueue.h>
#include <net/mac80211.h>

#if LINUX_VERSION_CODE >= KERNEL_VERSION(4, 9, 0)
#include <linux/bitfield.h>
#endif

#ifndef fallthrough
#define fallthrough do {} while (0)
#endif

#ifndef BIT_ULL
#define BIT_ULL(nr) (1ULL << (nr))
#endif

#ifndef offsetofend
#define offsetofend(TYPE, MEMBER) \
	(offsetof(TYPE, MEMBER) + sizeof(((TYPE *)0)->MEMBER))
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(3, 18, 0)
#undef GENMASK
#define GENMASK(h, l) \
	(((~0UL) - (1UL << (l)) + 1) & (~0UL >> (BITS_PER_LONG - 1 - (h))))
#endif

#ifndef READ_ONCE
#define READ_ONCE(x) ACCESS_ONCE(x)
#endif

#ifndef WRITE_ONCE
#define WRITE_ONCE(x, val) (ACCESS_ONCE(x) = (val))
#endif

#ifndef __bf_shf
#define __bf_shf(x) (__builtin_ffsll(x) - 1)
#endif

#ifndef FIELD_PREP
#define FIELD_PREP(_mask, _val) \
	({ \
		((typeof(_mask))(_val) << __bf_shf(_mask)) & (_mask); \
	})
#endif

#ifndef FIELD_GET
#define FIELD_GET(_mask, _reg) \
	({ \
		(typeof(_mask))(((_reg) & (_mask)) >> __bf_shf(_mask)); \
	})
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(4, 19, 0)
static inline u8 u8_get_bits(u8 v, u8 field)
{
	return (v & field) >> (__builtin_ffs(field) - 1);
}

static inline u32 u32_get_bits(u32 v, u32 field)
{
	return (v & field) >> (__builtin_ffs(field) - 1);
}

static inline u32 u32_encode_bits(u32 v, u32 field)
{
	return (v << (__builtin_ffs(field) - 1)) & field;
}

static inline __le32 le32_encode_bits(u32 v, u32 field)
{
	return cpu_to_le32(u32_encode_bits(v, field));
}

static inline u8 u8_replace_bits(u8 old, u8 val, u8 field)
{
	return (old & ~field) | ((val << (__builtin_ffs(field) - 1)) & field);
}

static inline u32 u32_replace_bits(u32 old, u32 val, u32 field)
{
	return (old & ~field) | u32_encode_bits(val, field);
}

static inline void u8p_replace_bits(u8 *p, u8 val, u8 field)
{
	*p = u8_replace_bits(*p, val, field);
}

static inline void u32p_replace_bits(u32 *p, u32 val, u32 field)
{
	*p = u32_replace_bits(*p, val, field);
}
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(3, 18, 0)
static inline ssize_t strscpy(char *dest, const char *src, size_t count)
{
	size_t len;

	if (count == 0)
		return -E2BIG;

	len = strlcpy(dest, src, count);
	if (len >= count)
		return -E2BIG;

	return len;
}
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(3, 14, 0)
static inline void ether_addr_copy(u8 *dst, const u8 *src)
{
	memcpy(dst, src, ETH_ALEN);
}
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(4, 10, 0)
#ifndef LED_ON
#define LED_ON 1
#endif
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(4, 7, 0)
#define NL80211_BAND_2GHZ IEEE80211_BAND_2GHZ
#define NL80211_BAND_5GHZ IEEE80211_BAND_5GHZ
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(4, 0, 0)
#define RATE_INFO_BW_20 0
#define RATE_INFO_BW_40 1
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(4, 2, 0)
#ifndef ieee80211_hw_set
#define ieee80211_hw_set(hw, flg) ((hw)->flags |= IEEE80211_HW_##flg)
#endif
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(4, 3, 0)
#define IEEE80211_HW_SUPPORT_FAST_XMIT 0
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(4, 4, 0)
#define NL80211_EXT_FEATURE_CQM_RSSI_LIST 0
#define wiphy_ext_feature_set(wiphy, feature) do {} while (0)
#endif

#ifndef system_percpu_wq
#define system_percpu_wq system_wq
#endif

#endif /* _RTL8XXXU_COMPAT_H */
