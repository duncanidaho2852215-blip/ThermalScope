// FILE: ThermalScripts/5_Mission/MissionGameplay_ThermalKeybind.c
// PURPOSE: Client-side keybind listener for thermal/NV toggle.

modded class MissionGameplay
{
	override void OnUpdate(float timeslice)
	{
		super.OnUpdate(timeslice);

		if (!GetGame() || !GetGame().IsClient())
			return;

		Input input = GetGame().GetInput();
		if (!input)
			return;

		// Only custom input action (no UAToggleNVG fallback - conflicts with vanilla NVG)
		if (!input.LocalPress(THERMALSCOPE_INPUT_TOGGLE))
			return;

		PlayerBase player = PlayerBase.Cast(GetGame().GetPlayer());
		if (player)
			player.Frontera_RequestToggleThermal();
	}
}
