#include "Arduino.h"

#include "Config.h"
#include "Growatt.h"
#include "Growatt307.h"
#include <TLog.h>

// Helper function to format date/time registers to ISO string
String formatDateTime307(uint16_t year, uint16_t month, uint16_t day,
                         uint16_t hour, uint16_t minute, uint16_t second) {
  char buf[64];
  // Year in register is 2-digit (e.g., 24 for 2024)
  uint16_t fullYear = year < 100 ? 2000 + year : year;
  snprintf(buf, sizeof(buf), "%04u-%02u-%02u %02u:%02u:%02u", fullYear, month,
           day, hour, minute, second);
  return String(buf);
}

std::tuple<bool, String> getDateTime307(const JsonDocument& req,
                                        JsonDocument& res, Growatt& inverter) {
  uint16_t year, month, day, hour, minute, second;

#if SIMULATE_INVERTER != 1
  uint16_t result[6];
  bool success = inverter.ReadHoldingRegFrag(45, 6, result);
  if (success) {
    year = result[0];
    month = result[1];
    day = result[2];
    hour = result[3];
    minute = result[4];
    second = result[5];
  }
#else
  year = 24;  // 2024
  month = 1;
  day = 20;
  hour = 14;
  minute = 30;
  second = 45;
  bool success = true;
#endif

  if (success) {
    res["value"] = formatDateTime307(year, month, day, hour, minute, second);
    return std::make_tuple(true, "Successfully read date/time");
  } else {
    return std::make_tuple(false, "Failed to read date/time");
  }
};

std::tuple<bool, String> updateDateTime307(const JsonDocument& req,
                                           JsonDocument& res,
                                           Growatt& inverter) {
  if (!req.containsKey("value")) {
    return std::make_tuple(false, "'value' field is required");
  }

  String datetime = req["value"].as<String>();
  if (datetime.length() != 19) {
    return std::make_tuple(false, "Invalid datetime format");
  }

#if SIMULATE_INVERTER != 1
  uint16_t year = datetime.substring(0, 4).toInt();
  uint16_t month = datetime.substring(5, 7).toInt();
  uint16_t day = datetime.substring(8, 10).toInt();
  uint16_t hour = datetime.substring(11, 13).toInt();
  uint16_t minute = datetime.substring(14, 16).toInt();
  uint16_t second = datetime.substring(17, 19).toInt();

  year = year > 2000 ? year - 2000 : 0;

  uint16_t values[] = {year, month, day, hour, minute, second};

  bool success = inverter.WriteHoldingRegFrag(45, 6, values);
#else
  bool success = true;
#endif
  if (success) {
    return std::make_tuple(true, "Successfully updated date/time");
  } else {
    return std::make_tuple(false, "Failed to write date/time");
  }
};

std::tuple<bool, String> getPowerActiveRate307(const JsonDocument& req,
                                               JsonDocument& res,
                                               Growatt& inverter) {
  uint16_t value;

#if SIMULATE_INVERTER != 1
  if (!inverter.ReadHoldingReg(3, &value)) {
    return std::make_tuple(false, "Failed to read active rate");
  }
#endif

  res["value"] = value;

  return std::make_tuple(true, "Successfully read active rate");
};

std::tuple<bool, String> setPowerActiveRate307(const JsonDocument& req,
                                               JsonDocument& res,
                                               Growatt& inverter) {
  if (!req.containsKey("value")) {
    return std::make_tuple(false, "'value' field is required");
  }

  uint16_t value = req["value"].as<uint16_t>();

  // Valid range: 0-100% or 255 (follow schedule/unlimited)
  if (!((value >= 0 && value <= 100) || value == 255)) {
    return std::make_tuple(false, "'value' field not in range (0-100 or 255)");
  }

#if SIMULATE_INVERTER != 1
  if (!inverter.WriteHoldingReg(3, value)) {
    return std::make_tuple(false, "Failed to write active rate");
  }
#endif

  return std::make_tuple(true, "Successfully updated active rate");
};

