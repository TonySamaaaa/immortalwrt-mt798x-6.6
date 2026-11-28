#
# Copyright (C) 2008-2014 The LuCI Team <luci@lists.subsignal.org>
#
# This is free software, licensed under the Apache License, Version 2.0 .
#

include $(TOPDIR)/rules.mk

LUCI_TITLE:=LuCI support for Fan Controller
LUCI_DEPENDS:=+luci +fancontrol
LUCI_PKGARCH:=all

PKG_NAME:=luci-app-fancontrol
PKG_VERSION:=1.0
PKG_RELEASE:=1

-include $(TOPDIR)/.config

FANCONTROL_INVERTED_PROFILES:=DEVICE_bananapi_bpi-r3 DEVICE_bananapi_bpi-r3-mini
FANCONTROL_TARGET_PROFILE:=$(call qstrip,$(CONFIG_TARGET_PROFILE))
ifneq ($(filter $(FANCONTROL_INVERTED_PROFILES),$(FANCONTROL_TARGET_PROFILE)),)
  PATCH_DIR:=$(CURDIR)/patches
else
  PATCH_DIR:=$(CURDIR)/.patches-disabled
endif

include $(TOPDIR)/feeds/luci/luci.mk
# call BuildPackage - OpenWrt buildroot signature