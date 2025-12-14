#include "meter_profiles.h"

#include <Arduino.h>

// Parameter tables grouped by meter model
static const ModbusParam params_RISH_EM2340[] = {
    {236, "Total Generator Load ON Time [hrs]", ValueType::Float32},
    {238, "Total Generator Power ON Time [hrs]", ValueType::Float32},
    {242, "Total Load ON Time [hrs]", ValueType::Float32},
    {244, "Total Power ON Time [hrs]", ValueType::Float32},

    {204, "AC Voltage Phase CA [V]", ValueType::Float32},
    {202, "AC Voltage Phase BC [V]", ValueType::Float32},
    {200, "AC Voltage Phase AB [V]", ValueType::Float32},

    {82, "Total Generator Apparent Energy [kVAh]", ValueType::Float32},
    {80, "Total AC Apparent Energy [kVAh]", ValueType::Float32},
    {78, "Total Generator Reactive Energy [kVArh]", ValueType::Float32},
    {76, "Total AC Reactive Energy [kVArh]", ValueType::Float32},
    {74, "Total Generator Active Energy [kWh]", ValueType::Float32},
    {72, "Total AC Active Energy [kWh]", ValueType::Float32},

    {70, "AC Frequency [Hz]", ValueType::Float32},
    {62, "Power Factor", ValueType::Float32},
    {60, "Total AC Reactive Power [kVAr]", ValueType::Float32},
    {56, "Total AC Apparent Power [kVA]", ValueType::Float32},
    {52, "Total AC Active Power [kWp]", ValueType::Float32},
    {48, "Total AC Current [A]", ValueType::Float32},
    {46, "AC Current Avg LN [A]", ValueType::Float32},
    {42, "AC Voltage Avg LN [V]", ValueType::Float32},

    {34, "Power Factor Phase C", ValueType::Float32},
    {32, "Power Factor Phase B", ValueType::Float32},
    {30, "Power Factor Phase A", ValueType::Float32},

    {28, "AC Reactive Power Phase C [kVAr]", ValueType::Float32},
    {26, "AC Reactive Power Phase B [kVAr]", ValueType::Float32},
    {24, "AC Reactive Power Phase A [kVAr]", ValueType::Float32},

    {22, "AC Apparent Power Phase C [kVA]", ValueType::Float32},
    {20, "AC Apparent Power Phase B [kVA]", ValueType::Float32},
    {18, "AC Apparent Power Phase A [kVA]", ValueType::Float32},

    {16, "AC Active Power Phase C [kWp]", ValueType::Float32},
    {14, "AC Active Power Phase B [kWp]", ValueType::Float32},
    {12, "AC Active Power Phase A [kWp]", ValueType::Float32},

    {10, "AC Current Phase C [A]", ValueType::Float32},
    {8, "AC Current Phase B [A]", ValueType::Float32},
    {6, "AC Current Phase A [A]", ValueType::Float32},

    {4, "AC Voltage Phase CN [V]", ValueType::Float32},
    {2, "AC Voltage Phase BN [V]", ValueType::Float32},
    {0, "AC Voltage Phase AN [V]", ValueType::Float32}};

static const ModbusParam params_RISH_EM1340[] = {
    {204, "AC Voltage Phase CA [V]", ValueType::Float32},
    {202, "AC Voltage Phase BC [V]", ValueType::Float32},
    {200, "AC Voltage Phase AB [V]", ValueType::Float32},
    {80, "Total AC Apparent Energy [kVAh]", ValueType::Float32},
    {76, "Total AC Reactive Energy [kVArh]", ValueType::Float32},
    {72, "Total AC Active Energy [kWh]", ValueType::Float32},
    {70, "AC Frequency [Hz]", ValueType::Float32},
    {62, "Power Factor", ValueType::Float32},
    {60, "Total AC Reactive Power [kVAr]", ValueType::Float32},
    {56, "Total AC Apparent Power [kVA]", ValueType::Float32},
    {52, "Total AC Active Power [kWp]", ValueType::Float32},
    {48, "Total AC Current [A]", ValueType::Float32},
    {46, "AC Current Avg LN [A]", ValueType::Float32},
    {42, "AC Voltage Avg LN [V]", ValueType::Float32},
    {34, "Power Factor Phase C", ValueType::Float32},
    {32, "Power Factor Phase B", ValueType::Float32},
    {30, "Power Factor Phase A", ValueType::Float32},
    {28, "AC Reactive Power Phase C [kVAr]", ValueType::Float32},
    {26, "AC Reactive Power Phase B [kVAr]", ValueType::Float32},
    {24, "AC Reactive Power Phase A [kVAr]", ValueType::Float32},
    {22, "AC Apparent Power Phase C [kVA]", ValueType::Float32},
    {20, "AC Apparent Power Phase B [kVA]", ValueType::Float32},
    {18, "AC Apparent Power Phase A [kVA]", ValueType::Float32},
    {16, "AC Active Power Phase C [kWp]", ValueType::Float32},
    {14, "AC Active Power Phase B [kWp]", ValueType::Float32},
    {12, "AC Active Power Phase A [kWp]", ValueType::Float32},
    {10, "AC Current Phase C [A]", ValueType::Float32},
    {8, "AC Current Phase B [A]", ValueType::Float32},
    {6, "AC Current Phase A [A]", ValueType::Float32},
    {4, "AC Voltage Phase CN [V]", ValueType::Float32},
    {2, "AC Voltage Phase BN [V]", ValueType::Float32},
    {0, "AC Voltage Phase AN [V]", ValueType::Float32}};

