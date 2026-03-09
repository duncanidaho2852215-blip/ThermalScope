// FILE: ThermalScripts/4_World/DayZPlayerCameraBase.c
// PURPOSE:
//  - Apply Thermal or NV post-process overlay based on active mode.
//  - NVG compatible: scope THERMAL and NV modes work even with NVGs active.
//    When NVGs active, scope overlay takes priority (replaces NVG post-process).
//    When scope mode is OFF and NVGs active, NVGs work normally.
//  - NIGHTVISION mode also runs thermal entity scan — reduced green tint
//    so orange thermal highlighting remains visible through NV.

modded class DayZPlayerCameraBase
{
	protected int m_Frontera_LastAppliedMode;

	protected void Frontera_ClearOverlay()
	{
		if (m_Frontera_LastAppliedMode == ThermalScopeMode.OFF)
			return;

		int idx = PPEffects.Frontera_GetThermalOverlay();
		if (idx >= 0)
		{
			PPEffects.SetColorValue(idx, 0, 0, 0, 0, 0);
			PPEffects.SetEVValuePP(0);
			PPEffects.SetColorizationNV(0, 0, 0);
			PPEffects.SetNVParams(0.0, 0.0, 0.0, 0.0);
			PPEffects.UpdateColor();
		}

		m_Frontera_LastAppliedMode = ThermalScopeMode.OFF;
	}

	protected void Frontera_ApplyThermalOverlay()
	{
		// Thermal mode: warm amber tint + brightness boost so player SEES the mode is active.
		// Entity materials (orange/blue/grey) provide target highlighting on top of this.
		ThermalScopeConfigOverlay ov = ThermalScopeConfig.Get().overlay;
		int idx = PPEffects.Frontera_GetThermalOverlay();
		if (idx >= 0)
		{
			PPEffects.SetNVParams(0, 0, 0, 0);
			PPEffects.SetEVValuePP(ov.thermalEV);
			PPEffects.SetColorizationNV(0, 0, 0);
			PPEffects.SetColorValue(idx, ov.thermalTintR, ov.thermalTintG, ov.thermalTintB, 0.0, 0.20);
			PPEffects.UpdateColor();
		}

		m_Frontera_LastAppliedMode = ThermalScopeMode.THERMAL;
	}

	protected void Frontera_ApplyNVOverlay()
	{
		// Night Vision mode: green tint, brightness boost, grain
		ThermalScopeConfigOverlay ov = ThermalScopeConfig.Get().overlay;
		int idx = PPEffects.Frontera_GetThermalOverlay();
		if (idx >= 0)
		{
			PPEffects.SetColorValue(idx, ov.nvTintR, ov.nvTintG, ov.nvTintB, 0.0, 0.3);
			PPEffects.UpdateColor();
		}

		PPEffects.SetNVParams(ov.nvIntensity, ov.nvGrain, 0.0, 0.0);
		PPEffects.SetEVValuePP(ov.nvEV);
		PPEffects.SetColorizationNV(0.0, ov.nvColorG, 0.0);

		m_Frontera_LastAppliedMode = ThermalScopeMode.NIGHTVISION;
	}

	protected void Frontera_ApplyNVWithThermalOverlay()
	{
		// NV with thermal entity visibility:
		// - SetNVParams OFF: prevents engine NV shader from overriding entity materials
		// - SetColorizationNV OFF: same reason
		// - SetEVValuePP ON: general exposure boost
		// - SetColorValue: green tint overlay (additive, doesn't override materials)
		ThermalScopeConfigOverlay ov = ThermalScopeConfig.Get().overlay;
		int idx = PPEffects.Frontera_GetThermalOverlay();
		if (idx >= 0)
		{
			PPEffects.SetNVParams(0, 0, 0, 0);
			PPEffects.SetEVValuePP(ov.nvEV);
			PPEffects.SetColorizationNV(0, 0, 0);
			PPEffects.SetColorValue(idx, ov.nvTintR, ov.nvTintG + 0.03, ov.nvTintB, 0.0, 0.35);
			PPEffects.UpdateColor();
		}

		m_Frontera_LastAppliedMode = ThermalScopeMode.NIGHTVISION;
	}

	override void UpdateCameraNV(PlayerBase player)
	{
		if (!player)
		{
			super.UpdateCameraNV(player);
			Frontera_ClearOverlay();
			return;
		}

		// NVG interaction: Allow BOTH thermal and NV scope modes with NVGs active.
		// THERMAL: scope provides its own thermal view (overrides NVG green).
		// NV: scope's subtle NV overlay takes over (green + thermal entity highlighting).
		// OFF: NVGs work normally.
		if (player.IsNVGWorking())
		{
			int nvgMode = player.Frontera_GetOverlayMode();
			if (nvgMode == ThermalScopeMode.THERMAL)
			{
				// Thermal mode: skip NVG, apply thermal overlay
				Frontera_ApplyThermalOverlay();
				return;
			}
			if (nvgMode == ThermalScopeMode.NIGHTVISION)
			{
				// NV mode: scope's NV overlay replaces NVG (subtle green + thermal entities visible)
				Frontera_ApplyNVWithThermalOverlay();
				return;
			}
			// OFF: let NVGs work normally
			super.UpdateCameraNV(player);
			Frontera_ClearOverlay();
			return;
		}

		int mode = player.Frontera_GetOverlayMode();

		if (mode == ThermalScopeMode.THERMAL)
		{
			// Skip super — we handle visuals fully, no engine NV needed
			Frontera_ApplyThermalOverlay();
			return;
		}

		if (mode == ThermalScopeMode.NIGHTVISION)
		{
			// Skip super — prevents doubled NV green
			Frontera_ApplyNVWithThermalOverlay();
			return;
		}

		// OFF — let engine handle normally
		super.UpdateCameraNV(player);
		Frontera_ClearOverlay();
	}
}
