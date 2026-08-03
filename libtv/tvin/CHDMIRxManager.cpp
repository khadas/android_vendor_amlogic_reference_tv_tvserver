/*
 * Copyright (c) 2014 Amlogic, Inc. All rights reserved.
 *
 * This source code is subject to the terms and conditions defined in the
 * file 'LICENSE' which is part of this source code package.
 *
 * Description: c++ file
 */

#define LOG_TAG "tvserver"
#define LOG_TV_TAG "CHDMIRxManager"

#include "CHDMIRxManager.h"
#include <fcntl.h>
#include <sys/ioctl.h>
#include <errno.h>
#include <CTvLog.h>
#include <tvutils.h>
#include <cutils/properties.h>

#include "tvsetting/TvKeyData.h"
#include <tvconfig.h>

CHDMIRxManager::CHDMIRxManager()
{
    RX_OpenModule();
}

CHDMIRxManager::~CHDMIRxManager()
{
    RX_CloseModule();
}

int CHDMIRxManager::RX_OpenModule()
{
    m_hdmi_fd = open ( CS_HDMIRX_DEV_PATH, O_RDWR );
    if (m_hdmi_fd < 0) {
        LOGE("%s, Open file %s error: (%s)!\n", __FUNCTION__, CS_HDMIRX_DEV_PATH, strerror ( errno ));
        return -1;
    }

    LOGD ( "Open %s succeed! fd = [%d]", CS_HDMIRX_DEV_PATH, m_hdmi_fd);
    return m_hdmi_fd;
}

int CHDMIRxManager::RX_CloseModule()
{
    if (m_hdmi_fd != -1) {
        close(m_hdmi_fd);
        m_hdmi_fd = -1;
    }
    return m_hdmi_fd;
}

int CHDMIRxManager::HdmiRxEdidUpdate()
{
    if (m_hdmi_fd == -1) {
        RX_OpenModule();
    }
    ioctl(m_hdmi_fd, HDMI_IOC_EDID_UPDATE, 1);
    return 0;
}

int CHDMIRxManager::HdmiRxEdidUpdateWithPort(int port)
{
    if (m_hdmi_fd == -1) {
        RX_OpenModule();
    }

    LOGD("%s, port is %d!\n", __FUNCTION__, port);
    unsigned char parm = port;
    int tmp_ret = ioctl(m_hdmi_fd, HDMI_IOC_EDID_UPDATE_WITH_PORT, &parm);
    if (tmp_ret < 0) {
        LOGE("%s, port:%d, error: (%s)!\n", __FUNCTION__, port, strerror ( errno ));
    }

    return 0;
}

int CHDMIRxManager::HdmiRxHdcpVerSwitch(tv_hdmi_hdcp_version_t version)
{
    if (m_hdmi_fd == -1) {
        RX_OpenModule();
    }

    if (HDMI_HDCP_VER_14 == version) {
        ioctl(m_hdmi_fd, HDMI_IOC_HDCP22_FORCE14, NULL);
    } else if (HDMI_HDCP_VER_22 == version) {
        ioctl(m_hdmi_fd, HDMI_IOC_HDCP22_AUTO, NULL);
    } else {
        return -1;
    }

    return 0;
}

int CHDMIRxManager::HdmiRxHdcpOnOff(tv_hdmi_hdcpkey_enable_t flag)
{
    if (m_hdmi_fd == -1) {
        RX_OpenModule();
    }

    if (hdcpkey_enable == flag) {
        ioctl(m_hdmi_fd, HDMI_IOC_HDCP_ON, NULL);
    }else if (hdcpkey_disable == flag) {
        ioctl(m_hdmi_fd, HDMI_IOC_HDCP_OFF, NULL);
    }else {
        return -1;
    }

    return 0;
}

int CHDMIRxManager::GetHdmiHdcpKeyKsvInfo(struct _hdcp_ksv *msg)
{
    if (m_hdmi_fd == -1) {
        RX_OpenModule();
    }

    ioctl(m_hdmi_fd, HDMI_IOC_HDCP_GET_KSV, msg);

    return 0;
}