static const ModbusParam params_EM1200[] = {
    {54, "Power Factor", ValueType::Float32},
    {52, "Total AC Reactive Power [kVAr]", ValueType::Float32},
    {50, "Total AC Active Power [kWp]", ValueType::Float32},
    {48, "Total AC Apparent Power [kVA]", ValueType::Float32},
    {204, "Total AC Reactive Energy [kVArh]", ValueType::Float32},
    {202, "Total AC Active Energy [KWh]", ValueType::Float32},
    {200, "Total AC Apparent Energy [kVAh]", ValueType::Float32}};

static const ModbusParam params_LG1129[] = {
    {158, "Total AC Active Energy [kWh]", ValueType::Float32},
    {122, "Power Factor Phase C", ValueType::Float32},
    {120, "Power Factor Phase B", ValueType::Float32},
    {118, "Power Factor Phase A", ValueType::Float32},
    {116, "Power Factor", ValueType::Float32}};

static const ModbusParam params_LG3220[] = {
    {166, "Total AC Active Energy [kWh]", ValueType::Float32},
    {122, "Power Factor Phase C", ValueType::Float32},
    {120, "Power Factor Phase B", ValueType::Float32},
    {118, "Power Factor Phase A", ValueType::Float32},
    {116, "Power Factor", ValueType::Float32},

    {106, "AC Active Power Phase C [kWp]", ValueType::Float32},
    {104, "AC Active Power Phase B [kWp]", ValueType::Float32},
    {102, "AC Active Power Phase A [kWp]", ValueType::Float32},
    {100, "Total AC Active Power [kWp]", ValueType::Float32}};

static const ModbusParam params_LG5220[] = {
    {166, "Total AC Active Energy [kWh]", ValueType::Float32},
    {156, "AC Frequency [Hz]", ValueType::Float32},

    {154, "AC Current Phase C [A]", ValueType::Float32},
    {152, "AC Current Phase B [A]", ValueType::Float32},
    {150, "AC Current Phase A [A]", ValueType::Float32},
    {148, "AC Current Avg LN [A]", ValueType::Float32},

    {146, "AC Voltage Phase CN [V]", ValueType::Float32},
    {144, "AC Voltage Phase BN [V]", ValueType::Float32},
    {142, "AC Voltage Phase AN [V]", ValueType::Float32},
    {140, "AC Voltage Avg LN [V]", ValueType::Float32},

    {138, "AC Voltage Phase CA [V]", ValueType::Float32},
    {136, "AC Voltage Phase BC [V]", ValueType::Float32},
    {134, "AC Voltage Phase AB [V]", ValueType::Float32},
    {132, "AC Voltage Avg LL [V]", ValueType::Float32},

    {122, "Power Factor Phase C", ValueType::Float32},
    {120, "Power Factor Phase B", ValueType::Float32},
    {118, "Power Factor Phase A", ValueType::Float32},
    {116, "Power Factor", ValueType::Float32},

    {106, "AC Active Power Phase C [kWp]", ValueType::Float32},
    {104, "AC Active Power Phase B [kWp]", ValueType::Float32},
    {102, "AC Active Power Phase A [kWp]", ValueType::Float32},
    {100, "Total AC Active Power [kWp]", ValueType::Float32}};