std::tuple<bool, String> setExportEnable307(const JsonDocument& req,
                                            JsonDocument& res,
                                            Growatt& inverter) {
#if SIMULATE_INVERTER != 1
  // First check if HR122 is set to 1, if not set it
  uint16_t currentFlag;
  if (inverter.ReadHoldingReg(122, &currentFlag)) {
    if (currentFlag != 1) {
      if (!inverter.WriteHoldingReg(122, 1)) {
        return std::make_tuple(false, "Failed to set HR122 flag");
      }
    }
  }

  // Set HR123 to 1000 (100% export allowed)
  if (!inverter.WriteHoldingReg(123, 1000)) {
    return std::make_tuple(false, "Failed to enable export");
  }
#endif
  return std::make_tuple(true, "Successfully enabled export");
}

std::tuple<bool, String> setExportDisable307(const JsonDocument& req,
                                             JsonDocument& res,
                                             Growatt& inverter) {
#if SIMULATE_INVERTER != 1
  // First check if HR122 is set to 1, if not set it
  uint16_t currentFlag;
  if (inverter.ReadHoldingReg(122, &currentFlag)) {
    if (currentFlag != 1) {
      if (!inverter.WriteHoldingReg(122, 1)) {
        return std::make_tuple(false, "Failed to set HR122 flag");
      }
    }
  }

  // Set HR123 to 0 (0% export allowed)
  if (!inverter.WriteHoldingReg(123, 0)) {
    return std::make_tuple(false, "Failed to disable export");
  }
#endif
  return std::make_tuple(true, "Successfully disabled export");
}

