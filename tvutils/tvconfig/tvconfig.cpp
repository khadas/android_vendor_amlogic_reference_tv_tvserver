/*
 * Copyright (c) 2014 Amlogic, Inc. All rights reserved.
 *
 * This source code is subject to the terms and conditions defined in the
 * file 'LICENSE' which is part of this source code package.
 *
 * Description: c++ file
 */

#define LOG_TAG "tvserver"
#define LOG_TV_TAG "tvconfig"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include "include/tvconfig.h"

#include "include/CTvLog.h"
#include "include/CIniFile.h"
//INI_CONFIG* mpConfig = NULL;
static char mpFilePath[256] = {0};

static CIniFile *pIniFile = NULL;
int tv_config_load(const char *file_name)
{
    if (pIniFile != NULL)
        delete pIniFile;

    pIniFile = new CIniFile();
    int ret = pIniFile->LoadFromFile(file_name);
    if (0 != ret) {
       LOGE("%s: LoadFromFile failed for %s", __FUNCTION__, file_name);
       delete pIniFile;
       pIniFile = nullptr;
       return -1;
    }
    strncpy(mpFilePath, file_name, sizeof(mpFilePath)-1);
    return 0;
}

int tv_config_unload()
{
    if (pIniFile != NULL)
        delete pIniFile;
    return 0;
}

int config_set_str(const char *section, const char *key, const char *value)
{
    if (pIniFile != NULL)
        return pIniFile->SetString(section, key, value);
    return 0;
}

const char *config_get_str(const char *section,  const char *key, const char *def_value)
{
    if (pIniFile != NULL)
        return pIniFile->GetString(section, key, def_value);
    return def_value;
}

int config_get_int(const char *section, const char *key, const int def_value)
{
    if (pIniFile != NULL)
        return pIniFile->GetInt(section, key, def_value);
    return def_value;
}

int config_set_int(const char *section, const char *key, const int value)
{
    if (pIniFile != NULL)
        pIniFile->SetInt(section, key, value);
    return 0;
}

float config_get_float(const char *section, const char *key, const float def_value)
{
    if (pIniFile != NULL)
        return pIniFile->GetFloat(section, key, def_value);
    return def_value;
}

int config_set_float(const char *section, const char *key, const int value)
{
    if (pIniFile != NULL)
        pIniFile->SetFloat(section, key, value);
    return 0;
}

/*===================================== laod module_sum.jni =======================*/
static char mpModelFilePath[256] = {0};
static CIniFile *pModelFile = NULL;

std::string gMpModuleName;
bool gMpDefaultJni = false;
int module_sum_load(const char *file_name)
{
    if (pModelFile != NULL)
        delete pModelFile;

    pModelFile = new CIniFile();
    int ret = pModelFile->LoadFromFile(file_name);
    if (0 != ret) {
       LOGE("%s: LoadFromFile failed for %s", __FUNCTION__, file_name);
       delete pIniFile;
       pIniFile = nullptr;
       return -1;
    }
    strncpy(mpModelFilePath, file_name, sizeof(mpModelFilePath)-1);
    return 0;
}

int module_sum_unload()
{
    if (pModelFile != NULL)
        delete pModelFile;
    return 0;
}

bool module_sum_find_section(const char *section)
{
    if (pModelFile != NULL)
        return pModelFile->FindFection(section);
    else
        return false;
}

const char *module_sum_get_str(const char *section, const char *key, const char *def_value)
{
    if (pModelFile != NULL)
        return pModelFile->GetString(section, key, def_value);
    else
        return def_value;
}