int CHDMIRxManager::CalHdmiPortCecPhysicAddr()
{
    tv_source_input_t tmpHdmiPortCecPhysicAddr[4] = {SOURCE_MAX};
    tvin_port_t tvInport[4] = {TVIN_PORT_HDMI0,TVIN_PORT_HDMI1,TVIN_PORT_HDMI2,TVIN_PORT_HDMI3};
    int HdmiPortCecPhysicAddr = 0x0;
    for (int i = 0; i < 4; i++) {
        tmpHdmiPortCecPhysicAddr[i] = CTvin::getInstance()->Tvin_PortToSourceInput(tvInport[i]);
    }
    HdmiPortCecPhysicAddr |= ((tmpHdmiPortCecPhysicAddr[0] == SOURCE_MAX? 0xf:(tmpHdmiPortCecPhysicAddr[0]-4))
                             |((tmpHdmiPortCecPhysicAddr[1] == SOURCE_MAX? 0xf:(tmpHdmiPortCecPhysicAddr[1]-4)) << 4)
                             |((tmpHdmiPortCecPhysicAddr[2] == SOURCE_MAX? 0xf:(tmpHdmiPortCecPhysicAddr[2]-4)) << 8)
                             |((tmpHdmiPortCecPhysicAddr[3] == SOURCE_MAX? 0xf:(tmpHdmiPortCecPhysicAddr[3]-4)) << 12));

    LOGD("%s:hdmi port map: 0x%x\n", __FUNCTION__, HdmiPortCecPhysicAddr);
    return HdmiPortCecPhysicAddr;
}

int CHDMIRxManager::SetHdmiPortCecPhysicAddr()
{
    char buf[10] = {0};
    int val = CalHdmiPortCecPhysicAddr();
    sprintf(buf, "%x", val);
    tvWriteSysfs(HDMI_CEC_PORT_SEQUENCE, buf);
    property_set("vendor.tv.hdmi.tv_sequence", "1");
    memset(buf, 0, sizeof(buf));
    sprintf(buf, "%d", val);
    int isLoadEdidWithPort = config_get_int(CFG_SECTION_HDMI, TV_CONFIG_LOAD_EDID_WITH_PORT_EN, 1);
    //new func,needn't set edid port map,only 5.15 support
    if (!isLoadEdidWithPort || (getKernelMajorVersion() == 5 && getKernelMinorVersion() == 4 )) {
        int kernelVersion = getKernelMajorVersion();
        if (kernelVersion > 4) {
            tvWriteSysfs(HDMI_CEC_PORT_MAP_54,buf);
        } else {
            tvWriteSysfs(HDMI_CEC_PORT_MAP_49,buf);
        }
    }
    return 0;
}

int CHDMIRxManager::HdmiRxGetFrLimit()
{
    if (m_hdmi_fd < 0) {
        RX_OpenModule();
    }

    int ret = 0;

    unsigned char limit = 0;
    int tmp_ret = ioctl(m_hdmi_fd, HDMI_IOC_GET_FR_LIMIT, &limit);
    if (tmp_ret < 0) {
        LOGE("%s, error: (%s)!\n", __FUNCTION__, strerror ( errno ));
        return ret;
    }

    ret = static_cast<int>(limit);
    LOGD("%s, limited:[%d].\n", __FUNCTION__, ret);
    return ret;
}

int CHDMIRxManager::HdmiRxUpdateSwitchStatus(bool unplug)
{
    if (m_hdmi_fd == -1) {
        RX_OpenModule();
    }
    int hdmi_ext = -1;
    char value[PROPERTY_VALUE_MAX] = {0};
    if (property_get("vendor.tv.hdmi.port.extension.plugin", value, NULL) > 0) {
        hdmi_ext = atoi(value);
    }
    LOGD("[%s] hdmi_ext is %d\n", __FUNCTION__, hdmi_ext);

    unsigned char parm = 0;
    if (unplug) {
        parm = 0;
    } else {
        parm = (hdmi_ext == 1) ? 1 : 0;
    }
    int tmp_ret = ioctl(m_hdmi_fd, HDMI_IOC_SET_SWITCH_STS, &parm);
    if (tmp_ret < 0) {
        LOGE("%s, error: (%s)!\n", __FUNCTION__, strerror ( errno ));
    }

    return 0;
}


