#pragma once

#include <android/binder_auto_utils.h>
#include <android/binder_manager.h>
#include <android/binder_process.h>
#include <android/binder_status.h>
#include <android/binder_parcel.h>

#include <aidl/vendor/amlogic/hardware/tvserver/BnTvServer.h>
#include "DroidTvServiceIntf.h"

//using namespace aidl::vendor::amlogic::hardware::tvserver;

namespace aidl {
namespace vendor {
namespace amlogic{
namespace hardware {
namespace tvserver {

class AidlTvser : public BnTvServer, public TvServiceNotify {

public:
    AidlTvser();
    virtual ~AidlTvser();

    ::ndk::ScopedAStatus DtvSetAudioAD(int32_t in_enable, int32_t in_audio_pid, int32_t in_audio_format, int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus DtvSwitchAudioTrack(int32_t in_prog_id, int32_t in_audio_track_id, int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus DtvSwitchAudioTrack3(int32_t in_audio_pid, int32_t in_audio_format, int32_t in_audio_param, int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus FactoryCleanAllTableForProgram(int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus GetAllmInfo(int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus GetVRREnable(int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus GetVRRMode(int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus IsSupportPIP(int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus SSMInitDevice(int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus Scan(const std::string& in_feparas, const std::string& in_scanparas, int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus SetVRREnable(int32_t in_isEnable, int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus StartTvInPIP(int32_t in_source_input, int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus StopTvInPIP(int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus Tv_GetDLGEnable(int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus Tv_SetDLGEnable(int32_t in_isEnable, int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus atvAutoScan(int32_t in_videoStd, int32_t in_audioStd, int32_t in_searchType, int32_t in_procMode, int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus atvManualScan(int32_t in_startFreq, int32_t in_endFreq, int32_t in_videoStd, int32_t in_audioStd, int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus atvdtvGetScanStatus(int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus disconnect() override;
    ::ndk::ScopedAStatus dtvGetScanFreqListMode(int32_t in_mode, std::vector<FreqList>* _aidl_return) override;
    ::ndk::ScopedAStatus dtvGetSignalSNR(int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus dtvGetSignalStrength(int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus dtvGetVideoFormatInfo(FormatInfo* _aidl_return) override;
    ::ndk::ScopedAStatus dtvScan(int32_t in_mode, int32_t in_scan_mode, int32_t in_beginFreq, int32_t in_endFreq, int32_t in_para1, int32_t in_para2, int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus dtvSetAudioChannelMod(int32_t in_audioChannelIdx, int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus dtvStopScan(int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus getATVMinMaxFreq(ATVMinMaxFreqParcel* _aidl_return) override;
    ::ndk::ScopedAStatus getAtvAutoScanMode(int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus getAudioOutmode(int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus getAudioStreamOutmode(int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus getBasicVdecStatusInfo(int32_t in_vdecId, BasicVdecState* _aidl_return) override;
    ::ndk::ScopedAStatus getBlackoutEnable(int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus getCurSignalInfo(SignalInfo* _aidl_return) override;
    ::ndk::ScopedAStatus getCurrentInputSrc(int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus getCurrentSourceInput(int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus getCurrentVirtualSourceInput(int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus getHdmiAvHotplugStatus(int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus getHdmiColorRangeMode(int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus getHdmiEdidVersion(int32_t in_port_id, int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus getHdmiFormatInfo(FormatInfo* _aidl_return) override;
    ::ndk::ScopedAStatus getHdmiPorts(int32_t in_inputSrc, int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus getInputSrcConnectStatus(int32_t in_inputSrc, int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus getIwattRegs(int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus getMiscCfg(const std::string& in_key, const std::string& in_def, std::string* _aidl_return) override;
    ::ndk::ScopedAStatus getScreenColorForSignalChange(int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus getSupportInputDevices(std::string* _aidl_return) override;
    ::ndk::ScopedAStatus getTvAction(int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus getTvAtvColorSystem(const std::string& in_country_code, std::string* _aidl_return) override;
    ::ndk::ScopedAStatus getTvAtvMinMaxFreq(const std::string& in_country_code, std::string* _aidl_return) override;
    ::ndk::ScopedAStatus getTvAtvSoundSystem(const std::string& in_country_code, std::string* _aidl_return) override;
    ::ndk::ScopedAStatus getTvAtvStepScan(const std::string& in_country_code, bool* _aidl_return) override;
    ::ndk::ScopedAStatus getTvAtvSupport(const std::string& in_country_code, bool* _aidl_return) override;
    ::ndk::ScopedAStatus getTvCountryName(const std::string& in_country_code, std::string* _aidl_return) override;
    ::ndk::ScopedAStatus getTvDefaultCountry(std::string* _aidl_return) override;
    ::ndk::ScopedAStatus getTvDtvSupport(const std::string& in_country_code, bool* _aidl_return) override;
    ::ndk::ScopedAStatus getTvDtvSystem(const std::string& in_country_code, std::string* _aidl_return) override;
    ::ndk::ScopedAStatus getTvRunStatus(int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus getTvSearchMode(const std::string& in_country_code, std::string* _aidl_return) override;
    ::ndk::ScopedAStatus getTvSupportCountries(std::string* _aidl_return) override;
    ::ndk::ScopedAStatus handleGPIO(const std::string& in_key, int32_t in_is_out, int32_t in_edge, int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus isDviSignal(int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus isSupportDLG(int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus isVgaTimingInHdmi(int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus loadEdidData(int32_t in_isNeedBlackScreen, int32_t in_isDolbyVisionEnable, int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus lock() override;
    ::ndk::ScopedAStatus operateDeviceForScan(int32_t in_type, int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus pauseScan(int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus processCmd(int32_t in_type, int32_t in_size, int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus readMacAddress(std::array<int32_t, 6>* _aidl_return) override;
    ::ndk::ScopedAStatus request(const std::string& in_resource, const std::string& in_paras, std::string* _aidl_return) override;
    ::ndk::ScopedAStatus resumeScan(int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus saveHdmiEdidVersion(int32_t in_port_id, int32_t in_ver, int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus saveMacAddress(const std::array<int32_t, 6>& in_data_buf, int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus searchRrtInfo(int32_t in_rating_region_id, int32_t in_dimension_id, int32_t in_value_id, int32_t in_program_id, RRTSearchInfo* _aidl_return) override;
    ::ndk::ScopedAStatus sendPlayCmd(int32_t in_cmd, const std::string& in_id, const std::string& in_param, int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus sendRecordingCmd(int32_t in_cmd, const std::string& in_id, const std::string& in_param, int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus setAmAudioPreMute(int32_t in_mute, int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus setAudioOutmode(int32_t in_mode, int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus setBlackoutEnable(int32_t in_status, int32_t in_is_save, int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus setCurrentLanguage(const std::string& in_lang) override;
    ::ndk::ScopedAStatus setDeviceIdForCec(int32_t in_DeviceId, int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus setDvbTextCoding(const std::string& in_coding, int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus setHdmiColorRangeMode(int32_t in_range_mode, int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus setHdmiEdidVersion(int32_t in_port_id, int32_t in_ver, int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus setLcdEnable(int32_t in_enable, int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus setMiscCfg(const std::string& in_key, const std::string& in_val, int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus setPreviewWindow(int32_t in_x1, int32_t in_y1, int32_t in_x2, int32_t in_y2, int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus setPreviewWindowMode(int32_t in_enable, int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus setSameSourceEnable(int32_t in_isEnable, int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus setScreenColorForSignalChange(int32_t in_screenColor, int32_t in_is_save, int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus setSourceInput(int32_t in_inputSrc, int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus setSourceInputExt(int32_t in_inputSrc, int32_t in_vInputSrc, int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus setTunnelId(int32_t in_tunnelId, int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus setTvCountry(const std::string& in_country) override;
    ::ndk::ScopedAStatus setWssStatus(int32_t in_status, int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus startTv(int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus stopTv(int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus switchInputSrc(int32_t in_inputSrc, int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus tvSetFrontEnd(const std::string& in_feparas, int32_t in_force, int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus tvSetFrontendParms(int32_t in_feType, int32_t in_freq, int32_t in_vStd, int32_t in_aStd, int32_t in_vfmt, int32_t in_soundsys, int32_t in_p1, int32_t in_p2, int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus unlock() override;
    ::ndk::ScopedAStatus updateEAS(int32_t in_freq, int32_t in_modulation, int32_t in_mode, int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus updateEdidData(int32_t in_inputSrc, const std::string& in_edidData, int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus updateRRT(int32_t in_freq, int32_t in_modulation, int32_t in_mode, int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus vdinUpdateForPQ(int32_t in_gameStatus, int32_t in_pcStatus, int32_t in_autoSwitchFlag, int32_t* _aidl_return) override;

    ::ndk::ScopedAStatus setCallback(const std::shared_ptr<ITvServerCallback>& in_callback, ConnectType in_type) override;
    virtual void onEvent(const TvHidlParcel &hidlParcel);

private:

    class LinkUnlinkToDeath   {
    public:
        binder_status_t linkToDeath(AIBinder* binder, AIBinder_DeathRecipient* recipient,
            void* cookie);
        binder_status_t unlinkToDeath(AIBinder* binder, AIBinder_DeathRecipient* recipient,
            void* cookie);
    };

    std::unique_ptr<LinkUnlinkToDeath> mLinkUnlinkToDeath;
    ndk::ScopedAIBinder_DeathRecipient mDeathRecipient;
    static void onBinderDied(void* cookie);
    void handleClientDeath();

    const char* getConnectTypeStr(ConnectType type);

    bool mListenerStarted = false;
    DroidTvServiceIntf *mTvServiceIntf;
    std::map<uint32_t, std::shared_ptr<ITvServerCallback>> mClients;
    mutable Mutex mLock;
};

}
}
}
}
}
