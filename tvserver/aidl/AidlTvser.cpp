#define LOG_TAG "tvserver"
#define LOG_TV_TAG "AIDLServer"

#include <inttypes.h>
#include <string>
#include <binder/Parcel.h>
#include <cutils/properties.h>

#include "CTvLog.h"
#include "AidlTvser.h"

//using namespace aidl::vendor::amlogic::hardware::tvserver;

namespace aidl {
namespace vendor {
namespace amlogic{
namespace hardware {
namespace tvserver {

using ::ndk::ScopedAIBinder_DeathRecipient;
using ::ndk::SpAIBinder;

static std::shared_ptr<AidlTvser> mTvServerAidlClient = nullptr;

AidlTvser::AidlTvser()    {
    mTvServiceIntf = new DroidTvServiceIntf();
    mTvServiceIntf->setListener(this);
}

AidlTvser::~AidlTvser() {
    delete mTvServiceIntf;
}

void AidlTvser::onEvent(const TvHidlParcel &hidlParcel) {
    AutoMutex _l(mLock);
    int clientSize = mClients.size();

    LOGI("onEvent event:%d, client size:%d", hidlParcel.msgType, clientSize);
    for (auto it = mClients.begin(); it != mClients.end();) {
        if (it->second == nullptr) {
            it = mClients.erase(it);
            continue;
        }
        auto ret = (it->second)->notifyCallback(hidlParcel);
        if (!ret.isOk() /*&& ret.isDeadObject()*/) {
            it = mClients.erase(it);
        } else {
            ++it;
        }
    }
}

::ndk::ScopedAStatus AidlTvser::lock() {
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::unlock() {
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::disconnect() {
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::processCmd(int32_t in_type __unused, int32_t in_size __unused, int32_t* _aidl_return) {
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::startTv(int32_t* _aidl_return) {
    *_aidl_return = mTvServiceIntf->startTv();
    return ::ndk::ScopedAStatus::ok();

}

::ndk::ScopedAStatus AidlTvser::stopTv(int32_t* _aidl_return) {
    *_aidl_return = mTvServiceIntf->stopTv();
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus  AidlTvser::setTunnelId(int32_t in_tunnelId, int32_t* _aidl_return) {
    *_aidl_return = mTvServiceIntf->setTunnelId(in_tunnelId);
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::switchInputSrc(int32_t in_inputSrc, int32_t* _aidl_return) {
    *_aidl_return = mTvServiceIntf->switchInputSrc(in_inputSrc);
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus  AidlTvser::getInputSrcConnectStatus(int32_t in_inputSrc, int32_t* _aidl_return) {
    *_aidl_return = mTvServiceIntf->getInputSrcConnectStatus(in_inputSrc);
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus  AidlTvser::getCurrentInputSrc(int32_t* _aidl_return) {
    *_aidl_return = mTvServiceIntf->getCurrentInputSrc();
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus  AidlTvser::getHdmiAvHotplugStatus(int32_t* _aidl_return) {
    *_aidl_return = mTvServiceIntf->getHdmiAvHotplugStatus();
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus  AidlTvser::getSupportInputDevices(std::string* _aidl_return) {
    *_aidl_return = mTvServiceIntf->getSupportInputDevices();
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus  AidlTvser::getCurSignalInfo(SignalInfo* _aidl_return) {
    SignalInfo info;
    mTvServiceIntf->getCurSignalInfo(info.fmt, info.transFmt, info.status, info.frameRate);
    *_aidl_return = info;
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus  AidlTvser::setMiscCfg(const std::string& in_key, const std::string& in_val, int32_t* _aidl_return) {
    *_aidl_return = mTvServiceIntf->setMiscCfg(in_key, in_val);
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus  AidlTvser::getMiscCfg(const std::string& in_key, const std::string& in_def, std::string* _aidl_return) {
    std::string cfg = mTvServiceIntf->getMiscCfg(in_key, in_def);
    LOGI("%s, key:%s def:%s, cfg:%s", __FUNCTION__, in_key.c_str(), in_def.c_str(), cfg.c_str());
    *_aidl_return = cfg;
    return ::ndk::ScopedAStatus::ok(); Void();
}

::ndk::ScopedAStatus  AidlTvser::getHdmiPorts(int32_t in_inputSrc, int32_t* _aidl_return) {
    *_aidl_return = mTvServiceIntf->getHdmiPorts(in_inputSrc);
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus  AidlTvser::isDviSignal(int32_t* _aidl_return) {
     *_aidl_return = mTvServiceIntf->isDviSignal();
     return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus  AidlTvser::isVgaTimingInHdmi(int32_t* _aidl_return) {
    *_aidl_return = mTvServiceIntf->isVgaTimingInHdmi();
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus  AidlTvser::loadEdidData(int32_t in_isNeedBlackScreen, int32_t in_isDolbyVisionEnable, int32_t* _aidl_return) {
    *_aidl_return = mTvServiceIntf->loadEdidData(in_isNeedBlackScreen, in_isDolbyVisionEnable);
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::updateEdidData(int32_t in_inputSrc, const std::string& in_edidData, int32_t* _aidl_return) {
    *_aidl_return = mTvServiceIntf->updateEdidData(in_inputSrc, in_edidData);
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus  AidlTvser::setHdmiEdidVersion(int32_t in_port_id, int32_t in_ver, int32_t* _aidl_return) {
    *_aidl_return = mTvServiceIntf->setHdmiEdidVersion(in_port_id, in_ver);
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus  AidlTvser::getHdmiEdidVersion(int32_t in_port_id, int32_t* _aidl_return) {
    *_aidl_return = mTvServiceIntf->getHdmiEdidVersion(in_port_id);
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus  AidlTvser::saveHdmiEdidVersion(int32_t in_port_id, int32_t in_ver, int32_t* _aidl_return) {
    *_aidl_return = mTvServiceIntf->saveHdmiEdidVersion(in_port_id, in_ver);
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus  AidlTvser::setHdmiColorRangeMode(int32_t in_range_mode, int32_t* _aidl_return) {
    *_aidl_return = mTvServiceIntf->setHdmiColorRangeMode(in_range_mode);
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus  AidlTvser::getHdmiColorRangeMode(int32_t* _aidl_return) {
    *_aidl_return = mTvServiceIntf->getHdmiColorRangeMode();
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus  AidlTvser::getHdmiFormatInfo(FormatInfo* _aidl_return) {
    FormatInfo info;
    mTvServiceIntf->getHdmiFormatInfo(info.width, info.height, info.fps);
    info.interlace = 0;
    *_aidl_return = info;
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus  AidlTvser::handleGPIO(const std::string& in_key, int32_t in_is_out, int32_t in_edge, int32_t* _aidl_return) {
    *_aidl_return = mTvServiceIntf->handleGPIO(in_key, in_is_out, in_edge);
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus  AidlTvser::setSourceInput(int32_t in_inputSrc, int32_t* _aidl_return) {
    *_aidl_return = mTvServiceIntf->setSourceInput(in_inputSrc);
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus  AidlTvser::setSourceInputExt(int32_t in_inputSrc, int32_t in_vInputSrc, int32_t* _aidl_return) {
    *_aidl_return = mTvServiceIntf->setSourceInput(in_inputSrc, in_vInputSrc);
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus  AidlTvser::setBlackoutEnable(int32_t in_status, int32_t in_is_save, int32_t* _aidl_return) {
    *_aidl_return = mTvServiceIntf->setBlackoutEnable(in_status, in_is_save);
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::getBlackoutEnable(int32_t* _aidl_return) {
     *_aidl_return = mTvServiceIntf->getBlackoutEnable();
     return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::setScreenColorForSignalChange(int32_t in_screenColor, int32_t in_is_save, int32_t* _aidl_return) {
*_aidl_return = mTvServiceIntf->setScreenColorForSignalChange(in_screenColor, in_is_save);
return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::getScreenColorForSignalChange(int32_t* _aidl_return) {
     *_aidl_return = mTvServiceIntf->getScreenColorForSignalChange();
     return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::getATVMinMaxFreq(ATVMinMaxFreqParcel* _aidl_return) {
    int32_t scanMinFreq = 0;
    int32_t scanMaxFreq = 0;
    int32_t ret = mTvServiceIntf->getATVMinMaxFreq(scanMinFreq, scanMaxFreq);
    _aidl_return->scanMinFreq = scanMinFreq;
    _aidl_return->scanMaxFreq = scanMaxFreq;
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::setAmAudioPreMute(int32_t in_mute, int32_t* _aidl_return) {
     *_aidl_return = mTvServiceIntf->setAmAudioPreMute(in_mute);
     return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::setDvbTextCoding(const std::string& in_coding, int32_t* _aidl_return) {
    *_aidl_return = mTvServiceIntf->setDvbTextCoding(in_coding);
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::operateDeviceForScan(int32_t in_type, int32_t* _aidl_return) {
     *_aidl_return = mTvServiceIntf->operateDeviceForScan(in_type);
     return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::atvAutoScan(int32_t in_videoStd, int32_t in_audioStd, int32_t in_searchType,
int32_t in_procMode, int32_t* _aidl_return) {
    *_aidl_return = mTvServiceIntf->atvAutoScan(in_videoStd, in_audioStd, in_searchType, in_procMode);
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::atvManualScan(int32_t in_startFreq, int32_t in_endFreq, int32_t in_videoStd,
int32_t in_audioStd, int32_t* _aidl_return) {
    *_aidl_return = mTvServiceIntf->atvManualScan(in_startFreq, in_endFreq, in_videoStd, in_audioStd);
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::Scan(const std::string& in_feparas, const std::string& in_scanparas, int32_t* _aidl_return) {
     *_aidl_return = mTvServiceIntf->Scan(in_feparas, in_scanparas);
     return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::dtvScan(int32_t in_mode, int32_t in_scan_mode, int32_t in_beginFreq, int32_t in_endFreq,
int32_t in_para1, int32_t in_para2, int32_t* _aidl_return) {
    *_aidl_return = mTvServiceIntf->dtvScan(in_mode, in_scan_mode, in_beginFreq, in_endFreq, in_para1, in_para2);
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::pauseScan(int32_t* _aidl_return) {
     *_aidl_return = mTvServiceIntf->pauseScan();
     return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::resumeScan(int32_t* _aidl_return) {
    *_aidl_return = mTvServiceIntf->resumeScan();
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::dtvStopScan(int32_t* _aidl_return) {
    *_aidl_return = mTvServiceIntf->dtvStopScan();
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::dtvGetSignalStrength(int32_t* _aidl_return) {
    *_aidl_return = mTvServiceIntf->dtvGetSignalStrength();
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::dtvGetSignalSNR(int32_t* _aidl_return) {
    *_aidl_return = mTvServiceIntf->dtvGetSignalSNR();
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::tvSetFrontEnd(const std::string& in_feparas, int32_t in_force, int32_t* _aidl_return) {
    *_aidl_return = mTvServiceIntf->tvSetFrontEnd(in_feparas, in_force);
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::tvSetFrontendParms(int32_t in_feType, int32_t in_freq, int32_t in_vStd, int32_t in_aStd,
int32_t in_vfmt, int32_t in_soundsys, int32_t in_p1, int32_t in_p2, int32_t* _aidl_return) {
    *_aidl_return = mTvServiceIntf->tvSetFrontendParms(in_feType, in_freq, in_vStd, in_aStd, in_vfmt, in_soundsys, in_p1, in_p2);
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::sendPlayCmd(int32_t in_cmd, const std::string& in_id, const std::string& in_param, int32_t* _aidl_return) {
    *_aidl_return = mTvServiceIntf->sendPlayCmd(in_cmd, in_id, in_param);
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::getCurrentSourceInput(int32_t* _aidl_return) {
     *_aidl_return = mTvServiceIntf->getCurrentSourceInput();
     return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::getCurrentVirtualSourceInput(int32_t* _aidl_return) {
     *_aidl_return = mTvServiceIntf->getCurrentVirtualSourceInput();
     return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::dtvSetAudioChannelMod(int32_t in_audioChannelIdx, int32_t* _aidl_return) {
    *_aidl_return = mTvServiceIntf->dtvSetAudioChannelMod(in_audioChannelIdx);
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::dtvGetVideoFormatInfo(FormatInfo* _aidl_return) {
    FormatInfo info;
    mTvServiceIntf->dtvGetVideoFormatInfo(info.width, info.height, info.fps, info.interlace);
    *_aidl_return = info;
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::dtvGetScanFreqListMode(int32_t in_mode, std::vector<FreqList>* _aidl_return) {
    std::vector<FreqList> freqlist;
    mTvServiceIntf->dtvGetScanFreqListMode(in_mode, freqlist);
    *_aidl_return = freqlist;
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::atvdtvGetScanStatus(int32_t* _aidl_return) {
    *_aidl_return = mTvServiceIntf->atvdtvGetScanStatus();
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::SSMInitDevice(int32_t* _aidl_return) {
    *_aidl_return = mTvServiceIntf->SSMInitDevice();
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::FactoryCleanAllTableForProgram(int32_t* _aidl_return) {
     *_aidl_return = mTvServiceIntf->FactoryCleanAllTableForProgram();
     return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::getTvSupportCountries(std::string* _aidl_return) {
    *_aidl_return = mTvServiceIntf->getTvSupportCountries();
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::getTvDefaultCountry(std::string* _aidl_return) {
    *_aidl_return = mTvServiceIntf->getTvDefaultCountry();
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::getTvCountryName(const std::string& in_country_code, std::string* _aidl_return) {
    *_aidl_return = mTvServiceIntf->getTvCountryName(in_country_code);
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::getTvSearchMode(const std::string& in_country_code, std::string* _aidl_return) {
    *_aidl_return = mTvServiceIntf->getTvSearchMode(in_country_code);
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::getTvDtvSupport(const std::string& in_country_code, bool* _aidl_return) {
     *_aidl_return = mTvServiceIntf->getTvDtvSupport(in_country_code);
     return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::getTvDtvSystem(const std::string& in_country_code, std::string* _aidl_return) {
    *_aidl_return = mTvServiceIntf->getTvDtvSystem(in_country_code);
    return ::ndk::ScopedAStatus::ok(); Void();
}

::ndk::ScopedAStatus AidlTvser::getTvAtvSupport(const std::string& in_country_code, bool* _aidl_return) {
    *_aidl_return = mTvServiceIntf->getTvAtvSupport(in_country_code);
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::getTvAtvColorSystem(const std::string& in_country_code, std::string* _aidl_return) {
    *_aidl_return = mTvServiceIntf->getTvAtvColorSystem(in_country_code);
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::getTvAtvSoundSystem(const std::string& in_country_code, std::string* _aidl_return) {
    *_aidl_return = mTvServiceIntf->getTvAtvSoundSystem(in_country_code);
    return ::ndk::ScopedAStatus::ok(); Void();
}

::ndk::ScopedAStatus AidlTvser::getTvAtvMinMaxFreq(const std::string& in_country_code, std::string* _aidl_return) {
    *_aidl_return = mTvServiceIntf->getTvAtvMinMaxFreq(in_country_code);
    return ::ndk::ScopedAStatus::ok(); Void();
}

::ndk::ScopedAStatus AidlTvser::getTvAtvStepScan(const std::string& in_country_code, bool* _aidl_return) {
     *_aidl_return = mTvServiceIntf->getTvAtvStepScan(in_country_code);
     return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::setTvCountry(const std::string& in_country) {
     mTvServiceIntf->setTvCountry(in_country);
    return ::ndk::ScopedAStatus::ok(); Void();
}

::ndk::ScopedAStatus AidlTvser::setCurrentLanguage(const std::string& in_lang) {
    mTvServiceIntf->setCurrentLanguage(in_lang);
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::setAudioOutmode(int32_t in_mode, int32_t* _aidl_return) {
     *_aidl_return = mTvServiceIntf->setAudioOutmode(in_mode);
     return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::getAudioOutmode(int32_t* _aidl_return) {
    *_aidl_return = mTvServiceIntf->getAudioOutmode();
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::getAudioStreamOutmode(int32_t* _aidl_return) {
    *_aidl_return = mTvServiceIntf->getAudioStreamOutmode();
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::getAtvAutoScanMode(int32_t* _aidl_return) {
    *_aidl_return = mTvServiceIntf->getAtvAutoScanMode();
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::vdinUpdateForPQ(int32_t in_gameStatus, int32_t in_pcStatus, int32_t in_autoSwitchFlag, int32_t* _aidl_return) {
    *_aidl_return = mTvServiceIntf->vdinUpdateForPQ(in_gameStatus, in_pcStatus, in_autoSwitchFlag);
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::Tv_SetDLGEnable(int32_t in_isEnable, int32_t* _aidl_return) {
    int ret = -1;
    if ( in_isEnable != 0 ) {
        ret = mTvServiceIntf->Tv_SetDLGEnable(true);
    } else {
        ret = mTvServiceIntf->Tv_SetDLGEnable(false);
    }
    *_aidl_return = ret;
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::isSupportDLG(int32_t* _aidl_return) {
     *_aidl_return = mTvServiceIntf->isSupportDLG();
     return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::Tv_GetDLGEnable(int32_t* _aidl_return) {
    *_aidl_return = mTvServiceIntf->Tv_GetDLGEnable();
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::SetVRREnable(int32_t in_isEnable, int32_t* _aidl_return) {
    int ret = -1;
    if (in_isEnable != 0) {
        ret = mTvServiceIntf->SetVRREnable(true);
    } else {
        ret = mTvServiceIntf->SetVRREnable(false);
    }
    *_aidl_return = ret;
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::GetVRRMode(int32_t* _aidl_return) {
    *_aidl_return = mTvServiceIntf->GetVRRMode();
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::GetVRREnable(int32_t* _aidl_return) {
    *_aidl_return = mTvServiceIntf->GetVRREnable();
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::GetAllmInfo(int32_t* _aidl_return) {
    *_aidl_return = mTvServiceIntf->GetAllmInfo();
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::DtvSetAudioAD(int32_t in_enable, int32_t in_audio_pid, int32_t in_audio_format, int32_t* _aidl_return) {
     *_aidl_return = mTvServiceIntf->DtvSetAudioAD(in_enable, in_audio_pid, in_audio_format);
     return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::DtvSwitchAudioTrack(int32_t in_prog_id, int32_t in_audio_track_id, int32_t* _aidl_return) {
    *_aidl_return = mTvServiceIntf->DtvSwitchAudioTrack(in_prog_id, in_audio_track_id);
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::DtvSwitchAudioTrack3(int32_t in_audio_pid, int32_t in_audio_format, int32_t in_audio_param, int32_t* _aidl_return) {
    *_aidl_return = mTvServiceIntf->DtvSwitchAudioTrack(in_audio_pid, in_audio_format,in_audio_param);
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::setWssStatus(int32_t in_status, int32_t* _aidl_return) {
    *_aidl_return = mTvServiceIntf->setWssStatus(in_status);
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::sendRecordingCmd(int32_t in_cmd, const std::string& in_id, const std::string& in_param, int32_t* _aidl_return) {
   *_aidl_return = mTvServiceIntf->sendRecordingCmd(in_cmd, in_id, in_param);
   return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::searchRrtInfo(int32_t in_rating_region_id, int32_t in_dimension_id, int32_t in_value_id,
int32_t in_program_id, RRTSearchInfo* _aidl_return) {
    RRTSearchInfo info;
    rrt_select_info_t tempInfo = mTvServiceIntf->searchRrtInfo(in_rating_region_id, in_dimension_id, in_value_id, in_program_id);
    info.RatingRegionName = tempInfo.rating_region_name;
    info.DimensionsName = tempInfo.dimensions_name;
    info.RatingValueText = tempInfo.rating_value_text;
    info.status = tempInfo.status;
    *_aidl_return = info;
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::updateRRT(int32_t in_freq, int32_t in_modulation, int32_t in_mode, int32_t* _aidl_return) {
    *_aidl_return = mTvServiceIntf->updateRRT(in_freq, in_modulation, in_mode);
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::updateEAS(int32_t in_freq, int32_t in_modulation, int32_t in_mode, int32_t* _aidl_return) {
    *_aidl_return = mTvServiceIntf->updateEAS(in_freq, in_modulation, in_mode);
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::setDeviceIdForCec(int32_t in_DeviceId, int32_t* _aidl_return) {
    *_aidl_return = mTvServiceIntf->setDeviceIdForCec(in_DeviceId);
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::getTvRunStatus(int32_t* _aidl_return) {
     *_aidl_return = mTvServiceIntf->getTvRunStatus();
     return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::getTvAction(int32_t* _aidl_return) {
    *_aidl_return = mTvServiceIntf->getTvAction();
    return ::ndk::ScopedAStatus::ok();
}


::ndk::ScopedAStatus AidlTvser::setLcdEnable(int32_t in_enable, int32_t* _aidl_return) {
    *_aidl_return = mTvServiceIntf->setLcdEnable(in_enable);
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::readMacAddress(std::array<int32_t, 6>* _aidl_return)  {
    unsigned char value[6] = {0};
    std::array<int32_t, 6> result;
    int i = 0;
    int ret = mTvServiceIntf->readMacAddress(value);
    if (ret >= 0) {
        for (i=0;i<6;i++) {
            result[i] = value[i];
        }

    } else {
        for (i=0;i<6;i++) {
            result[i] = 0;
        }
        *_aidl_return = result;
    }

    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::saveMacAddress(const std::array<int32_t, 6>& in_data_buf, int32_t* _aidl_return) {
    unsigned char tempBuf[6] = {0};
    int i = 0;
    for (i=0;i<6;i++) {
        tempBuf[i] = in_data_buf[i];
    }
    *_aidl_return = mTvServiceIntf->saveMacAddress(tempBuf);
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::getIwattRegs(int32_t* _aidl_return) {
    *_aidl_return = mTvServiceIntf->getIwattRegs();
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::setSameSourceEnable(int32_t in_isEnable, int32_t* _aidl_return) {
    int ret = -1;
    if (in_isEnable != 0) {
        ret = mTvServiceIntf->setSameSourceEnable(true);
    } else {
        ret = mTvServiceIntf->setSameSourceEnable(false);
    }
    *_aidl_return = ret;
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::setPreviewWindow(int32_t in_x1, int32_t in_y1, int32_t in_x2, int32_t in_y2, int32_t* _aidl_return) {
    *_aidl_return = mTvServiceIntf->setPreviewWindow(in_x1, in_y1, in_x2, in_y2);
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::setPreviewWindowMode(int32_t in_enable, int32_t* _aidl_return) {
    *_aidl_return = mTvServiceIntf->setPreviewWindowMode(in_enable == 1 ? true : false);
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::getBasicVdecStatusInfo(int32_t in_vdecId, BasicVdecState* _aidl_return) {
    BasicVdecState info;
    mTvServiceIntf->getBasicVdecStatusInfo(in_vdecId, info.decode_time_cost, info.frame_width, info.frame_height,
info.frame_rate, info.error_count, info.frame_count, info.error_frame_count, info.drop_frame_count, info.double_write_mode);
    *_aidl_return = info;
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::StartTvInPIP (int32_t in_source_input, int32_t* _aidl_return) {
    *_aidl_return = mTvServiceIntf->StartTvInPIP(in_source_input);
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::StopTvInPIP (int32_t* _aidl_return) {
    *_aidl_return = mTvServiceIntf->StopTvInPIP();
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::IsSupportPIP(int32_t* _aidl_return) {
    *_aidl_return = mTvServiceIntf->IsSupportPIP();
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::request(const std::string& in_resource, const std::string& in_paras, std::string* _aidl_return) {
    std::string ret = mTvServiceIntf->request(in_resource, in_paras);
    LOGI("%s, cmd:%s params:%s, ret:%s", __FUNCTION__, in_resource.c_str(), in_paras.c_str(), ret.c_str());
    * _aidl_return = ret;
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus AidlTvser::setCallback(const std::shared_ptr<ITvServerCallback>& in_callback, ConnectType in_type) {
    AutoMutex _l(mLock);
    if ((int)in_type > (int)ConnectType::TYPE_TOTAL - 1) {
        LOGE("%s don't support type:%d", __FUNCTION__, (int)in_type);
        return ::ndk::ScopedAStatus::ok();
    }

    if (in_callback != nullptr) {
        int pid = (int)AIBinder_getCallingPid();
        mClients[pid] = in_callback;
        mDeathRecipient = ScopedAIBinder_DeathRecipient(AIBinder_DeathRecipient_new(&AidlTvser::onBinderDied));
        binder_status_t status =
            mLinkUnlinkToDeath->linkToDeath(in_callback->asBinder().get(), mDeathRecipient.get(), this);
        if (status != STATUS_OK ) {
            LOGW("%s: Couldn't link death recipient for type: %s, pid: %d", __FUNCTION__,
getConnectTypeStr(in_type), pid);
        }
        LOGI("%s client type:%s, client size:%d, pid: %d", __FUNCTION__, getConnectTypeStr(in_type),
(int)mClients.size(), pid);
    } else {
        LOGE("%s callback is null!", __FUNCTION__);
        return ::ndk::ScopedAStatus::ok();
    }

    if (!mListenerStarted) {
        mTvServiceIntf->startListener();
        mListenerStarted= true;
    }
    return ::ndk::ScopedAStatus::ok();
}

const char* AidlTvser::getConnectTypeStr(ConnectType type) {
    switch (type) {
        case ConnectType::TYPE_HAL:
            return "HAL";
        case ConnectType::TYPE_EXTEND:
            return "EXTEND";
        default:
            return "unknown type";
    }
}

binder_status_t AidlTvser::LinkUnlinkToDeath::linkToDeath(
    AIBinder* binder, AIBinder_DeathRecipient* recipient, void* cookie) {
 return AIBinder_linkToDeath(binder, recipient, cookie);
}

binder_status_t AidlTvser::LinkUnlinkToDeath::unlinkToDeath(
    AIBinder* binder, AIBinder_DeathRecipient* recipient, void* cookie) {
return AIBinder_unlinkToDeath(binder, recipient, cookie);
}

void AidlTvser::onBinderDied(void* cookie) {
    if (cookie == nullptr) {
        LOGI("%s, cookie is null", __FUNCTION__);
        return;
    }
    AidlTvser* aidlTvser = static_cast<AidlTvser*>(cookie);
    aidlTvser -> handleClientDeath();

}

void AidlTvser::handleClientDeath() {
    AutoMutex _l(mLock);
    for (auto it = mClients.begin(); it != mClients.end();) {
        if (!AIBinder_isAlive(it->second->asBinder().get())) {
           LOGI("%s, client:%d dead", __FUNCTION__,(int)it->first);
           it = mClients.erase(it);
        } else {
            ++it;
        }
    }
    LOGI("%s, client size:%d", __FUNCTION__,(int)mClients.size());
}

}
}
}
}
}