static const ModbusParam params_EM6430[] = {
    {3960, "Total AC Active Energy [kWh]", ValueType::Float32},
    {3958, "Total AC Apparent Energy [kVAh]", ValueType::Float32},
    {3956, "AC Current Phase C [A]", ValueType::Float32},
    {3954, "AC Voltage Phase CN [V]", ValueType::Float32},
    {3952, "AC Voltage Phase CA [V]", ValueType::Float32},
    {3950, "Power Factor Phase C", ValueType::Float32},

    {3946, "AC Active Power Phase C [kWp]", ValueType::Float32},
    {3944, "AC Apparent Power Phase C [kVA]", ValueType::Float32},
    {3942, "AC Current Phase B [A]", ValueType::Float32},
    {3940, "AC Voltage Phase BN [V]", ValueType::Float32},
    {3938, "AC Voltage Phase BC [V]", ValueType::Float32},
    {3936, "Power Factor Phase B", ValueType::Float32},

    {3932, "AC Active Power Phase B [kWp]", ValueType::Float32},
    {3930, "AC Apparent Power Phase B [kVA]", ValueType::Float32},
    {3928, "AC Current Phase A [A]", ValueType::Float32},
    {3926, "AC Voltage Phase AN [V]", ValueType::Float32},
    {3924, "AC Voltage Phase AB [V]", ValueType::Float32},
    {3922, "Power Factor Phase A", ValueType::Float32},

    {3918, "AC Active Power Phase A [kWp]", ValueType::Float32},
    {3916, "AC Apparent Power Phase A [kVA]", ValueType::Float32},
    {3914, "AC Frequency [Hz]", ValueType::Float32},
    {3912, "AC Current Avg LN [A]", ValueType::Float32},
    {3910, "AC Voltage Avg LN [V]", ValueType::Float32},
    {3908, "AC Voltage Avg LL [V]", ValueType::Float32},
    {3906, "Power Factor", ValueType::Float32},

    {3902, "Total AC Active Power [kWp]", ValueType::Float32},
    {3900, "Total AC Apparent Power [kVA]", ValueType::Float32}};

static const ModbusParam params_EM6436[] = {
    {3960, "Total AC Active Energy [kWh]", ValueType::Float32},
    {3958, "Total AC Apparent Energy [kVAh]", ValueType::Float32},
    {3956, "AC Current Phase C [A]", ValueType::Float32},
    {3954, "AC Voltage Phase CN [V]", ValueType::Float32},
    {3952, "AC Voltage Phase CA [V]", ValueType::Float32},
    {3950, "Power Factor Phase C", ValueType::Float32},
    {3946, "AC Active Power Phase C [kWp]", ValueType::Float32},
    {3944, "AC Apparent Power Phase C [kVA]", ValueType::Float32},
    {3942, "AC Current Phase B [A]", ValueType::Float32},
    {3940, "AC Voltage Phase BN [V]", ValueType::Float32},
    {3938, "AC Voltage Phase BC [V]", ValueType::Float32},
    {3936, "Power Factor Phase B", ValueType::Float32},
    {3932, "AC Active Power Phase B [kWp]", ValueType::Float32},
    {3930, "AC Apparent Power Phase B [kVA]", ValueType::Float32},
    {3928, "AC Current Phase A [A]", ValueType::Float32},
    {3926, "AC Voltage Phase AN [V]", ValueType::Float32},
    {3924, "AC Voltage Phase AB [V]", ValueType::Float32},
    {3922, "Power Factor Phase A", ValueType::Float32},
    {3918, "AC Active Power Phase A [kWp]", ValueType::Float32},
    {3916, "AC Apparent Power Phase A [kVA]", ValueType::Float32},
    {3914, "AC Frequency [Hz]", ValueType::Float32},
    {3912, "AC Current Avg LN [A]", ValueType::Float32},
    {3910, "AC Voltage Avg LN [V]", ValueType::Float32},
    {3908, "AC Voltage Avg LL [V]", ValueType::Float32},
    {3906, "Power Factor", ValueType::Float32},
    {3902, "Total AC Active Power [kWp]", ValueType::Float32},
    {3900, "Total AC Apparent Power [kVA]", ValueType::Float32}};

