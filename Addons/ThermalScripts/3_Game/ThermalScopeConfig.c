// FILE: ThermalScripts/3_Game/ThermalScopeConfig.c
// PURPOSE: Server-configurable JSON config with RPC sync to clients.
// PATH: $profile:Mastr/ThermalScope/ThermalScopeConfig.json

class ThermalScopeConfigScanning
{
	float radiusMeters = 1100.0;
	float radiusAIMeters = 1100.0;
	float tickSeconds = 0.12;
	float refreshSeconds = 1.25;
	int   maxTargetsPerTick = 28;
}

class ThermalScopeConfigOcclusion
{
	float rayHitTargetEps = 0.45;
	float probeSideMeters = 0.22;
	float thickBumpDist = 3.0;
	float directHitEps = 1.0;
	int   hysteresisTicks = 2;
	float terrainYEps = 0.20;
}

class ThermalScopeConfigHeatFade
{
	float staleSec = 4.0;
	float deadStaleSec = 1.75;
	float deadDecayMult = 2.5;
	float itemStaleSec = 0.85;
	float heatStage1 = 1.0;
	float heatStage2 = 2.0;
	float heatStage3 = 3.0;
}

class ThermalScopeConfigAutoZoom
{
	bool  enabled = true;
	float stepDelayMin = 0.04;
	float stepDelayMax = 0.10;
	float lockonDelay = 0.36;
	float releaseDelay = 3.0;
}

class ThermalScopeConfigFeatures
{
	bool  xrayMode = true;
	bool  debugEnabled = false;
	bool  requiresBattery = true;
	float energyUsagePerSecond = 0.01;
}

class ThermalScopeConfigSway
{
	float weightScaler = 0.07;
}

class ThermalScopeConfigOverlay
{
	float thermalTintR = 0.12;
	float thermalTintG = 0.06;
	float thermalTintB = 0.0;
	float thermalEV = 1.5;
	float nvTintR = 0.0;
	float nvTintG = 0.15;
	float nvTintB = 0.0;
	float nvEV = 3.5;
	float nvIntensity = 1.0;
	float nvGrain = 0.08;
	float nvColorG = 0.35;
}

class ThermalScopeConfig
{
	int version = 1;
	ref ThermalScopeConfigScanning   scanning;
	ref ThermalScopeConfigOcclusion  occlusion;
	ref ThermalScopeConfigHeatFade   heatFade;
	ref ThermalScopeConfigAutoZoom   autoZoom;
	ref ThermalScopeConfigFeatures   features;
	ref ThermalScopeConfigSway       sway;
	ref ThermalScopeConfigOverlay    overlay;

	// ── Singleton ──
	private static ref ThermalScopeConfig s_Instance;

	static ThermalScopeConfig Get()
	{
		if (!s_Instance)
			s_Instance = new ThermalScopeConfig();
		return s_Instance;
	}

	void ThermalScopeConfig()
	{
		scanning  = new ThermalScopeConfigScanning();
		occlusion = new ThermalScopeConfigOcclusion();
		heatFade  = new ThermalScopeConfigHeatFade();
		autoZoom  = new ThermalScopeConfigAutoZoom();
		features  = new ThermalScopeConfigFeatures();
		sway      = new ThermalScopeConfigSway();
		overlay   = new ThermalScopeConfigOverlay();
	}

	// ── RPC Serialization ──
	void WriteToRPC(ScriptRPC rpc)
	{
		// scanning
		rpc.Write(scanning.radiusMeters);
		rpc.Write(scanning.radiusAIMeters);
		rpc.Write(scanning.tickSeconds);
		rpc.Write(scanning.refreshSeconds);
		rpc.Write(scanning.maxTargetsPerTick);
		// occlusion
		rpc.Write(occlusion.rayHitTargetEps);
		rpc.Write(occlusion.probeSideMeters);
		rpc.Write(occlusion.thickBumpDist);
		rpc.Write(occlusion.directHitEps);
		rpc.Write(occlusion.hysteresisTicks);
		rpc.Write(occlusion.terrainYEps);
		// heatFade
		rpc.Write(heatFade.staleSec);
		rpc.Write(heatFade.deadStaleSec);
		rpc.Write(heatFade.deadDecayMult);
		rpc.Write(heatFade.itemStaleSec);
		rpc.Write(heatFade.heatStage1);
		rpc.Write(heatFade.heatStage2);
		rpc.Write(heatFade.heatStage3);
		// autoZoom
		rpc.Write(autoZoom.enabled);
		rpc.Write(autoZoom.stepDelayMin);
		rpc.Write(autoZoom.stepDelayMax);
		rpc.Write(autoZoom.lockonDelay);
		rpc.Write(autoZoom.releaseDelay);
		// features
		rpc.Write(features.xrayMode);
		rpc.Write(features.debugEnabled);
		rpc.Write(features.requiresBattery);
		rpc.Write(features.energyUsagePerSecond);
		// sway
		rpc.Write(sway.weightScaler);
		// overlay
		rpc.Write(overlay.thermalTintR);
		rpc.Write(overlay.thermalTintG);
		rpc.Write(overlay.thermalTintB);
		rpc.Write(overlay.thermalEV);
		rpc.Write(overlay.nvTintR);
		rpc.Write(overlay.nvTintG);
		rpc.Write(overlay.nvTintB);
		rpc.Write(overlay.nvEV);
		rpc.Write(overlay.nvIntensity);
		rpc.Write(overlay.nvGrain);
		rpc.Write(overlay.nvColorG);
	}

