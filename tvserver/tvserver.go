package tvserver

import (
    "fmt"
    "android/soong/android"
    "android/soong/cc"
    "strconv"
    "strings"
)

func init() {
    android.RegisterModuleType("tvserver_go_defaults", tvserver_DefaultsFactory)
    android.RegisterModuleType("tvserver_common_go_defaults", tvserver_common_DefaultsFactory)
}

func tvserver_DefaultsFactory() (android.Module) {
    module := cc.DefaultsFactory()
    android.AddLoadHook(module, func(ctx android.LoadHookContext) {
        type props struct {
            Srcs []string
            Shared_libs []string
            Static_libs []string
            Header_libs []string
            Vintf_fragments []string
            Cflags []string
            Include_dirs []string
        }
        p := &props{}

        PlatformSdkVersion := ctx.Config().PlatformSdkVersion().String()
        IntPlatformVndkVersion,err := strconv.Atoi(PlatformSdkVersion)
        if err != nil {
            fmt.Printf("tvserver: Failed to convert sdkVersion: %v, using default version\n", err)
            IntPlatformVndkVersion = 34
        }
        fmt.Printf("tvserver: sdkVersion:%d\n", IntPlatformVndkVersion)

        if IntPlatformVndkVersion > 33 {
            fmt.Println("tvserver use aidl")
            p.Srcs = append(p.Srcs, "aidl/AidlService.cpp")
            p.Srcs = append(p.Srcs, "aidl/AidlTvser.cpp")
            p.Shared_libs = append(p.Shared_libs, "vendor.amlogic.hardware.tvserver-V1-ndk")
            p.Shared_libs = append(p.Shared_libs, "libbinder_ndk")
            p.Vintf_fragments = append(p.Vintf_fragments, "manifest_tv_aidl.xml")
        } else {
            fmt.Println("tvserver use hidl")
            p.Srcs = append(p.Srcs, "hidl/main_tvserver.cpp")
            p.Srcs = append(p.Srcs, "hidl/DroidTvServer.cpp")
            p.Shared_libs = append(p.Shared_libs, "vendor.amlogic.hardware.tvserver@1.0")
            p.Shared_libs = append(p.Shared_libs, "libbinder")
            p.Vintf_fragments = append(p.Vintf_fragments, "manifest_tv.xml")
            p.Cflags = append(p.Cflags, "-DTVSERVER_HIDL")
        }

        vconfig := ctx.Config().VendorConfig("amlogic_vendorconfig")
        adtv_config := vconfig.String("adtv_config")
        fmt.Println("tvserver_DefaultsFactory ADTV config:", adtv_config)
        if (strings.Contains(adtv_config, "disable_adtv")) {
            fmt.Printf("tvserver_DefaultsFactory: disable_adtv\n")
        } else {
            p.Shared_libs = append(p.Shared_libs, "libam_mw")
            p.Shared_libs = append(p.Shared_libs, "libam_adp")
            p.Shared_libs = append(p.Shared_libs, "libam_ver")
            p.Shared_libs = append(p.Shared_libs, "libicuuc_vendor")
            p.Shared_libs = append(p.Shared_libs, "libamdvr")
            p.Include_dirs = append(p.Include_dirs, "vendor/amlogic/reference/libdvr/include")
            p.Cflags = append(p.Cflags, "-DSUPPORT_ADTV")
            p.Static_libs = append(p.Static_libs, "libzvbi_static")
            p.Header_libs = append(p.Header_libs, "libam_dvb_headers")
        }

        ctx.AppendProperties(p)
    })

    return module
}

func tvserver_common_DefaultsFactory() (android.Module) {
    module := cc.DefaultsFactory()
    android.AddLoadHook(module, func(ctx android.LoadHookContext) {
        type props struct {
            Srcs []string
            Shared_libs []string
            Static_libs []string
            Header_libs []string
            Vintf_fragments []string
            Cflags []string
            Include_dirs  []string
        }
        p := &props{}

        PlatformSdkVersion := ctx.Config().PlatformSdkVersion().String()
        IntPlatformVndkVersion,err := strconv.Atoi(PlatformSdkVersion)
        if err != nil {
            fmt.Printf("tvserver: Failed to convert sdkVersion: %v, using default version\n", err)
            IntPlatformVndkVersion = 34
        }
        fmt.Printf("tvserver: sdkVersion:%d\n", IntPlatformVndkVersion)

        if IntPlatformVndkVersion > 34 {
            fmt.Println("tvserver: systemcontrol use aidl")
            p.Shared_libs = append(p.Shared_libs, "vendor.amlogic.hardware.systemcontrol-V1-ndk")
            p.Shared_libs = append(p.Shared_libs, "libpqctrl")
            p.Shared_libs = append(p.Shared_libs, "libdroidpqclient")
            p.Shared_libs = append(p.Shared_libs, "vendor.amlogic.hardware.pqserver-V1-ndk")
            p.Cflags = append(p.Cflags, "-DSYSTEMCONTROL_AIDL")
        } else {
            p.Shared_libs = append(p.Shared_libs, "libpqcontrol")
            p.Include_dirs = append(p.Include_dirs, "vendor/amlogic/common/frameworks/services")
        }

        vconfig := ctx.Config().VendorConfig("amlogic_vendorconfig")
        adtv_config := vconfig.String("adtv_config")
        fmt.Println("tvserver_common_DefaultsFactory ADTV config:", adtv_config)
        if (strings.Contains(adtv_config, "disable_adtv")) {
            fmt.Printf("tvserver_common_DefaultsFactory: disable_adtv\n")
        } else {
            p.Shared_libs = append(p.Shared_libs, "libam_mw")
            p.Shared_libs = append(p.Shared_libs, "libam_adp")
            p.Shared_libs = append(p.Shared_libs, "libam_ver")
            p.Shared_libs = append(p.Shared_libs, "libicuuc_vendor")
            p.Shared_libs = append(p.Shared_libs, "libamdvr")
            p.Include_dirs = append(p.Include_dirs, "vendor/amlogic/reference/libdvr/include")
            p.Cflags = append(p.Cflags, "-DSUPPORT_ADTV")
            p.Static_libs = append(p.Static_libs, "libzvbi_static")
            p.Header_libs = append(p.Header_libs, "libam_dvb_headers")
        }

        ctx.AppendProperties(p)
    })

    return module
}