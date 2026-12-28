$(call inherit-product, device/huawei/hws8701/full_hws8701.mk)

# Inherit some common CM stuff.
$(call inherit-product, vendor/cm/config/common_mini_phone.mk)

## Device identifier. This must come after all inclusions
PRODUCT_NAME := lineage_hws8701
PRODUCT_RELEASE_NAME := MediaPad T1 8.0