	bool ReadFromRPC(ParamsReadContext ctx)
	{
		// scanning
		if (!ctx.Read(scanning.radiusMeters)) return false;
		if (!ctx.Read(scanning.radiusAIMeters)) return false;
		if (!ctx.Read(scanning.tickSeconds)) return false;
		if (!ctx.Read(scanning.refreshSeconds)) return false;
		if (!ctx.Read(scanning.maxTargetsPerTick)) return false;
		// occlusion
		if (!ctx.Read(occlusion.rayHitTargetEps)) return false;
		if (!ctx.Read(occlusion.probeSideMeters)) return false;
		if (!ctx.Read(occlusion.thickBumpDist)) return false;
		if (!ctx.Read(occlusion.directHitEps)) return false;
		if (!ctx.Read(occlusion.hysteresisTicks)) return false;
		if (!ctx.Read(occlusion.terrainYEps)) return false;
		// heatFade
		if (!ctx.Read(heatFade.staleSec)) return false;
		if (!ctx.Read(heatFade.deadStaleSec)) return false;
		if (!ctx.Read(heatFade.deadDecayMult)) return false;
		if (!ctx.Read(heatFade.itemStaleSec)) return false;
		if (!ctx.Read(heatFade.heatStage1)) return false;
		if (!ctx.Read(heatFade.heatStage2)) return false;
		if (!ctx.Read(heatFade.heatStage3)) return false;
		// autoZoom
		if (!ctx.Read(autoZoom.enabled)) return false;
		if (!ctx.Read(autoZoom.stepDelayMin)) return false;
		if (!ctx.Read(autoZoom.stepDelayMax)) return false;
		if (!ctx.Read(autoZoom.lockonDelay)) return false;
		if (!ctx.Read(autoZoom.releaseDelay)) return false;
		// features
		if (!ctx.Read(features.xrayMode)) return false;
		if (!ctx.Read(features.debugEnabled)) return false;
		if (!ctx.Read(features.requiresBattery)) return false;
		if (!ctx.Read(features.energyUsagePerSecond)) return false;
		// sway
		if (!ctx.Read(sway.weightScaler)) return false;
		// overlay
		if (!ctx.Read(overlay.thermalTintR)) return false;
		if (!ctx.Read(overlay.thermalTintG)) return false;
		if (!ctx.Read(overlay.thermalTintB)) return false;
		if (!ctx.Read(overlay.thermalEV)) return false;
		if (!ctx.Read(overlay.nvTintR)) return false;
		if (!ctx.Read(overlay.nvTintG)) return false;
		if (!ctx.Read(overlay.nvTintB)) return false;
		if (!ctx.Read(overlay.nvEV)) return false;
		if (!ctx.Read(overlay.nvIntensity)) return false;
		if (!ctx.Read(overlay.nvGrain)) return false;
		if (!ctx.Read(overlay.nvColorG)) return false;
		return true;
	}

	// ── File I/O ──
	static const string CONFIG_DIR  = "$profile:Mastr";
	static const string CONFIG_DIR2 = "$profile:Mastr/ThermalScope";
	static const string CONFIG_PATH = "$profile:Mastr/ThermalScope/ThermalScopeConfig.json";

	static void ServerLoad()
	{
		if (!FileExist(CONFIG_DIR))
			MakeDirectory(CONFIG_DIR);
		if (!FileExist(CONFIG_DIR2))
			MakeDirectory(CONFIG_DIR2);

		ThermalScopeConfig cfg;

		if (FileExist(CONFIG_PATH))
		{
			cfg = new ThermalScopeConfig();
			JsonFileLoader<ThermalScopeConfig>.JsonLoadFile(CONFIG_PATH, cfg);
			Print(THERMALSCOPE_LOG_PREFIX + " Config loaded from " + CONFIG_PATH);
		}
		else
		{
			cfg = new ThermalScopeConfig();
			JsonFileLoader<ThermalScopeConfig>.JsonSaveFile(CONFIG_PATH, cfg);
			Print(THERMALSCOPE_LOG_PREFIX + " Default config created at " + CONFIG_PATH);
		}

		s_Instance = cfg;
	}

	static void SendToClient(Object player, PlayerIdentity identity)
	{
		if (!s_Instance || !player) return;

		ScriptRPC rpc = new ScriptRPC();
		s_Instance.WriteToRPC(rpc);
		rpc.Send(player, THERMALSCOPE_RPC_CONFIG, true, identity);
	}

	static bool ReceiveFromRPC(ParamsReadContext ctx)
	{
		ThermalScopeConfig cfg = new ThermalScopeConfig();
		if (!cfg.ReadFromRPC(ctx))
		{
			Print(THERMALSCOPE_LOG_PREFIX + " Failed to read config from RPC");
			return false;
		}

		s_Instance = cfg;
		Print(THERMALSCOPE_LOG_PREFIX + " Config received from server");
		return true;
	}
}
