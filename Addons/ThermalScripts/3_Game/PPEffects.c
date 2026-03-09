// FILE: ThermalScripts/3_Game/PPEffects.c
// PURPOSE:
//  - Provide a safe, lazy-registered color effect slot for Thermal overlay
//  - DO NOT override PPEffects.Init() (static + super is invalid + breaks mod compatibility)

modded class PPEffects
{
	// Our overlay effect index (lazy init)
	static int m_Frontera_ThermalOverlay = -1;

	// Returns a valid color effect index, registering it on first use.
	static int Frontera_GetThermalOverlay()
	{
		if (m_Frontera_ThermalOverlay < 0)
		{
			// RegisterColorEffect() is a static method of PPEffects
			m_Frontera_ThermalOverlay = RegisterColorEffect();
		}

		return m_Frontera_ThermalOverlay;
	}
}
