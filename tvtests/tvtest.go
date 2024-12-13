package tvserver

import (
    "fmt"
    "android/soong/android"
    "android/soong/cc"
    "strconv"
)

func init() {
    android.RegisterModuleType("tvtest_go_defaults", tvtest_DefaultsFactory)
}

func tvtest_DefaultsFactory() (android.Module) {
    module := cc.DefaultsFactory()
    android.AddLoadHook(module, func(ctx android.LoadHookContext) {
        type props struct {
            Srcs []string
            Shared_libs []string
            Vintf_fragments []string
            Cflags []string
        }
        p := &props{}

        PlatformSdkVersion := ctx.Config().PlatformSdkVersion().String()
        IntPlatformVndkVersion,err := strconv.Atoi(PlatformSdkVersion)
        if err != nil {
            fmt.Printf("tvtest: Failed to convert sdkVersion: %v, using default version\n", err)
            IntPlatformVndkVersion = 34
        }
        fmt.Printf("tvtest: sdkVersion:%d\n", IntPlatformVndkVersion)

        if IntPlatformVndkVersion > 33 {
            p.Shared_libs = append(p.Shared_libs, "vendor.amlogic.hardware.tvserver-V1-ndk")
            p.Shared_libs = append(p.Shared_libs, "libbinder_ndk")
        } else {
            fmt.Println("tvserver use hidl")
            p.Shared_libs = append(p.Shared_libs, "vendor.amlogic.hardware.tvserver@1.0")
            p.Shared_libs = append(p.Shared_libs, "libbinder")
            p.Cflags = append(p.Cflags, "-DTVSERVER_HIDL")
        }
        ctx.AppendProperties(p)
    })

    return module
}