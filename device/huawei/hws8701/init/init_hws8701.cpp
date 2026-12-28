#include <stdlib.h>
#include <string.h>
#define _REALLY_INCLUDE_SYS__SYSTEM_PROPERTIES_H_
#include <sys/_system_properties.h>
#include "vendor_init.h"
#include "property_service.h"

void property_override(char const prop[], char const value[])
{
    prop_info *pi;

    pi = (prop_info*) __system_property_find(prop);
    if (pi)
        __system_property_update(pi, value, strlen(value));
    else
        __system_property_add(prop, strlen(prop), value, strlen(value));
}

void vendor_load_properties()
{
    property_override("ro.product.model", "MediaPad T1 8.0");
    property_override("ro.product.brand", "Huawei");
    property_override("ro.product.manufacturer", "HUAWEI");
    property_override("ro.product.device", "hws8701");
    property_override("ro.build.product", "hws8701");
}
