#
# MaxLinear (Intel/Lantiq) VRX618/VRX619 DSL drivers
#
# The source is taken from AVM's GPL release 08.55 for the FRITZ!Box 7590 AX
# and ported to current kernels. It is kept in its own repository, released
# with tags v<date>; the tag avm-08.55 there is the code as AVM released it.
#

include $(TOPDIR)/rules.mk

PKG_NAME:=vrx619-dsl
PKG_VERSION:=2026.12.21.1
PKG_RELEASE:=1

PKG_SOURCE:=$(PKG_NAME)-$(PKG_VERSION).tar.gz
PKG_SOURCE_URL:=https://codeload.github.com/RolandoMagico/vrx619-dsl/tar.gz/v$(PKG_VERSION)?
PKG_HASH:=a75eb69595afcd618351d79d132af3cf7a83155050957bc63c4dbbb6ad50c608

PKG_LICENSE:=GPL-2.0-only OR BSD-2-Clause
PKG_LICENSE_FILES:=dsl_gfast_drv_pmi/LICENSE
PKG_MAINTAINER:=Roland Reinl <reinlroland+github@gmail.com>
PKG_BUILD_PARALLEL:=1

include $(INCLUDE_DIR)/kernel.mk
include $(INCLUDE_DIR)/package.mk

define KernelPackage/vrx619-dsl
  SUBMENU:=Network Devices
  TITLE:=MaxLinear VRX618/VRX619 DSL drivers
  DEPENDS:=@PCI_SUPPORT @TARGET_intel_mips +kmod-ltq-ifxos
  FILES:= \
	$(PKG_BUILD_DIR)/dsl_gfast_drv_vrx618_ep.ko \
	$(PKG_BUILD_DIR)/dsl_gfast_drv_pmi.ko \
	$(PKG_BUILD_DIR)/dsl_gfast_drv_dp.ko
endef

define KernelPackage/vrx619-dsl/description
  PCIe endpoint, PHY management interface and datapath (PTM only) drivers
  for the MaxLinear (formerly Intel/Lantiq) VRX618 and VRX619 DSL chips, as
  found in the AVM FRITZ!Box 7590 AX. The chip firmware is not part of this
  package. The modules are not loaded automatically.
endef

define Build/Compile
	+$(KERNEL_MAKE) $(PKG_JOBS) \
		M="$(PKG_BUILD_DIR)" \
		IFXOS_INCLUDE="$(STAGING_DIR)/usr/include/ifxos" \
		modules
endef

$(eval $(call KernelPackage,vrx619-dsl))
