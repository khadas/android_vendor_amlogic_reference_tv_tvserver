// Copyright (c) 2014 Amlogic, Inc. All rights reserved.
//
// This source code is subject to the terms and conditions defined in the
// file 'LICENSE' which is part of this source code package.
//
// Description: makefile

// *** THIS PACKAGE HAS SPECIAL LICENSING CONDITIONS.  PLEASE
//     CONSULT THE OWNERS AND opensource-licensing@google.com BEFORE
//     DEPENDING ON IT IN YOUR PROJECT. ***

package libtv

import (
    "fmt"
    "android/soong/android"
    "android/soong/cc"
    "strings"
)

func init() {
    android.RegisterModuleType("libtv_go_defaults", libtv_DefaultsFactory)
}

func libtv_DefaultsFactory() (android.Module) {
    module := cc.DefaultsFactory()
    android.AddLoadHook(module, func(ctx android.LoadHookContext) {
        type props struct {
            Shared_libs []string
            Static_libs []string
            Header_libs []string
            Cflags []string
        }
        p := &props{}

        vconfig := ctx.Config().VendorConfig("amlogic_vendorconfig")
        adtv_config := vconfig.String("adtv_config")
        fmt.Println("tvserver_DefaultsFactory ADTV config:", adtv_config)
        if (strings.Contains(adtv_config, "disable_adtv")) {
            fmt.Printf("libtv_DefaultsFactory: disable_adtv\n")
        } else {
            p.Shared_libs = append(p.Shared_libs, "libam_mw")
            p.Shared_libs = append(p.Shared_libs, "libam_adp")
            p.Shared_libs = append(p.Shared_libs, "libam_ver")
            p.Shared_libs = append(p.Shared_libs, "libamdvr")
            p.Cflags = append(p.Cflags, "-DSUPPORT_ADTV")
            p.Static_libs = append(p.Static_libs, "libzvbi_static")
            p.Header_libs = append(p.Header_libs, "libam_dvb_headers")
        }

        ctx.AppendProperties(p)
    })

    return module
}