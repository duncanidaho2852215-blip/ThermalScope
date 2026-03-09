// FILE: ThermalScripts/3_Game/ThermalScope_Constants.c
// PURPOSE: Shared constants for ThermalScope keybind + RPC + mode enum.

// Scope mode enum (tri-state toggle)
// OFF -> THERMAL -> NIGHTVISION -> OFF
enum ThermalScopeMode
{
	OFF = 0,
	THERMAL = 1,
	NIGHTVISION = 2
};

// Input action name (must match inputs.xml)
static const string THERMALSCOPE_INPUT_TOGGLE = "UAThermalScopeToggle";

// RPC IDs (keep <= 32767 to avoid wrap issues)
static const int THERMALSCOPE_RPC_TOGGLE = 25001;
static const int THERMALSCOPE_RPC_CONFIG = 25002;

// Standard log prefix for debugging
static const string THERMALSCOPE_LOG_PREFIX = "[ThermalScope]";

// Mode display names for HUD messages
static const string THERMALSCOPE_MODE_NAME_OFF = "OFF";
static const string THERMALSCOPE_MODE_NAME_THERMAL = "Thermal Vision ON";
static const string THERMALSCOPE_MODE_NAME_NV = "Night Vision ON";

// Helper: cycle to next mode
static int ThermalScopeMode_Next(int current)
{
	return (current + 1) % 3;
}

// Helper: mode display name
static string ThermalScopeMode_Name(int mode)
{
	switch (mode)
	{
		case ThermalScopeMode.THERMAL:      return THERMALSCOPE_MODE_NAME_THERMAL;
		case ThermalScopeMode.NIGHTVISION:  return THERMALSCOPE_MODE_NAME_NV;
		default:                            return THERMALSCOPE_MODE_NAME_OFF;
	}

	return THERMALSCOPE_MODE_NAME_OFF;
}
