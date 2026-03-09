// FILE: ThermalScripts/4_World/SwayOverride.c
// PURPOSE: Reduce scope sway ONLY when looking through ThermalScope.
// Overrides vanilla CalculateWeight() — applies sway reduction multiplier
// from server config when thermal scope view is active.
// No global sway changes — other weapons/optics remain vanilla.

modded class DayZPlayerImplementAiming
{
	protected float CalculateWeight(int stance_index, float current_stamina, float camera_sway_modifier, bool holding_breath)
	{
		float weight = super.CalculateWeight(stance_index, current_stamina, camera_sway_modifier, holding_breath);

		// Reduce sway only when player is looking through thermal scope
		if (m_PlayerPb && m_PlayerPb.Frontera_GetThermalScopeView())
		{
			weight *= ThermalScopeConfig.Get().sway.weightScaler;
		}

		return weight;
	}
}
