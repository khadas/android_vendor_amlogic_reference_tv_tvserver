#define LOG_TAG "vendor.amlogic.hardware.tvserver-service"


#include <android-base/logging.h>
#include <android/binder_manager.h>
#include <android/binder_process.h>

#include "AidlTvser.h"

using ::aidl::vendor::amlogic::hardware::tvserver::AidlTvser;

int main() {
    std::shared_ptr<AidlTvser> aidlTvser = ndk::SharedRefBase::make<AidlTvser>();
    if (!aidlTvser) {
        return EXIT_FAILURE;
    }

    ABinderProcess_setThreadPoolMaxThreadCount(4);
    ABinderProcess_startThreadPool();

    const std::string instance = std::string() + AidlTvser::descriptor + "/default";
    //const char* instance = R"(vendor.amlogic.hardware.tvserver_aidl.ITvServer/default)";
    binder_status_t status = AServiceManager_addService(aidlTvser->asBinder().get(), instance.c_str());
    if (status != STATUS_OK) {
        LOG(INFO) << "TVSERVER HAL AIDL Service started fail, status:" + std::to_string(status);
        return EXIT_FAILURE;
    }
    LOG(INFO) << "TVSERVER HAL AIDL Service is started.";
    ABinderProcess_joinThreadPool();
    return EXIT_FAILURE;

}
