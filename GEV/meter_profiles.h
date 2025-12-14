#pragma once

#include "modbus_utils.h"

const MeterProfile* findProfile(const char* model);
const MeterProfile* findProfileByAlias(const char* model);