static const ModbusParam params_EN8400[] = {
    {164, "Total AC Reactive Capacitive E [MVArh]", ValueType::Float32},
    {162, "Total AC Reactive Inductive En [MVArh]", ValueType::Float32},
    {160, "Total AC Apparent Energy [MVAh]", ValueType::Float32},
    {158, "Total AC Active Energy [MWh]", ValueType::Float32},

    {156, "AC Frequency [Hz]", ValueType::Float32},

    {154, "AC Current Phase C [A]", ValueType::Float32},
    {152, "AC Current Phase B [A]", ValueType::Float32},
    {150, "AC Current Phase A [A]", ValueType::Float32},
    {148, "Total AC Current [A]", ValueType::Float32},

    {146, "AC Voltage Phase CN [kV]", ValueType::Float32},
    {144, "AC Voltage Phase BN [kV]", ValueType::Float32},
    {142, "AC Voltage Phase AN [kV]", ValueType::Float32},
    {140, "AC Voltage Avg LN [kV]", ValueType::Float32},

    {138, "AC Voltage Phase CA [kV]", ValueType::Float32},
    {136, "AC Voltage Phase BC [kV]", ValueType::Float32},
    {134, "AC Voltage Phase AB [kV]", ValueType::Float32},
    {132, "AC Voltage Avg LL [kV]", ValueType::Float32},

    {130, "AC Apparent Power Phase C [kVA]", ValueType::Float32},
    {128, "AC Apparent Power Phase B [kVA]", ValueType::Float32},
    {126, "AC Apparent Power Phase A [kVA]", ValueType::Float32},
    {124, "Total AC Apparent Power [kVA]", ValueType::Float32},

    {122, "Power Factor Phase C", ValueType::Float32},
    {120, "Power Factor Phase B", ValueType::Float32},
    {118, "Power Factor Phase A", ValueType::Float32},
    {116, "Power Factor", ValueType::Float32},

    {114, "AC Reactive Power Phase C [kVAr]", ValueType::Float32},
    {112, "AC Reactive Power Phase B [kVAr]", ValueType::Float32},
    {110, "AC Reactive Power Phase A [kVAr]", ValueType::Float32},
    {108, "Total AC Reactive Power [kVAr]", ValueType::Float32},

    {106, "AC Active Power Phase C [kWp]", ValueType::Float32},
    {104, "AC Active Power Phase B [kWp]", ValueType::Float32},
    {102, "AC Active Power Phase A [kWp]", ValueType::Float32},
    {100, "Total AC Active Power [kWp]", ValueType::Float32}};

// Placeholder set for EM6400NG: reuses EM6436 layout (same function code/endian).
static const ModbusParam params_EM6400NG[] = {
    {3960, "Total AC Active Energy [kWh]", ValueType::Float32},
    {3958, "Total AC Apparent Energy [kVAh]", ValueType::Float32},
    {3956, "AC Current Phase C [A]", ValueType::Float32},
    {3954, "AC Voltage Phase CN [V]", ValueType::Float32},
    {3952, "AC Voltage Phase CA [V]", ValueType::Float32},
    {3950, "Power Factor Phase C", ValueType::Float32},
    {3946, "AC Active Power Phase C [kWp]", ValueType::Float32},
    {3944, "AC Apparent Power Phase C [kVA]", ValueType::Float32},
    {3942, "AC Current Phase B [A]", ValueType::Float32},
    {3940, "AC Voltage Phase BN [V]", ValueType::Float32},
    {3938, "AC Voltage Phase BC [V]", ValueType::Float32},
    {3936, "Power Factor Phase B", ValueType::Float32},
    {3932, "AC Active Power Phase B [kWp]", ValueType::Float32},
    {3930, "AC Apparent Power Phase B [kVA]", ValueType::Float32},
    {3928, "AC Current Phase A [A]", ValueType::Float32},
    {3926, "AC Voltage Phase AN [V]", ValueType::Float32},
    {3924, "AC Voltage Phase AB [V]", ValueType::Float32},
    {3922, "Power Factor Phase A", ValueType::Float32},
    {3918, "AC Active Power Phase A [kWp]", ValueType::Float32},
    {3916, "AC Apparent Power Phase A [kVA]", ValueType::Float32},
    {3914, "AC Frequency [Hz]", ValueType::Float32},
    {3912, "AC Current Avg LN [A]", ValueType::Float32},
    {3910, "AC Voltage Avg LN [V]", ValueType::Float32},
    {3908, "AC Voltage Avg LL [V]", ValueType::Float32},
    {3906, "Power Factor", ValueType::Float32},
    {3902, "Total AC Active Power [kWp]", ValueType::Float32},
    {3900, "Total AC Apparent Power [kVA]", ValueType::Float32}};

