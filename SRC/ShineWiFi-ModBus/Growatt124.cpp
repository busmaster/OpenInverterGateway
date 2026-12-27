#include "Arduino.h"

#include "Config.h"
#include "Growatt.h"
#include "Growatt124.h"
#include <TLog.h>

std::tuple<bool, String> getDateTime(const JsonDocument& req, JsonDocument& res,
                                     Growatt& inverter) {
  String respStr;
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
  year = 2023;
  month = 06;
  day = 22;
  hour = 18;
  minute = 30;
  second = 15;
  bool success = true;
#endif

  if (success) {
    char buf[30];
    snprintf(buf, sizeof(buf), "%04hu-%02hu-%02hu %02hu:%02hu:%02hu", year,
             month, day, hour, minute, second);
    res["value"] = buf;
    return std::make_tuple(true, "Successfully read date/time");
  } else {
    return std::make_tuple(false, "Failed to read date/time");
  }
};

std::tuple<bool, String> updateDateTime(const JsonDocument& req,
                                        JsonDocument& res, Growatt& inverter) {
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

std::tuple<bool, String> getPowerActiveRate(const JsonDocument& req,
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

std::tuple<bool, String> setPowerActiveRate(const JsonDocument& req,
                                            JsonDocument& res,
                                            Growatt& inverter) {
  if (!req.containsKey("value")) {
    return std::make_tuple(false, "'value' field is required");
  }

  uint16_t value = req["value"].as<uint16_t>();

  if (!((value >= 0 && value <= 100) || value == 255)) {
    return std::make_tuple(false, "'value' field not in range");
  }

#if SIMULATE_INVERTER != 1
  if (!inverter.WriteHoldingReg(3, value)) {
    return std::make_tuple(false, "Failed to write active rate");
  }
#endif

  return std::make_tuple(true, "Successfully updated active rate");
};

std::tuple<bool, String> setExportEnable(const JsonDocument& req,
                                         JsonDocument& res, Growatt& inverter) {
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

std::tuple<bool, String> setExportDisable(const JsonDocument& req,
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

// NOTE: my inverter (SPH4-10KTL3 BH-UP) only manages to read 64 registers in
// one read!
void init_growatt124(sProtocolDefinition_t& Protocol, Growatt& inverter) {
  // definition of input registers
  Protocol.InputRegisterCount = P124_INPUT_REGISTER_COUNT;
  // address, value, size, name, multiplier, unit, frontend, plot
  // FRAGMENT 1: BEGIN
  Protocol.InputRegisters[P124_I_STATUS] = sGrowattModbusReg_t{
      0, 0, SIZE_16BIT, F("InverterStatus"), 1, 1, NONE, true, false};
  Protocol.InputRegisters[P124_INPUT_POWER] = sGrowattModbusReg_t{
      1, 0, SIZE_32BIT, F("InputPower"), 0.1, 0.1, POWER_W, true, true};

  Protocol.InputRegisters[P124_PV1_VOLTAGE] = sGrowattModbusReg_t{
      3, 0, SIZE_16BIT, F("PV1Voltage"), 0.1, 0.1, VOLTAGE, false, false};
  Protocol.InputRegisters[P124_PV1_CURRENT] = sGrowattModbusReg_t{
      4, 0, SIZE_16BIT, F("PV1InputCurrent"), 0.1, 0.1, CURRENT, false, false};
  Protocol.InputRegisters[P124_PV1_POWER] = sGrowattModbusReg_t{
      5, 0, SIZE_32BIT, F("PV1InputPower"), 0.1, 0.1, POWER_W, false, false};
  Protocol.InputRegisters[P124_PV2_VOLTAGE] = sGrowattModbusReg_t{
      7, 0, SIZE_16BIT, F("PV2Voltage"), 0.1, 0.1, VOLTAGE, false, false};
  Protocol.InputRegisters[P124_PV2_CURRENT] = sGrowattModbusReg_t{
      8, 0, SIZE_16BIT, F("PV2InputCurrent"), 0.1, 0.1, CURRENT, false, false};
  Protocol.InputRegisters[P124_PV2_POWER] = sGrowattModbusReg_t{
      9, 0, SIZE_32BIT, F("PV2InputPower"), 0.1, 0.1, POWER_W, false, false};

  Protocol.InputRegisters[P124_PAC] = sGrowattModbusReg_t{
      35, 0, SIZE_32BIT_S, F("OutputPower"), 0.1, 0.1, POWER_W, true, true};
  Protocol.InputRegisters[P124_FAC] = sGrowattModbusReg_t{
      37,        0,     SIZE_16BIT, F("GridFrequency"), 0.01, 0.01,
      FREQUENCY, false, false};

  Protocol.InputRegisters[P124_VAC1] = sGrowattModbusReg_t{
      38,      0,     SIZE_16BIT, F("L1ThreePhaseGridVoltage"), 0.1, 0.1,
      VOLTAGE, false, false};
  Protocol.InputRegisters[P124_IAC1] = sGrowattModbusReg_t{
      39,      0,     SIZE_16BIT, F("L1ThreePhaseGridOutputCurrent"), 0.1, 0.1,
      CURRENT, false, false};
  Protocol.InputRegisters[P124_PAC1] = sGrowattModbusReg_t{
      40, 0,     SIZE_32BIT, F("L1ThreePhaseGridOutputPower"), 0.1, 0.1,
      VA, false, false};
  Protocol.InputRegisters[P124_VAC2] = sGrowattModbusReg_t{
      42,      0,     SIZE_16BIT, F("L2ThreePhaseGridVoltage"), 0.1, 0.1,
      VOLTAGE, false, false};
  Protocol.InputRegisters[P124_IAC2] = sGrowattModbusReg_t{
      43,      0,     SIZE_16BIT, F("L2ThreePhaseGridOutputCurrent"), 0.1, 0.1,
      CURRENT, false, false};
  Protocol.InputRegisters[P124_PAC2] = sGrowattModbusReg_t{
      44, 0,     SIZE_32BIT, F("L2ThreePhaseGridOutputPower"), 0.1, 0.1,
      VA, false, false};
  Protocol.InputRegisters[P124_VAC3] = sGrowattModbusReg_t{
      46,      0,     SIZE_16BIT, F("L3ThreePhaseGridVoltage"), 0.1, 0.1,
      VOLTAGE, false, false};
  Protocol.InputRegisters[P124_IAC3] = sGrowattModbusReg_t{
      47,      0,     SIZE_16BIT, F("L3ThreePhaseGridOutputCurrent"), 0.1, 0.1,
      CURRENT, false, false};
  Protocol.InputRegisters[P124_PAC3] = sGrowattModbusReg_t{
      48, 0,     SIZE_32BIT, F("L3ThreePhaseGridOutputPower"), 0.1, 0.1,
      VA, false, false};
  // FRAGMENT 1: END

  // FRAGMENT 2: BEGIN
  Protocol.InputRegisters[P124_EAC_TODAY] = sGrowattModbusReg_t{
      53,        0,    SIZE_32BIT, F("TodayGenerateEnergy"), 0.1, 0.1,
      POWER_KWH, true, false};
  Protocol.InputRegisters[P124_EAC_TOTAL] = sGrowattModbusReg_t{
      55,        0,    SIZE_32BIT, F("TotalGenerateEnergy"), 0.1, 0.1,
      POWER_KWH, true, false};
  Protocol.InputRegisters[P124_TIME_TOTAL] = sGrowattModbusReg_t{
      57, 0, SIZE_32BIT, F("TWorkTimeTotal"), 0.5, 1, SECONDS, false, false};

  Protocol.InputRegisters[P124_EPV1_TODAY] = sGrowattModbusReg_t{
      59,        0,     SIZE_32BIT, F("PV1EnergyToday"), 0.1, 0.1,
      POWER_KWH, false, false};
  Protocol.InputRegisters[P124_EPV1_TOTAL] = sGrowattModbusReg_t{
      61,        0,     SIZE_32BIT, F("PV1EnergyTotal"), 0.1, 0.1,
      POWER_KWH, false, false};
  Protocol.InputRegisters[P124_EPV2_TODAY] = sGrowattModbusReg_t{
      63,        0,     SIZE_32BIT, F("PV2EnergyToday"), 0.1, 0.1,
      POWER_KWH, false, false};
  Protocol.InputRegisters[P124_EPV2_TOTAL] = sGrowattModbusReg_t{
      65,        0,     SIZE_32BIT, F("PV2EnergyTotal"), 0.1, 0.1,
      POWER_KWH, false, false};
  Protocol.InputRegisters[P124_EPV_TOTAL] = sGrowattModbusReg_t{
      91, 0, SIZE_32BIT, F("PVEnergyTotal"), 0.1, 0.1, POWER_KWH, false, false};

  Protocol.InputRegisters[P124_TEMP1] = sGrowattModbusReg_t{
      93,          0,    SIZE_16BIT, F("InverterTemperature"), 0.1, 0.1,
      TEMPERATURE, true, true};
  Protocol.InputRegisters[P124_TEMP2] = sGrowattModbusReg_t{
      94,          0,     SIZE_16BIT, F("TemperatureInsideIPM"), 0.1, 0.1,
      TEMPERATURE, false, false};
  Protocol.InputRegisters[P124_TEMP3] = sGrowattModbusReg_t{
      95,          0,     SIZE_16BIT, F("BoostTemperature"), 0.1, 0.1,
      TEMPERATURE, false, false};
  // FRAGMENT 2: END

  Protocol.InputFragmentCount = 2;
  Protocol.InputReadFragments[0] = sGrowattReadFragment_t{0, 50};
  Protocol.InputReadFragments[1] = sGrowattReadFragment_t{53, 43};

  // definition of holding registers
  Protocol.HoldingRegisterCount = 1;

  // FRAGMENT 1: BEGIN
  Protocol.HoldingRegisters[P124_Active_P_Rate] = sGrowattModbusReg_t{
      3, 0, SIZE_16BIT, F("ActivePowerRate"), 1, 1, PERCENTAGE, true, false};
  // FRAGMENT 1: END

  Protocol.HoldingFragmentCount = 1;
  Protocol.HoldingReadFragments[0] = sGrowattReadFragment_t{3, 1};

  // definition of commands
  inverter.RegisterCommand("datetime/get", getDateTime);
  inverter.RegisterCommand("datetime/set", updateDateTime);

  inverter.RegisterCommand("power/get/activerate", getPowerActiveRate);
  inverter.RegisterCommand("power/set/activerate", setPowerActiveRate);

  inverter.RegisterCommand("export/enable", setExportEnable);
  inverter.RegisterCommand("export/disable", setExportDisable);

  Log.print(F("init_growatt124: input registers "));
  Log.print(Protocol.InputRegisterCount);
  Log.print(F(" holding registers "));
  Log.println(Protocol.HoldingFragmentCount);
}
