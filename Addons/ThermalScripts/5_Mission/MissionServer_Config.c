// FILE: ThermalScripts/5_Mission/MissionServer_Config.c
// PURPOSE: Load config from JSON at server start, send to clients on connect.

modded class MissionServer
{
	override void OnInit()
	{
		super.OnInit();

		ThermalScopeConfig.ServerLoad();
		DayZPlayerImplement.Frontera_ApplyConfig();
	}

	override void InvokeOnConnect(PlayerBase player, PlayerIdentity identity)
	{
		super.InvokeOnConnect(player, identity);

		if (identity && player)
			ThermalScopeConfig.SendToClient(player, identity);
	}
}
