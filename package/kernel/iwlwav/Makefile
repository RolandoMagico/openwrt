#
# MaxLinear (Intel/Lantiq) WAV600 "iwlwav" wireless driver
#
# The source is the iwlwav tree from AVM's GPL release 08.51 for the
# FRITZ!Box 7590 AX, drivers/net/wireless/intel/iwlwav, ported to upstream
# cfg80211/mac80211. It is kept in its own repository, released with tags
# v<date>; the tag avm-08.51 there is the tree as AVM released it.
#

include $(TOPDIR)/rules.mk

PKG_NAME:=iwlwav
PKG_VERSION:=2026.12.21
PKG_RELEASE:=1

PKG_SOURCE:=$(PKG_NAME)-$(PKG_VERSION).tar.gz
PKG_SOURCE_URL:=https://codeload.github.com/RolandoMagico/iwlwav/tar.gz/v$(PKG_VERSION)?
PKG_HASH:=a542081fcc98491d4b2f0d1927a48f1f882220613b2219db1ccd44937ba0b359

PKG_LICENSE:=GPL-2.0-only OR BSD-2-Clause
PKG_LICENSE_FILES:=LICENSE
PKG_MAINTAINER:=Roland Reinl <reinlroland+github@gmail.com>
PKG_BUILD_PARALLEL:=1

STAMP_CONFIGURED_DEPENDS := $(STAGING_DIR)/usr/include/mac80211-backport/backport/autoconf.h

include $(INCLUDE_DIR)/kernel.mk
include $(INCLUDE_DIR)/package.mk

define KernelPackage/iwlwav
  SUBMENU:=Wireless Drivers
  TITLE:=MaxLinear WAV600 (Wave600) wireless driver
  DEPENDS:=@PCI_SUPPORT +kmod-mac80211 +@DRIVER_11AC_SUPPORT +@DRIVER_11AX_SUPPORT \
	@TARGET_intel_mips
  FILES:= \
	$(PKG_BUILD_DIR)/tools/mtlkroot/mtlkroot.ko \
	$(PKG_BUILD_DIR)/mtlk.ko
  AUTOLOAD:=$(call AutoProbe,mtlkroot mtlk)
endef

define KernelPackage/iwlwav/description
  Driver for the MaxLinear (formerly Intel/Lantiq) WAV600 series of
  Wi-Fi 6 PCIe chips (WAV614, WAV624), as found in the AVM FRITZ!Box
  7590 AX. The chip firmware is not part of this package.
endef

# Options of the vendor Kconfig, as backports would have set them.
# DirectConnect (IWLWAV_DC_DP_LIB_SUPPORT) is left off: the driver then
# passes packets through the regular network stack.
IWLWAV_CFLAGS := \
	-DCPTCFG_IWLWAV_MODULE=1 \
	-DCPTCFG_IWLWAV_BUS_PCI_PCIE=1 \
	-DCPTCFG_IWLWAV_GEN6_USE_LEGACY_INT=1 \
	-DCPTCFG_IWLWAV_EEPROM_SUPPORT=1 \
	-DCPTCFG_IWLWAV_USE_GENL=1 \
	-DCPTCFG_IWLWAV_RT_LOGGER_FUNCTIONS=1 \
	-DCPTCFG_IWLWAV_MAX_DLEVEL=1 \
	-DCPTCFG_IWLWAV_TXMM_HISTORY_LENGTH=0 \
	-DCPTCFG_IWLWAV_TRACER_HISTORY_LENGTH=0 \
	-DCPTCFG_IWLWAV_AVM_HE160_NSS_FIX_TO_TWO=1

# No -I$(PKG_BUILD_DIR) here, unlike mt76: the driver root and
# tools/mtlkroot each have a logmacros.h, and an include path ahead of the
# driver's own ccflags would give mtlkroot the wrong one.
NOSTDINC_FLAGS := \
	$(KERNEL_NOSTDINC_FLAGS) \
	-I$(STAGING_DIR)/usr/include/mac80211-backport/uapi \
	-I$(STAGING_DIR)/usr/include/mac80211-backport \
	-I$(STAGING_DIR)/usr/include/mac80211/uapi \
	-I$(STAGING_DIR)/usr/include/mac80211 \
	-include backport/autoconf.h \
	-include backport/backport.h \
	$(IWLWAV_CFLAGS)

define Build/Compile
	+$(KERNEL_MAKE) $(PKG_JOBS) \
		M="$(PKG_BUILD_DIR)" \
		NOSTDINC_FLAGS="$(NOSTDINC_FLAGS)" \
		CPTCFG_IWLWAV=m \
		modules
endef

$(eval $(call KernelPackage,iwlwav))
