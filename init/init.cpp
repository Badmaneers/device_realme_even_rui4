/*
 * Copyright (C) 2025 The LineageOS Project
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include <cstring>
#include <string>

#include <android-base/properties.h>
#define _REALLY_INCLUDE_SYS__SYSTEM_PROPERTIES_H_
#include <sys/_system_properties.h>

#include "vendor_init.h"

using android::base::GetProperty;

namespace {

constexpr const char* kRoProductSources[] = {
    "",
    "odm.",
    "system.",
    "product.",
    "system_ext.",
    "vendor.",
    "vendor_dlkm.",
};

struct DeviceProps {
    const char* prjname;
    const char* device;
    const char* marketname;
    const char* fingerprint;
    const char* description;
    const char* soc;
    const char* camera;
};

constexpr DeviceProps kDevices[] = {
    {"20761", "RMX3191", "Realme C25",
     "realme/RMX3191/RMX3191:13/TP1A.220905.001/1716367279348:user/release-keys",
     "sys_mssi_64_cn_armv82-user 13 TP1A.220905.001 1716367279348 release-keys",
     "Helio G70", "48MP + 2MP + 2MP"},
    {"20762", "RMX3193", "Realme C25",
     "realme/RMX3193/RMX3193:13/SP1A.210812.016/R.14fd79f+1:user/release-keys",
     "sys_mssi_64_cn_armv82-user 13 SP1A.210812.016 R.14fd79f+1 release-keys",
     "Helio G70", "13MP + 2MP + 2MP"},
    {"2167A", "RMX3195", "Realme C25S",
     "realme/RMX3195/RMX3195:13/SP1A.210812.016/R.127b622_1:user/release-keys",
     "sys_mssi_64_cn_armv82-user 13 SP1A.210812.016 R.127b622_1 release-keys",
     "Helio G85", "48MP + 2MP + 2MP"},
    {"2167B", "RMX3195", "Realme C25S",
     "realme/RMX3195/RMX3195:13/SP1A.210812.016/R.127b622_1:user/release-keys",
     "sys_mssi_64_cn_armv82-user 13 SP1A.210812.016 R.127b622_1 release-keys",
     "Helio G85", "48MP + 2MP + 2MP"},
    {"2167C", "RMX3195", "Realme C25S",
     "realme/RMX3195/RMX3195:13/SP1A.210812.016/R.127b622_1:user/release-keys",
     "sys_mssi_64_cn_armv82-user 13 SP1A.210812.016 R.127b622_1 release-keys",
     "Helio G85", "48MP + 2MP + 2MP"},
    {"2167D", "RMX3197", "Realme C25S",
     "realme/RMX3197/RMX3197:13/SP1A.210812.016/R.13d452a-1:user/release-keys",
     "sys_mssi_64_cn_armv82-user 13 SP1A.210812.016 R.13d452a-1 release-keys",
     "Helio G85", "13MP + 2MP + 2MP"},
    {"216AF", "RMX3430", "Realme Narzo 50A",
     "realme/RMX3430/RED8AF:13/SP1A.210812.016/R.182c3f7_cf1b8:user/release-keys",
     "sys_mssi_64_cn_armv82-user 13 SP1A.210812.016 R.182c3f7_cf1b8 release-keys",
     "Helio G85", "50MP + 2MP + 2MP"},
};

void property_override(const char* prop, const char* value) {
    prop_info* pi = (prop_info*)__system_property_find(prop);
    if (pi) {
        __system_property_update(pi, value, strlen(value));
    } else {
        __system_property_add(prop, strlen(prop), value, strlen(value));
    }
}

void apply_device_props(const DeviceProps& device) {
    for (const auto* source : kRoProductSources) {
        const std::string prefix = "ro.product." + std::string(source);

        property_override((prefix + "device").c_str(), device.device);
        property_override((prefix + "model").c_str(), device.device);
        property_override((prefix + "name").c_str(), device.device);
        property_override((prefix + "marketname").c_str(), device.marketname);
    }

    property_override("ro.build.fingerprint", device.fingerprint);
    property_override("ro.build.description", device.description);
    property_override("ro.infinity.soc", device.soc);
    property_override("ro.infinity.camera", device.camera);
}

}  // namespace

void vendor_load_properties() {
    const std::string prjname = GetProperty("ro.boot.prjname", "");

    for (const auto& device : kDevices) {
        if (prjname == device.prjname) {
            apply_device_props(device);
            return;
        }
    }
}