// Placeholder for DLTeren flow meter (addresses must be filled in if different).
static const ModbusParam params_DLTeren[] = {
    {0, "Flow Rate", ValueType::Float32},
    {2, "Totalized Volume", ValueType::Float32}};

static const MeterProfile kProfiles[] = {
    {"RISH EM2340", params_RISH_EM2340, sizeof(params_RISH_EM2340) / sizeof(params_RISH_EM2340[0]),
     RegisterFunction::Input04, RegisterEndianness::Big},
    {"RISH EM1340", params_RISH_EM1340, sizeof(params_RISH_EM1340) / sizeof(params_RISH_EM1340[0]),
     RegisterFunction::Input04, RegisterEndianness::Big},

    {"CONZERV EM1200", params_EM1200, sizeof(params_EM1200) / sizeof(params_EM1200[0]),
     RegisterFunction::Holding03, RegisterEndianness::Little},
    {"EM1200", params_EM1200, sizeof(params_EM1200) / sizeof(params_EM1200[0]),
     RegisterFunction::Holding03, RegisterEndianness::Little},

    {"LG1129", params_LG1129, sizeof(params_LG1129) / sizeof(params_LG1129[0]),
     RegisterFunction::Holding03, RegisterEndianness::Little},
    {"LG+1129", params_LG1129, sizeof(params_LG1129) / sizeof(params_LG1129[0]),
     RegisterFunction::Holding03, RegisterEndianness::Little},

    {"LG3220", params_LG3220, sizeof(params_LG3220) / sizeof(params_LG3220[0]),
     RegisterFunction::Holding03, RegisterEndianness::Little},
    {"LG+3220", params_LG3220, sizeof(params_LG3220) / sizeof(params_LG3220[0]),
     RegisterFunction::Holding03, RegisterEndianness::Little},

    {"LG5220", params_LG5220, sizeof(params_LG5220) / sizeof(params_LG5220[0]),
     RegisterFunction::Holding03, RegisterEndianness::Little},
    {"LG+5220", params_LG5220, sizeof(params_LG5220) / sizeof(params_LG5220[0]),
     RegisterFunction::Holding03, RegisterEndianness::Little},

    {"EM6430", params_EM6430, sizeof(params_EM6430) / sizeof(params_EM6430[0]),
     RegisterFunction::Holding03, RegisterEndianness::Little},
    {"CONZERV EM6430", params_EM6430, sizeof(params_EM6430) / sizeof(params_EM6430[0]),
     RegisterFunction::Holding03, RegisterEndianness::Little},

    {"EM6436", params_EM6436, sizeof(params_EM6436) / sizeof(params_EM6436[0]),
     RegisterFunction::Holding03, RegisterEndianness::Little},
    {"CONZERV EM6436", params_EM6436, sizeof(params_EM6436) / sizeof(params_EM6436[0]),
     RegisterFunction::Holding03, RegisterEndianness::Little},

    {"EM6433", params_EM6436, sizeof(params_EM6436) / sizeof(params_EM6436[0]),
     RegisterFunction::Holding03, RegisterEndianness::Little},

    {"EM6400NG", params_EM6400NG, sizeof(params_EM6400NG) / sizeof(params_EM6400NG[0]),
     RegisterFunction::Holding03, RegisterEndianness::Big},
    {"CONZERV EM6400NG", params_EM6400NG, sizeof(params_EM6400NG) / sizeof(params_EM6400NG[0]),
     RegisterFunction::Holding03, RegisterEndianness::Big},

    {"EN8400", params_EN8400, sizeof(params_EN8400) / sizeof(params_EN8400[0]),
     RegisterFunction::Holding03, RegisterEndianness::Little},

    {"DLTeren", params_DLTeren, sizeof(params_DLTeren) / sizeof(params_DLTeren[0]),
     RegisterFunction::Holding03, RegisterEndianness::Little}};

const MeterProfile* findProfileByAlias(const char* model) {
  for (size_t i = 0; i < sizeof(kProfiles) / sizeof(kProfiles[0]); ++i) {
    if (strcmp(model, kProfiles[i].model) == 0) {
      return &kProfiles[i];
    }
  }
  return nullptr;
}

const MeterProfile* findProfile(const char* model) {
  return findProfileByAlias(model);
}