void init_growatt307(sProtocolDefinition_t& Protocol, Growatt& inverter) {
  // definition of input registers
  Protocol.InputRegisterCount = P307_INPUT_REGISTER_COUNT;
  // address, value, size, name, multiplier, unit, frontend, plot
  // FRAGMENT 1: BEGIN
  Protocol.InputRegisters[P307_I_STATUS] = sGrowattModbusReg_t{
      0, 0, SIZE_16BIT, F("InverterStatus"), 1, 1, NONE, true, false};
  Protocol.InputRegisters[P307_INPUT_POWER] = sGrowattModbusReg_t{
      1, 0, SIZE_32BIT, F("InputPower"), 0.1, 0.1, POWER_W, true, true};

  Protocol.InputRegisters[P307_PV1_VOLTAGE] = sGrowattModbusReg_t{
      3, 0, SIZE_16BIT, F("PV1Voltage"), 0.1, 0.1, VOLTAGE, false, false};
  Protocol.InputRegisters[P307_PV1_CURRENT] = sGrowattModbusReg_t{
      4, 0, SIZE_16BIT, F("PV1InputCurrent"), 0.1, 0.1, CURRENT, false, false};
  Protocol.InputRegisters[P307_PV1_POWER] = sGrowattModbusReg_t{
      5, 0, SIZE_32BIT, F("PV1InputPower"), 0.1, 0.1, POWER_W, false, false};
  Protocol.InputRegisters[P307_PV2_VOLTAGE] = sGrowattModbusReg_t{
      7, 0, SIZE_16BIT, F("PV2Voltage"), 0.1, 0.1, VOLTAGE, false, false};
  Protocol.InputRegisters[P307_PV2_CURRENT] = sGrowattModbusReg_t{
      8, 0, SIZE_16BIT, F("PV2InputCurrent"), 0.1, 0.1, CURRENT, false, false};
  Protocol.InputRegisters[P307_PV2_POWER] = sGrowattModbusReg_t{
      9, 0, SIZE_32BIT, F("PV2InputPower"), 0.1, 0.1, POWER_W, false, false};

  Protocol.InputRegisters[P307_PAC] = sGrowattModbusReg_t{
      35, 0, SIZE_32BIT_S, F("OutputPower"), 0.1, 0.1, POWER_W, true, true};
  Protocol.InputRegisters[P307_FAC] = sGrowattModbusReg_t{
      37,        0,     SIZE_16BIT, F("GridFrequency"), 0.01, 0.01,
      FREQUENCY, false, false};

  Protocol.InputRegisters[P307_VAC1] = sGrowattModbusReg_t{
      38,      0,     SIZE_16BIT, F("L1ThreePhaseGridVoltage"), 0.1, 0.1,
      VOLTAGE, false, false};
  Protocol.InputRegisters[P307_IAC1] = sGrowattModbusReg_t{
      39,      0,     SIZE_16BIT, F("L1ThreePhaseGridOutputCurrent"), 0.1, 0.1,
      CURRENT, false, false};
  Protocol.InputRegisters[P307_PAC1] = sGrowattModbusReg_t{
      40, 0,     SIZE_32BIT, F("L1ThreePhaseGridOutputPower"), 0.1, 0.1,
      VA, false, false};
  Protocol.InputRegisters[P307_VAC2] = sGrowattModbusReg_t{
      42,      0,     SIZE_16BIT, F("L2ThreePhaseGridVoltage"), 0.1, 0.1,
      VOLTAGE, false, false};
  Protocol.InputRegisters[P307_IAC2] = sGrowattModbusReg_t{
      43,      0,     SIZE_16BIT, F("L2ThreePhaseGridOutputCurrent"), 0.1, 0.1,
      CURRENT, false, false};
  Protocol.InputRegisters[P307_PAC2] = sGrowattModbusReg_t{
      44, 0,     SIZE_32BIT, F("L2ThreePhaseGridOutputPower"), 0.1, 0.1,
      VA, false, false};
  Protocol.InputRegisters[P307_VAC3] = sGrowattModbusReg_t{
      46,      0,     SIZE_16BIT, F("L3ThreePhaseGridVoltage"), 0.1, 0.1,
      VOLTAGE, false, false};
  Protocol.InputRegisters[P307_IAC3] = sGrowattModbusReg_t{
      47,      0,     SIZE_16BIT, F("L3ThreePhaseGridOutputCurrent"), 0.1, 0.1,
      CURRENT, false, false};
  Protocol.InputRegisters[P307_PAC3] = sGrowattModbusReg_t{
      48, 0,     SIZE_32BIT, F("L3ThreePhaseGridOutputPower"), 0.1, 0.1,
      VA, false, false};
  // FRAGMENT 1: END

  // FRAGMENT 2: BEGIN
  Protocol.InputRegisters[P307_EAC_TODAY] = sGrowattModbusReg_t{
      53,        0,    SIZE_32BIT, F("TodayGenerateEnergy"), 0.1, 0.1,
      POWER_KWH, true, false};
  Protocol.InputRegisters[P307_EAC_TOTAL] = sGrowattModbusReg_t{
      55,        0,    SIZE_32BIT, F("TotalGenerateEnergy"), 0.1, 0.1,
      POWER_KWH, true, false};
  Protocol.InputRegisters[P307_TIME_TOTAL] = sGrowattModbusReg_t{
      57, 0, SIZE_32BIT, F("TWorkTimeTotal"), 0.5, 1, SECONDS, false, false};

  Protocol.InputRegisters[P307_EPV1_TODAY] = sGrowattModbusReg_t{
      59,        0,     SIZE_32BIT, F("PV1EnergyToday"), 0.1, 0.1,
      POWER_KWH, false, false};
  Protocol.InputRegisters[P307_EPV1_TOTAL] = sGrowattModbusReg_t{
      61,        0,     SIZE_32BIT, F("PV1EnergyTotal"), 0.1, 0.1,
      POWER_KWH, false, false};
  Protocol.InputRegisters[P307_EPV2_TODAY] = sGrowattModbusReg_t{
      63,        0,     SIZE_32BIT, F("PV2EnergyToday"), 0.1, 0.1,
      POWER_KWH, false, false};
  Protocol.InputRegisters[P307_EPV2_TOTAL] = sGrowattModbusReg_t{
      65,        0,     SIZE_32BIT, F("PV2EnergyTotal"), 0.1, 0.1,
      POWER_KWH, false, false};
  Protocol.InputRegisters[P307_EPV_TOTAL] = sGrowattModbusReg_t{
      91, 0, SIZE_32BIT, F("PVEnergyTotal"), 0.1, 0.1, POWER_KWH, false, false};

  Protocol.InputRegisters[P307_TEMP1] = sGrowattModbusReg_t{
      93,          0,    SIZE_16BIT, F("InverterTemperature"), 0.1, 0.1,
      TEMPERATURE, true, true};
  Protocol.InputRegisters[P307_TEMP2] = sGrowattModbusReg_t{
      94,          0,     SIZE_16BIT, F("TemperatureInsideIPM"), 0.1, 0.1,
      TEMPERATURE, false, false};
  Protocol.InputRegisters[P307_TEMP3] = sGrowattModbusReg_t{
      95,          0,     SIZE_16BIT, F("BoostTemperature"), 0.1, 0.1,
      TEMPERATURE, false, false};
  // FRAGMENT 2: END

  Protocol.InputFragmentCount = 2;
  Protocol.InputReadFragments[0] = sGrowattReadFragment_t{0, 50};
  Protocol.InputReadFragments[1] = sGrowattReadFragment_t{53, 43};

  // definition of holding registers
  Protocol.HoldingRegisterCount = P307_HOLDING_REGISTER_COUNT;

  // FRAGMENT 1: Active Power Rate
  Protocol.HoldingRegisters[P307_Active_P_Rate] = sGrowattModbusReg_t{
      3, 0, SIZE_16BIT, F("ActivePowerRate"), 1, 1, PERCENTAGE, true, false};

  // FRAGMENT 2: System Date/Time
  Protocol.HoldingRegisters[P307_H_SYSTEM_YEAR] = sGrowattModbusReg_t{
      45, 0, SIZE_16BIT, F("SystemYear"), 1, 1, NONE, false, false};
  Protocol.HoldingRegisters[P307_H_SYSTEM_MONTH] = sGrowattModbusReg_t{
      46, 0, SIZE_16BIT, F("SystemMonth"), 1, 1, NONE, false, false};
  Protocol.HoldingRegisters[P307_H_SYSTEM_DAY] = sGrowattModbusReg_t{
      47, 0, SIZE_16BIT, F("SystemDay"), 1, 1, NONE, false, false};
  Protocol.HoldingRegisters[P307_H_SYSTEM_HOUR] = sGrowattModbusReg_t{
      48, 0, SIZE_16BIT, F("SystemHour"), 1, 1, NONE, false, false};
  Protocol.HoldingRegisters[P307_H_SYSTEM_MINUTE] = sGrowattModbusReg_t{
      49, 0, SIZE_16BIT, F("SystemMinute"), 1, 1, NONE, false, false};
  Protocol.HoldingRegisters[P307_H_SYSTEM_SECOND] = sGrowattModbusReg_t{
      50, 0, SIZE_16BIT, F("SystemSecond"), 1, 1, NONE, false, false};

  // FRAGMENT 3: Export Limit (122-123 for protocol 3.07)
  Protocol.HoldingRegisters[P307_H_EXPORT_LIMIT_ENABLED] = sGrowattModbusReg_t{
      122, 0, SIZE_16BIT, F("ExportLimitFlag"), 1, 1, NONE, true, false};
  Protocol.HoldingRegisters[P307_H_EXPORT_LIMIT_VALUE] = sGrowattModbusReg_t{
      123,        0,    SIZE_16BIT, F("ExportLimitValue"), 0.1, 0.1,
      PERCENTAGE, true, false};

  Protocol.HoldingFragmentCount = 3;
  Protocol.HoldingReadFragments[0] =
      sGrowattReadFragment_t{3, 1};  // Active Power Rate
  Protocol.HoldingReadFragments[1] =
      sGrowattReadFragment_t{45, 6};  // Date/Time
  Protocol.HoldingReadFragments[2] =
      sGrowattReadFragment_t{122, 2};  // Export Limit (122-123)

  // definition of commands
  inverter.RegisterCommand("datetime/get", getDateTime307);
  inverter.RegisterCommand("datetime/set", updateDateTime307);

  inverter.RegisterCommand("power/get/activerate", getPowerActiveRate307);
  inverter.RegisterCommand("power/set/activerate", setPowerActiveRate307);

  inverter.RegisterCommand("export/enable", setExportEnable307);
  inverter.RegisterCommand("export/disable", setExportDisable307);

  Log.print(F("init_growatt307: input registers "));
  Log.print(Protocol.InputRegisterCount);
  Log.print(F(" holding registers "));
  Log.println(Protocol.HoldingFragmentCount);
}