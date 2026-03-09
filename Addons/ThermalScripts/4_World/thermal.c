// FILE: ThermalScripts/4_World/Thermal.c
// NOTE: m_RaycastResults must be set<Object> as required by DayZPhysics.RaycastRV
// FIX: Added better null checks and safety guards
// FIX: Improved entity detection and material application

modded class DayZPlayerImplement
{
	// Textures — direct view
	static const string TH_TEX_ORANGE = "ThermalAssets\\Scopes\\Orange.paa";
	static const string TH_TEX_GREY   = "ThermalAssets\\Scopes\\Grey.paa";
	// Textures — xray (behind wall): procedural so no .paa files needed
	static const string TH_TEX_GREEN  = "#(argb,8,8,3)color(0.1,0.8,0.1,1.0,co)";
	static const string TH_TEX_YELLOW = "#(argb,8,8,3)color(0.9,0.8,0.1,1.0,co)";

	// Materials (heat stages 0..3: 100% / 60% / 30% / 10%)
	static const string TH_MAT_ORANGE_100 = "ThermalAssets\\Thermals\\Thermal_Orange_100.rvmat";
	static const string TH_MAT_ORANGE_60  = "ThermalAssets\\Thermals\\Thermal_Orange_60.rvmat";
	static const string TH_MAT_ORANGE_30  = "ThermalAssets\\Thermals\\Thermal_Orange_30.rvmat";
	static const string TH_MAT_ORANGE_10  = "ThermalAssets\\Thermals\\Thermal_Orange_10.rvmat";

	static const string TH_MAT_GREEN_100 = "ThermalAssets\\Thermals\\Thermal_Green_100.rvmat";
	static const string TH_MAT_GREEN_60  = "ThermalAssets\\Thermals\\Thermal_Green_60.rvmat";
	static const string TH_MAT_GREEN_30  = "ThermalAssets\\Thermals\\Thermal_Green_30.rvmat";
	static const string TH_MAT_GREEN_10  = "ThermalAssets\\Thermals\\Thermal_Green_10.rvmat";

	static const string TH_MAT_GREY_100   = "ThermalAssets\\Thermals\\Thermal_Grey_100.rvmat";

	static const string TH_TEX_BLUE  = "ThermalAssets\\Scopes\\Blue.paa";

	static const string TH_MAT_BLUE_100 = "ThermalAssets\\Thermals\\Thermal_Blue_100.rvmat";
	static const string TH_MAT_BLUE_60  = "ThermalAssets\\Thermals\\Thermal_Blue_60.rvmat";
	static const string TH_MAT_BLUE_30  = "ThermalAssets\\Thermals\\Thermal_Blue_30.rvmat";
	static const string TH_MAT_BLUE_10  = "ThermalAssets\\Thermals\\Thermal_Blue_10.rvmat";

	static const string TH_MAT_BLUE_XRAY_100 = "ThermalAssets\\Scopes\\Glow_Blue_Xray_100.rvmat";
	static const string TH_MAT_BLUE_XRAY_60  = "ThermalAssets\\Scopes\\Glow_Blue_Xray_60.rvmat";
	static const string TH_MAT_BLUE_XRAY_30  = "ThermalAssets\\Scopes\\Glow_Blue_Xray_30.rvmat";
	static const string TH_MAT_BLUE_XRAY_10  = "ThermalAssets\\Scopes\\Glow_Blue_Xray_10.rvmat";
	static const string TH_MAT_BLUE_XRAY_OCC = "ThermalAssets\\Scopes\\Glow_Blue_Xray_Occluded.rvmat";


	// Optional X-Ray mode (renders through walls) - NOT recommended for anti-wallhack servers.
	// Set to true only if you intentionally want wallhack-like behaviour.
	static bool TH_XRAY_MODE = true;               // configurable via server JSON
	static bool TH_DEBUG_ENABLED = false;           // configurable via server JSON

	static const string TH_MAT_ORANGE_XRAY_100 = "ThermalAssets\\Scopes\\Glow_Xray_100.rvmat";
	static const string TH_MAT_ORANGE_XRAY_60  = "ThermalAssets\\Scopes\\Glow_Xray_60.rvmat";
	static const string TH_MAT_ORANGE_XRAY_30  = "ThermalAssets\\Scopes\\Glow_Xray_30.rvmat";
	static const string TH_MAT_ORANGE_XRAY_10  = "ThermalAssets\\Scopes\\Glow_Xray_10.rvmat";
	static const string TH_MAT_ORANGE_XRAY_OCC = "ThermalAssets\\Scopes\\Glow_Xray_Occluded.rvmat";

	static const string TH_MAT_GREY_XRAY_100   = "ThermalAssets\\Scopes\\Glow_Grey_Xray_100.rvmat";
	static const string TH_MAT_GREY_XRAY_60    = "ThermalAssets\\Scopes\\Glow_Grey_Xray_60.rvmat";
	static const string TH_MAT_GREY_XRAY_30    = "ThermalAssets\\Scopes\\Glow_Grey_Xray_30.rvmat";
	static const string TH_MAT_GREY_XRAY_10    = "ThermalAssets\\Scopes\\Glow_Grey_Xray_10.rvmat";
	static const string TH_MAT_GREY_XRAY_OCC   = "ThermalAssets\\Scopes\\Glow_Grey_Xray_Occluded.rvmat";
	static const string TH_MAT_GREY_60    = "ThermalAssets\\Thermals\\Thermal_Grey_60.rvmat";
	static const string TH_MAT_GREY_30    = "ThermalAssets\\Thermals\\Thermal_Grey_30.rvmat";
	static const string TH_MAT_GREY_10    = "ThermalAssets\\Thermals\\Thermal_Grey_10.rvmat";

	// Scan / performance — all configurable via server JSON
	static float TH_RADIUS_METERS              = 1100.0;
	static float TH_RADIUS_AI_METERS           = 1100.0;
	static float TH_TICK_SECONDS               = 0.12;
	static float TH_REFRESH_SECONDS            = 1.25;
	static int   TH_MAX_TARGETS_PER_TICK_HARD  = 28;

	// Raycast tuning
	static float TH_RAY_HIT_TARGET_EPS = 0.45;
	static float TH_PROBE_SIDE_METERS  = 0.22;
	static float TH_THICK_BUMP_DIST    = 3.00;
	static float TH_DIRECT_HIT_EPS     = 1.0;

	// Auto-zoom: automatic magnification when aiming at a living entity
	static bool  TH_AUTOZOOM_ENABLED           = true;
	static float TH_AUTOZOOM_STEP_DELAY_MIN    = 0.04;
	static float TH_AUTOZOOM_STEP_DELAY_MAX    = 0.10;
	static float TH_AUTOZOOM_LOCKON_DELAY      = 0.36;
	static float TH_AUTOZOOM_RELEASE_DELAY     = 3.00;

	// Terrain hard-block
	static float TH_TERRAIN_Y_EPS       = 0.20;

	// Fade tuning
	static float TH_STALE_SEC          = 4.00;
	static float TH_DEAD_STALE_SEC     = 1.75;
	static float TH_DEAD_DECAY_MULT    = 2.50;

	static float TH_HEAT_STAGE_1 = 1.00;
	static float TH_HEAT_STAGE_2 = 2.00;
	static float TH_HEAT_STAGE_3 = 3.00;

	static float TH_ITEM_STALE_SEC = 0.85;

	// Runtime state
	protected bool m_ThermalLoopRunning;          // timer running while in scope view
	protected bool m_ThermalEffectEnabled;        // highlight enabled (battery ON)
	protected int m_Frontera_ActiveScopeMode;     // current mode for material selection (NV→green)
	protected ref Timer m_ThermalTimer;
	protected float m_NextRefreshTime;

	protected ItemOptics m_Frontera_ThermalOpticRef;

	protected ref array<Object>    m_Candidates;
	protected ref array<CargoBase> m_CandidatesProxy;

	protected ref array<Object>    m_QueryObjects;
	protected ref array<CargoBase> m_QueryProxy;

	protected ref array<Object> m_AppliedObj;
	protected ref array<float>  m_LastSeenTime;
	protected ref array<int>    m_OcclOffset;
	protected ref array<int>    m_LastAppliedStage;
	protected ref array<int>    m_PendingOcclOffset;   // hysteresis: candidate offset
	protected ref array<int>    m_PendingOcclTicks;    // hysteresis: consecutive ticks seen

	// Ticks a new occlusion state must persist before being committed (0.12s per tick).
	// Must be > 2 to prevent boundary flickering at ~0.5s cycle (2-pair oscillation at 0.12s ticks).
	static int TH_OCCL_HYSTERESIS_TICKS = 2; // category transitions need 2 consecutive same-category scans

	protected int m_ScanIndex;
	protected int m_DiagCount; // DIAGNOSTIC: limit .rpt output to first N detections

	// RaycastRV requires set<Object> - this is correct!
	protected ref set<Object> m_RaycastResults;

	// Rangefinder display
	ref Widget m_RFRoot;
	TextWidget m_RFText;
	bool m_RFInitFailed;

	// Auto-zoom runtime state
	protected bool  m_AutoZoom_HasTarget;
	protected float m_AutoZoom_TargetSince;    // NowSec() when target first detected in center
	protected float m_AutoZoom_LostSince;      // NowSec() when target was last lost from center
	protected float m_AutoZoom_LastStepTime;   // NowSec() when zoom was last stepped

	// ── Apply server config to static vars ──
	static void Frontera_ApplyConfig()
	{
		ThermalScopeConfig cfg = ThermalScopeConfig.Get();

		TH_XRAY_MODE                  = cfg.features.xrayMode;
		TH_DEBUG_ENABLED              = cfg.features.debugEnabled;

		TH_RADIUS_METERS              = cfg.scanning.radiusMeters;
		TH_RADIUS_AI_METERS           = cfg.scanning.radiusAIMeters;
		TH_TICK_SECONDS               = cfg.scanning.tickSeconds;
		TH_REFRESH_SECONDS            = cfg.scanning.refreshSeconds;
		TH_MAX_TARGETS_PER_TICK_HARD  = cfg.scanning.maxTargetsPerTick;

		TH_RAY_HIT_TARGET_EPS         = cfg.occlusion.rayHitTargetEps;
		TH_PROBE_SIDE_METERS          = cfg.occlusion.probeSideMeters;
		TH_THICK_BUMP_DIST            = cfg.occlusion.thickBumpDist;
		TH_DIRECT_HIT_EPS             = cfg.occlusion.directHitEps;
		TH_OCCL_HYSTERESIS_TICKS      = cfg.occlusion.hysteresisTicks;
		TH_TERRAIN_Y_EPS              = cfg.occlusion.terrainYEps;

		TH_AUTOZOOM_ENABLED           = cfg.autoZoom.enabled;
		TH_AUTOZOOM_STEP_DELAY_MIN    = cfg.autoZoom.stepDelayMin;
		TH_AUTOZOOM_STEP_DELAY_MAX    = cfg.autoZoom.stepDelayMax;
		TH_AUTOZOOM_LOCKON_DELAY      = cfg.autoZoom.lockonDelay;
		TH_AUTOZOOM_RELEASE_DELAY     = cfg.autoZoom.releaseDelay;

		TH_STALE_SEC                  = cfg.heatFade.staleSec;
		TH_DEAD_STALE_SEC             = cfg.heatFade.deadStaleSec;
		TH_DEAD_DECAY_MULT            = cfg.heatFade.deadDecayMult;
		TH_HEAT_STAGE_1               = cfg.heatFade.heatStage1;
		TH_HEAT_STAGE_2               = cfg.heatFade.heatStage2;
		TH_HEAT_STAGE_3               = cfg.heatFade.heatStage3;
		TH_ITEM_STALE_SEC             = cfg.heatFade.itemStaleSec;

		Print(THERMALSCOPE_LOG_PREFIX + " Config applied to thermal parameters");
	}

protected bool IsInfectedLike(Object o)
{
    if (!o) return false;

    DayZInfected zi;
    if (Class.CastTo(zi, o))
        return true;

    string tn = o.GetType();
    tn.ToLower();
    if (tn.IndexOf("infected") >= 0) return true;
    if (tn.IndexOf("zombie") >= 0) return true;
    if (tn.IndexOf("zmb") >= 0) return true;

    return false;
}

protected void EnsureArrays()
	{
		if (!m_Candidates)      m_Candidates      = new array<Object>;
		if (!m_CandidatesProxy) m_CandidatesProxy = new array<CargoBase>;

		if (!m_QueryObjects)    m_QueryObjects    = new array<Object>;
		if (!m_QueryProxy)      m_QueryProxy      = new array<CargoBase>;

		if (!m_AppliedObj)         m_AppliedObj         = new array<Object>;
		if (!m_LastSeenTime)       m_LastSeenTime       = new array<float>;
		if (!m_OcclOffset)         m_OcclOffset         = new array<int>;
		if (!m_LastAppliedStage)   m_LastAppliedStage   = new array<int>;

		// RaycastRV requires set<Object>
		if (!m_RaycastResults)     m_RaycastResults     = new set<Object>;

		if (!m_PendingOcclOffset)  m_PendingOcclOffset  = new array<int>;
		if (!m_PendingOcclTicks)   m_PendingOcclTicks   = new array<int>;
	}

	protected float NowSec()
	{
		if (!GetGame())
			return 0.0;
		return GetGame().GetTime() / 1000.0;
	}

	protected int FindIndex(Object o)
	{
		if (!o || !m_AppliedObj) return -1;
		return m_AppliedObj.Find(o);
	}

	protected void RegisterIfNeeded(Object o, float now)
	{
		if (!o) return;

		int idx = FindIndex(o);
		if (idx != -1)
			return;

		m_AppliedObj.Insert(o);
		m_LastSeenTime.Insert(now);
		m_OcclOffset.Insert(0);
		m_LastAppliedStage.Insert(-1);
		m_PendingOcclOffset.Insert(0);
		m_PendingOcclTicks.Insert(0);
	}


	protected void RemoveAppliedAt(int idx)
	{
		// Keep parallel arrays in sync
		if (idx < 0)
			return;

		if (m_AppliedObj && idx < m_AppliedObj.Count())
			m_AppliedObj.Remove(idx);

		if (m_LastSeenTime && idx < m_LastSeenTime.Count())
			m_LastSeenTime.Remove(idx);

		if (m_OcclOffset && idx < m_OcclOffset.Count())
			m_OcclOffset.Remove(idx);

		if (m_LastAppliedStage && idx < m_LastAppliedStage.Count())
			m_LastAppliedStage.Remove(idx);

		if (m_PendingOcclOffset && idx < m_PendingOcclOffset.Count())
			m_PendingOcclOffset.Remove(idx);

		if (m_PendingOcclTicks && idx < m_PendingOcclTicks.Count())
			m_PendingOcclTicks.Remove(idx);
	}


	// ------------------------------------------------------------
	// Ensure player attachments are tracked/applied even if the player stage didn't change
	// (covers attaching/detaching gear while thermals are active)
	// ------------------------------------------------------------
	protected void SyncPlayerAttachments(PlayerBase otherPlayer, float now, int occlOffset, int combinedStage)
	{
		if (!otherPlayer) return;
		if (!otherPlayer.GetInventory()) return;

		int key = AppliedKey(combinedStage, occlOffset);

		int attCount = otherPlayer.GetInventory().AttachmentCount();
		for (int i = 0; i < attCount; i++)
		{
			EntityAI att = otherPlayer.GetInventory().GetAttachmentFromIndex(i);
			if (!att) continue;

			RegisterIfNeeded(att, now);

			int idx = FindIndex(att);
			if (idx == -1) continue;

			if (m_LastAppliedStage.Get(idx) != key)
			{
				ApplyStageToObject(att, combinedStage, occlOffset);
				m_LastAppliedStage.Set(idx, key);
			}
		}
	}

	// ------------------------------------------------------------
	// Restore and clear all applied thermal visuals
	// ------------------------------------------------------------
	protected void ClearThermalEffect()
	{
		if (!m_AppliedObj) return;

		for (int i = m_AppliedObj.Count() - 1; i >= 0; i--)
		{
			Object o = m_AppliedObj.Get(i);
			if (o) RestoreObject(o);
			RemoveAppliedAt(i);
		}
	}

	protected bool IsThermalOpticByConfig(ItemOptics optic)
	{
		// Robust detection (marker class OR thermalScope=1 in cfgVehicles/cfgWeapons)
		return Thermal_Util.IsThermalOptic(optic);
	}

	protected bool ThermalRequiresBattery(ItemOptics optic)
	{
		if (!optic) return false;
		if (!GetGame()) return false;

		string cls = optic.GetType();
		string pathV = "CfgVehicles " + cls + " thermalRequiresBattery";
		if (GetGame().ConfigIsExisting(pathV))
			return (GetGame().ConfigGetInt(pathV) == 1);

		string pathW = "CfgWeapons " + cls + " thermalRequiresBattery";
		if (GetGame().ConfigIsExisting(pathW))
			return (GetGame().ConfigGetInt(pathW) == 1);

		return false;
	}

	protected bool ThermalIsPowered(ItemOptics optic)
	{
		// IMPORTANT:
		// This function must ONLY answer "does the optic have a valid power source?"
		// It must NOT depend on the thermal ON/OFF network state. Otherwise client prediction can't work.
		if (!optic)
			return false;

		if (!optic.HasEnergyManager())
			return false;

		ComponentEnergyManager em = optic.GetCompEM();
		if (!em)
			return false;

		// Primary: any resolved energy source OR any battery attached
		if (Thermal_Util.HasPower(optic, em))
			return true;

		// Fallback: EM can work (some devices report this even without GetEnergySource)
		if (em.CanWork())
			return true;

		return false;
	}

	protected bool IsAliveObject(Object o)
	{
		if (!o) return false;
		EntityAI e = EntityAI.Cast(o);
		if (!e) return true;
		return e.IsAlive();
	}

	protected float StaleThresholdFor(Object o)
	{
		if (!o) return TH_STALE_SEC;
		
		EntityAI ent = EntityAI.Cast(o);
		if (ent)
		{
			PlayerBase p;
			DayZInfected z;
			AnimalBase a;

			if (!Class.CastTo(p, o) && !Class.CastTo(z, o) && !Class.CastTo(a, o))
				return TH_ITEM_STALE_SEC;
		}

		if (!IsAliveObject(o))
			return TH_DEAD_STALE_SEC;

		return TH_STALE_SEC;
	}

	protected int HeatStageFromAge(float ageSec, bool isDead)
	{
		float a = ageSec;
		if (isDead)
			a = a * TH_DEAD_DECAY_MULT;

		if (a <= TH_HEAT_STAGE_1) return 0;
		if (a <= TH_HEAT_STAGE_2) return 1;
		if (a <= TH_HEAT_STAGE_3) return 2;
		return 3;
	}

	protected int CombinedStage(int heatStage, int occlOffset, bool isAlive = true)
	{
		// Option C: alive entities get max 1 stage penalty from occlusion.
		// Dead entities keep full penalty (they cool faster anyway).
		int penalty = occlOffset;
		if (isAlive && penalty > 1)
			penalty = 1;

		int s = heatStage + penalty;
		if (s < 0) s = 0;
		if (s > 3) s = 3;
		return s;
	}
	protected int AppliedKey(int stage, int occlOffset)
	{
		// Re-apply triggers when XRAY on/off changes, even if stage stays the same.
		if (TH_XRAY_MODE && occlOffset > 0)
			return stage + 10;
		return stage;
	}


	protected string MatForStage2(bool isGrey, int stage, bool xray, bool isBlue = false, bool occluded = false)
	{
		// xray=true  (occlOffset>0) = IZA ZIDA   → Xray materijali (NoZTest, renderiraju kroz zidove)
		// xray=false (occlOffset=0) = DIREKTAN POGLED → Normalni materijali (poštuju Z-buffer)
		// BOJE:
		//   DIREKTAN POGLED: igrači=NARANČASTO, zombiji=PLAVO, mrtvi=SIVO
		//   IZA ZIDA:        igrači=ZELENO(xray), zombiji=SVIJETLO ŽUTO(xray), mrtvi=SIVO(xray)
		if (xray && TH_XRAY_MODE)
		{
			// IZA ZIDA → xray materijali
			if (occluded)
			{
				if (isBlue) return TH_MAT_BLUE_XRAY_OCC;
				if (isGrey) return TH_MAT_GREY_XRAY_OCC;
				return TH_MAT_ORANGE_XRAY_OCC;
			}

			if (isBlue)
			{
				// Zombiji iza zida → SVIJETLO ŽUTO (xray)
				if (stage == 0) return TH_MAT_BLUE_XRAY_100;
				if (stage == 1) return TH_MAT_BLUE_XRAY_60;
				if (stage == 2) return TH_MAT_BLUE_XRAY_30;
				return TH_MAT_BLUE_XRAY_10;
			}

			if (isGrey)
			{
				// Mrtvi iza zida → SIVO (xray)
				if (stage == 0) return TH_MAT_GREY_XRAY_100;
				if (stage == 1) return TH_MAT_GREY_XRAY_60;
				if (stage == 2) return TH_MAT_GREY_XRAY_30;
				return TH_MAT_GREY_XRAY_10;
			}

			// Igrači/životinje iza zida → ZELENO (xray, Glow_Xray sada ima zelenu emissive)
			if (stage == 0) return TH_MAT_ORANGE_XRAY_100;
			if (stage == 1) return TH_MAT_ORANGE_XRAY_60;
			if (stage == 2) return TH_MAT_ORANGE_XRAY_30;
			return TH_MAT_ORANGE_XRAY_10;
		}

		// DIREKTAN POGLED → normalni materijali
		if (isBlue)
		{
			// Zombiji direktan pogled → PLAVO
			if (stage == 0) return TH_MAT_BLUE_100;
			if (stage == 1) return TH_MAT_BLUE_60;
			if (stage == 2) return TH_MAT_BLUE_30;
			return TH_MAT_BLUE_10;
		}

		if (isGrey)
		{
			// Mrtvi direktan pogled → SIVO
			if (stage == 0) return TH_MAT_GREY_100;
			if (stage == 1) return TH_MAT_GREY_60;
			if (stage == 2) return TH_MAT_GREY_30;
			return TH_MAT_GREY_10;
		}

		// Igrači/životinje direktan pogled
		// NV mod → ZELENO (green materials), Thermal mod → NARANČASTO
		if (m_Frontera_ActiveScopeMode == ThermalScopeMode.NIGHTVISION)
		{
			if (stage == 0) return TH_MAT_GREEN_100;
			if (stage == 1) return TH_MAT_GREEN_60;
			if (stage == 2) return TH_MAT_GREEN_30;
			return TH_MAT_GREEN_10;
		}
		if (stage == 0) return TH_MAT_ORANGE_100;
		if (stage == 1) return TH_MAT_ORANGE_60;
		if (stage == 2) return TH_MAT_ORANGE_30;
		return TH_MAT_ORANGE_10;
	}





	protected int GetSelectionCountFor(EntityAI ent, bool isAnimal)
	{
		if (!ent) return 0;
		if (!GetGame()) return 0;

		array<string> hsTex = new array<string>;
		string cfgPath = "CfgVehicles " + ent.GetType() + " hiddenSelectionsTextures";
		
		if (GetGame().ConfigIsExisting(cfgPath))
			GetGame().ConfigGetTextArray(cfgPath, hsTex);

		int cfgCount = 0;
		if (hsTex)
			cfgCount = hsTex.Count();

		// Use max(cfgCount, fallback) - some models have more selections than config lists.
		// Fallback 24 for infected/players covers all known vanilla + modded zombie models.
		// Extra calls on non-existent indices are harmless.
		int fallback = 24;
		if (isAnimal) fallback = 12;
		int count = cfgCount;
		if (fallback > count) count = fallback;

		if (count > 32) count = 32;
		return count;
	}

	protected void ApplyThermalEntity(EntityAI ent, string tex, string mat, bool isAnimal)
{
    if (!ent) return;

    // Apply both texture + material to ensure targets remain visible as silhouettes.
    // Pure material override can make some entities (infected) appear invisible depending on their base shaders.
    int count = GetSelectionCountFor(ent, isAnimal);
    for (int i = 0; i < count; i++)
    {
        ent.SetObjectTexture(i, tex);
        ent.SetObjectMaterial(i, mat);
    }
}

	protected void RestoreEntityFromConfig(EntityAI ent, bool isAnimal)
	{
		if (!ent) return;
		if (!GetGame()) return;

		array<string> tex = new array<string>;
		array<string> mat = new array<string>;

		string cfgPathTex = "CfgVehicles " + ent.GetType() + " hiddenSelectionsTextures";
		string cfgPathMat = "CfgVehicles " + ent.GetType() + " hiddenSelectionsMaterials";

		if (GetGame().ConfigIsExisting(cfgPathTex))
			GetGame().ConfigGetTextArray(cfgPathTex, tex);
		
		if (GetGame().ConfigIsExisting(cfgPathMat))
			GetGame().ConfigGetTextArray(cfgPathMat, mat);

		int count = GetSelectionCountFor(ent, isAnimal);

		if (tex && tex.Count() > 0)
		{
			for (int i = 0; i < tex.Count(); i++)
				ent.SetObjectTexture(i, tex.Get(i));
		}
		else
		{
			for (int ii = 0; ii < count; ii++)
				ent.SetObjectTexture(ii, "");
		}

		if (mat && mat.Count() > 0)
		{
			for (int m = 0; m < mat.Count(); m++)
				ent.SetObjectMaterial(m, mat.Get(m));
		}
		else
		{
			for (int mm = 0; mm < count; mm++)
				ent.SetObjectMaterial(mm, "");
		}
	}


	// ------------------------------------------------------------
	// Restore object visuals from config defaults
	// (used when target becomes stale / blocked / thermal disabled)
	// ------------------------------------------------------------
	protected void RestoreObject(Object o)
	{
		if (!o) return;

		// Players: restore body + gear attachments
		PlayerBase p;
		if (Class.CastTo(p, o))
		{
			RestoreEntityFromConfig(p, false);

			if (p.GetInventory())
			{
				int attCount = p.GetInventory().AttachmentCount();
				for (int i = 0; i < attCount; i++)
				{
					EntityAI att = p.GetInventory().GetAttachmentFromIndex(i);
					if (!att) continue;
					RestoreEntityFromConfig(att, false);
				}
			}
			return;
		}

		// Infected
		if (IsInfectedLike(o))
		{
			EntityAI ei = EntityAI.Cast(o);
			if (ei)
			{
				RestoreEntityFromConfig(ei, false);

				// Restore all attachment slots
				if (ei.GetInventory())
				{
					int attCountR = ei.GetInventory().AttachmentCount();
					for (int rr = 0; rr < attCountR; rr++)
					{
						EntityAI rAtt = ei.GetInventory().GetAttachmentFromIndex(rr);
						if (!rAtt) continue;
						RestoreEntityFromConfig(rAtt, false);
					}
				}
			}
			return;
		}

		// Animals
		AnimalBase a;
		if (Class.CastTo(a, o))
		{
			RestoreEntityFromConfig(a, true);
			return;
		}

		// Generic humans / entities
		Man man;
		if (Class.CastTo(man, o))
		{
			EntityAI he = EntityAI.Cast(o);
			if (he) RestoreEntityFromConfig(he, false);
			return;
		}

		EntityAI e = EntityAI.Cast(o);
		if (e) RestoreEntityFromConfig(e, false);
	}

	protected void ApplyStageToObject(Object o, int stage, int occlOffset)
{
    if (!o) return;

    bool xray     = (occlOffset > 0);
    bool occluded = false;

    // Pick texture based on xray state:
    //   direct → orange/blue/grey .paa
    //   xray   → green/yellow/grey procedural
    string texPlayer;
    if (xray)
        texPlayer = TH_TEX_GREEN;
    else
        texPlayer = TH_TEX_ORANGE;

    // Players: body + all gear attachments
    PlayerBase p;
    if (Class.CastTo(p, o))
    {
        string matP = MatForStage2(false, stage, xray, false, occluded);

        if (TH_DEBUG_ENABLED && xray && m_DiagCount < 50)
        {
            m_DiagCount++;
            Print("[TH_APPLY#" + m_DiagCount + "] PLAYER xray=true tex=" + texPlayer + " mat=" + matP);
        }

        ApplyThermalEntity(p, texPlayer, matP, false);

        if (p.GetInventory())
        {
            int attCount = p.GetInventory().AttachmentCount();
            for (int i = 0; i < attCount; i++)
            {
                EntityAI att = p.GetInventory().GetAttachmentFromIndex(i);
                if (!att) continue;
                ApplyThermalEntity(att, texPlayer, matP, false);
            }
        }
        return;
    }

    // Infected: alive = blue/yellow, dead = grey
    if (IsInfectedLike(o))
    {
        EntityAI ei = EntityAI.Cast(o);
        if (ei)
        {
            bool isAliveInf = ei.IsAlive();
            string texI;
            if (isAliveInf)
            {
                if (xray)
                    texI = TH_TEX_YELLOW;
                else
                    texI = TH_TEX_BLUE;
            }
            else
            {
                texI = TH_TEX_GREY;
            }
            string matI = MatForStage2(!isAliveInf, stage, xray, isAliveInf, occluded);

            if (TH_DEBUG_ENABLED && xray && m_DiagCount < 50)
            {
                m_DiagCount++;
                Print("[TH_APPLY#" + m_DiagCount + "] ZOMBIE xray=true tex=" + texI + " mat=" + matI);
            }

            ApplyThermalEntity(ei, texI, matI, false);

            if (ei.GetInventory())
            {
                int infAttCount = ei.GetInventory().AttachmentCount();
                for (int ii = 0; ii < infAttCount; ii++)
                {
                    EntityAI iAtt = ei.GetInventory().GetAttachmentFromIndex(ii);
                    if (!iAtt) continue;

                    RegisterIfNeeded(iAtt, NowSec());
                    int aidx = FindIndex(iAtt);
                    if (aidx != -1)
                    {
                        m_LastSeenTime.Set(aidx, NowSec());
                        m_OcclOffset.Set(aidx, occlOffset);
                        int key = AppliedKey(stage, occlOffset);
                        if (m_LastAppliedStage.Get(aidx) != key)
                        {
                            ApplyThermalEntity(iAtt, texI, matI, false);
                            m_LastAppliedStage.Set(aidx, key);
                        }
                    }
                    else
                    {
                        ApplyThermalEntity(iAtt, texI, matI, false);
                    }
                }
            }
        }
        return;
    }

    AnimalBase a;
    if (Class.CastTo(a, o))
    {
        ApplyThermalEntity(a, texPlayer, MatForStage2(false, stage, xray, false, occluded), true);
        return;
    }

    Man man;
    if (Class.CastTo(man, o))
    {
        EntityAI he = EntityAI.Cast(o);
        if (he)
            ApplyThermalEntity(he, texPlayer, MatForStage2(false, stage, xray, false, occluded), false);
        return;
    }

    EntityAI e = EntityAI.Cast(o);
    if (e)
        ApplyThermalEntity(e, texPlayer, MatForStage2(false, stage, xray, false, occluded), false);
}


	// ------------------------------------------------------------
	// Hysteresis: debounce occlusion state changes to prevent flickering
	// at occlusion boundaries (e.g. entity standing next to a wall).
	// Returns the confirmed stable occlusion offset for entity at index idx.
	// Uses CATEGORY-based comparison: 0 (direct) vs >0 (behind wall).
	// Within the same category, exact offset updates immediately.
	// Category transitions require TH_OCCL_HYSTERESIS_TICKS consecutive confirmations.
	// This prevents the old bug where offset oscillating between 1/2/3 never committed.
	// ------------------------------------------------------------
	protected int Frontera_UpdateOcclHysteresis(int idx, int rawOffset)
	{
		int currentStable = m_OcclOffset.Get(idx);

		// Category: 0 = direct view, 1 = behind wall (any offset > 0)
		bool rawBehind = (rawOffset > 0);
		bool stableBehind = (currentStable > 0);

		if (rawBehind == stableBehind)
		{
			// Same category — update exact value immediately, no pending needed.
			// e.g. offset changes from 1→2 within "behind wall" category → instant.
			m_PendingOcclTicks.Set(idx, 0);
			return rawOffset;
		}

		// Different category (direct↔behind wall) — require consecutive ticks.
		int pendingVal = m_PendingOcclOffset.Get(idx);
		bool pendingBehind = (pendingVal > 0);

		if (pendingBehind == rawBehind)
		{
			// Same pending category — increment counter
			int ticks = m_PendingOcclTicks.Get(idx) + 1;
			m_PendingOcclTicks.Set(idx, ticks);

			if (ticks >= TH_OCCL_HYSTERESIS_TICKS)
			{
				// Confirmed category change — commit
				m_PendingOcclTicks.Set(idx, 0);
				return rawOffset;
			}
		}
		else
		{
			// New pending category — start counting
			m_PendingOcclOffset.Set(idx, rawOffset);
			m_PendingOcclTicks.Set(idx, 1);
		}

		// Keep updating the pending value (for latest exact offset)
		m_PendingOcclOffset.Set(idx, rawOffset);

		// Not yet confirmed — hold current stable state
		return currentStable;
	}

	// ------------------------------------------------------------
	// LOS / Occlusion helper
	// RaycastRV signature (vanilla): results is set<Object>
	// ------------------------------------------------------------
	// Single raycast with minimum-distance filtering.
	// Hits within 0.3m of ray origin are scope/player geometry, not real walls.
	// Everything beyond 0.3m is treated as a genuine occlusion surface.
	protected bool IsRayBlocked(PlayerBase viewer, vector from, vector to, Object targetObj, out vector hitPos, out bool hitTerrain)
	{
		hitPos = "0 0 0";
		hitTerrain = false;

		if (!GetGame())
			return false;

		EnsureArrays();

		if (!m_RaycastResults)
			m_RaycastResults = new set<Object>;
		else
			m_RaycastResults.Clear();

		vector contactDir;
		int contactComponent;

		// with=NULL → test ALL objects (buildings, terrain, everything).
		// ignore=viewer → don't hit the local player's own collision.
		// Previous bug: with=viewer meant "only test against viewer" → walls never detected.
		bool hit = DayZPhysics.RaycastRV(from, to, hitPos, contactDir, contactComponent, m_RaycastResults, NULL, viewer, false, false, ObjIntersectFire);

		if (!hit)
			return false;

		// Close to target = line of sight clear
		float dToTarget = vector.Distance(hitPos, to);
		if (dToTarget <= TH_DIRECT_HIT_EPS)
			return false;

		// Terrain hit (empty results) — not a wall, skip
		if (!m_RaycastResults || m_RaycastResults.Count() == 0)
		{
			hitTerrain = true;
			return false;
		}

		// Filter hits on viewer's own equipment (weapon, scope, helmet).
		// ObjIntersectFire hits fire geometry on ALL entities including held weapons.
		// 'ignore=viewer' excludes the player body, but attachments are separate entities.
		// GetHierarchyRootPlayer() returns the owning player — if it's the viewer, skip.
		bool allHitsAreSelf = true;
		for (int ri = 0; ri < m_RaycastResults.Count(); ri++)
		{
			Object hitObj = m_RaycastResults.Get(ri);
			if (!hitObj) continue;

			EntityAI hitEnt = EntityAI.Cast(hitObj);
			if (hitEnt)
			{
				Man owner = hitEnt.GetHierarchyRootPlayer();
				if (owner && owner == viewer)
					continue;  // this hit is on viewer's own gear, skip
			}

			allHitsAreSelf = false;
			break;
		}
		if (allHitsAreSelf)
			return false;

		// Absolute minimum distance filter: hits within 0.3m of ray origin
		// are residual player/scope geometry, not real walls.
		float dFromViewer = vector.Distance(from, hitPos);
		if (dFromViewer < 0.30)
			return false;

		// Hit is far enough along the path to be a real wall
		return true;
	}

	protected int ComputeOcclusionOffset(PlayerBase viewer, vector targetPos, Object targetObj, out bool isDirect, out bool terrainBlocked)
	{
		isDirect = false;
		if (!viewer) return 3;

		terrainBlocked = false;

		// Origin of all probe rays.
		// RaycastRV uses ObjIntersectFire + ignore=viewer. Viewer's own equipment
		// (weapon, scope) is filtered inside IsRayBlocked via GetHierarchyRootPlayer().
		// No forward push needed — previous 2m push was skipping real walls.
		vector from;
		if (viewer.IsInOptics())
		{
			// +0.5m vertically clears ground-level clutter (small objects, rocks)
			// while keeping origin below building wall tops (>2m tall).
			from = GetGame().GetCurrentCameraPosition() + "0 0.5 0";
		}
		else
		{
			from = viewer.GetPosition() + "0 2.05 0";
		}

		vector baseHit;
		bool baseTerrain;
		bool baseBlocked = IsRayBlocked(viewer, from, targetPos, targetObj, baseHit, baseTerrain);

		// DIAGNOSTIC — prvih 30 detekcija u optics modu (increased for wall detection debug).
		if (TH_DEBUG_ENABLED && m_DiagCount < 30 && viewer.IsInOptics())
		{
			m_DiagCount++;
			float dHit = vector.Distance(baseHit, targetPos);
			float dFrom = vector.Distance(from, baseHit);
			float totalD = vector.Distance(from, targetPos);
			Print("[TH_DIAG#" + m_DiagCount + "] blocked=" + baseBlocked + " terrain=" + baseTerrain + " dFrom=" + dFrom + " dToTgt=" + dHit + " totalDist=" + totalD + " from=" + from.ToString() + " tgt=" + targetPos.ToString());
		}

		// baseTerrain is only true when IsRayBlocked returns false (empty results = terrain hit).
		// If terrain blocked the ray, treat as fully blocked (remove entity from thermal scan).
		if (baseTerrain)
		{
			terrainBlocked = true;
			return 3;
		}

		if (!baseBlocked)
		{
			isDirect = true;
			return 0;
		}

		Man m = viewer;
		vector fwd = m.GetDirection();
		if (fwd.Length() < 0.001)
			fwd = "0 0 1";

		vector right = Vector(fwd[2], 0, -fwd[0]);

		float rightLen = right.Normalize();
		if (rightLen < 0.001)
			right = "1 0 0";

		vector side = right * TH_PROBE_SIDE_METERS;

		vector hitA, hitB;
		bool terrA;
		bool blockedA = IsRayBlocked(viewer, from, targetPos + side, targetObj, hitA, terrA);
		bool terrB;
		bool blockedB = IsRayBlocked(viewer, from, targetPos - side, targetObj, hitB, terrB);

		int blockedCount = 1;
		if (blockedA) blockedCount++;
		if (blockedB) blockedCount++;

		int offset = 1;
		if (blockedCount == 1) offset = 1;
		else if (blockedCount == 2) offset = 2;
		else offset = 3;

		float baseDistToTarget = vector.Distance(baseHit, targetPos);
		if (baseDistToTarget > TH_THICK_BUMP_DIST)
		{
			if (offset < 3)
				offset++;
		}

		return offset;
	}

	protected void RefreshCandidates(PlayerBase localPlayer)
	{
		EnsureArrays();
		m_Candidates.Clear();
		m_CandidatesProxy.Clear();

		if (!localPlayer) return;
		if (!GetGame()) return;

		array<Man> players = new array<Man>;
GetGame().GetPlayers(players);

bool gotRemotePlayers = false;

for (int i = 0; i < players.Count(); i++)
{
    Man man = players[i];
    if (!man) continue;
    if (man == localPlayer) continue;

    gotRemotePlayers = true;
    if (m_Candidates.Find(man) == -1)
        m_Candidates.Insert(man);
}

		m_QueryObjects.Clear();
		m_QueryProxy.Clear();
		GetGame().GetObjectsAtPosition(localPlayer.GetPosition(), TH_RADIUS_AI_METERS, m_QueryObjects, m_QueryProxy);

		for (int o = 0; o < m_QueryObjects.Count(); o++)
		{
			Object obj = m_QueryObjects[o];
			if (!obj) continue;
			if (obj == localPlayer) continue;

			DayZInfected z;
AnimalBase a;

bool isInf = Class.CastTo(z, obj);
bool isAni = (!isInf && Class.CastTo(a, obj));
bool isInfLike = (!isInf && !isAni && IsInfectedLike(obj));

if (!isInf && !isAni && !isInfLike)
    continue;


			if (m_Candidates.Find(obj) == -1)
				m_Candidates.Insert(obj);
		}

		if (!gotRemotePlayers)
		{
			m_QueryObjects.Clear();
			m_QueryProxy.Clear();
			GetGame().GetObjectsAtPosition(localPlayer.GetPosition(), TH_RADIUS_METERS, m_QueryObjects, m_QueryProxy);

			for (int pidx = 0; pidx < m_QueryObjects.Count(); pidx++)
			{
				Object objP = m_QueryObjects[pidx];
				if (!objP) continue;
				if (objP == localPlayer) continue;

				PlayerBase rp;
				if (!Class.CastTo(rp, objP))
					continue;

				if (m_Candidates.Find(objP) == -1)
					m_Candidates.Insert(objP);
			}
		}

		if (m_ScanIndex >= m_Candidates.Count())
			m_ScanIndex = 0;
	}

	protected int ComputeDynamicCap()
	{
		int cnt = 0;
		if (m_Candidates) cnt = m_Candidates.Count();

		int cap = 16;
		if (cnt > 200) cap = 18;
		if (cnt > 400) cap = 22;
		if (cnt > 700) cap = 25;

		if (cap > TH_MAX_TARGETS_PER_TICK_HARD) cap = TH_MAX_TARGETS_PER_TICK_HARD;
		return cap;
	}

	protected void UpdateFadeStages(float now)
	{
		if (!m_AppliedObj || m_AppliedObj.Count() == 0)
			return;

		for (int i = 0; i < m_AppliedObj.Count(); i++)
		{
			Object o = m_AppliedObj[i];
			if (!o) continue;

			bool isDead = !IsAliveObject(o);

			float lastSeen = m_LastSeenTime.Get(i);
			float age = now - lastSeen;
			if (age < 0) age = 0;

			int heatStage = HeatStageFromAge(age, isDead);
			int combined = CombinedStage(heatStage, m_OcclOffset.Get(i), !isDead);

			int key = AppliedKey(combined, m_OcclOffset.Get(i));

			if (m_LastAppliedStage.Get(i) != key)
			{
				ApplyStageToObject(o, combined, m_OcclOffset.Get(i));
				m_LastAppliedStage.Set(i, key);
			}
		}
	}

	protected void CleanupStale(float now)
	{
		if (!m_AppliedObj || m_AppliedObj.Count() == 0)
			return;

		for (int i = m_AppliedObj.Count() - 1; i >= 0; i--)
		{
			Object o = m_AppliedObj[i];
			if (!o)
			{
				RemoveAppliedAt(i);
				continue;
			}

			float lastSeen = m_LastSeenTime.Get(i);
			float threshold = StaleThresholdFor(o);

			if ((now - lastSeen) <= threshold)
				continue;

			RestoreObject(o);
			RemoveAppliedAt(i);
		}
	}

	protected int GetAllowedModeNow(PlayerBase localPlayer)
	{
		if (!m_Frontera_ThermalOpticRef)
			return ThermalScopeMode.OFF;

		// 1. Server-synced mode: primary source (reflects battery state + server validation).
		//    After RPC round-trip, server sets mode on ThermalScope_V2 and syncs to client.
		ThermalScope_V2 ts = ThermalScope_V2.Cast(m_Frontera_ThermalOpticRef);
		if (ts)
		{
			int serverMode = ts.Frontera_GetScopeMode();
			if (serverMode != ThermalScopeMode.OFF)
				return serverMode;
		}

		// 2. Server says OFF (or not synced yet). Use client prediction.
		//    No battery check here — server already validated battery via RPC / OnWorkStop.
		//    Client-side EM checks are unreliable (GetEnergySource() null on client in MP).
		if (localPlayer)
		{
			int clientMode = localPlayer.Frontera_GetDesiredMode();
			if (clientMode != ThermalScopeMode.OFF)
			{
				// Grace period: allow RPC round-trip + server processing before
				// trusting server's OFF as definitive (battery dead, etc.)
				float age = localPlayer.Frontera_GetDesiredModeAge();
				if (age <= 5.0)
					return clientMode;

				// Grace period expired, server still says OFF → battery dead or server rejected.
				// Reset client desired mode so next T press starts fresh cycle.
				localPlayer.Frontera_SetDesiredMode(ThermalScopeMode.OFF);
			}
		}

		return ThermalScopeMode.OFF;
	}

	// ──── Rangefinder display ────

	protected void Frontera_InitRangeDisplay()
	{
		if (m_RFRoot || m_RFInitFailed) return;
		if (!GetGame() || !GetGame().GetWorkspace())
		{
			m_RFInitFailed = true;
			return;
		}
		m_RFRoot = GetGame().GetWorkspace().CreateWidgets("ThermalScripts/GUI/layouts/range_display.layout");
		if (!m_RFRoot)
		{
			Print("[THERMAL] Range display layout failed to load");
			m_RFInitFailed = true;
			return;
		}
		m_RFText = TextWidget.Cast(m_RFRoot.FindAnyWidget("RangeText"));
		if (!m_RFText)
		{
			Print("[THERMAL] RangeText widget not found in layout");
			m_RFInitFailed = true;
			return;
		}
		m_RFRoot.Show(false);
	}

	protected void Frontera_UpdateRangeDisplay()
	{
		Frontera_InitRangeDisplay();
		if (!m_RFText || !m_RFRoot) return;

		vector from = GetGame().GetCurrentCameraPosition();
		vector dir = GetGame().GetCurrentCameraDirection();
		vector to = from + (dir * 2000);

		vector hitPos, contactDir;
		int contactComponent;
		set<Object> rfResults = new set<Object>;

		bool hit = DayZPhysics.RaycastRV(from, to, hitPos, contactDir, contactComponent, rfResults, this, null, false, false, ObjIntersectView);

		if (hit)
		{
			float distF = Math.Round(vector.Distance(from, hitPos));
			int dist = distF;
			m_RFText.SetText(dist.ToString() + " m");
		}
		else
		{
			m_RFText.SetText("---- m");
		}

		m_RFRoot.Show(true);
	}

	protected void Frontera_HideRangeDisplay()
	{
		if (m_RFRoot) m_RFRoot.Show(false);
	}

	// ──── Auto-zoom: detect living entity in crosshair center → step magnification ────

	protected void Frontera_UpdateAutoZoom(float now, PlayerBase localPlayer)
	{
		if (!TH_AUTOZOOM_ENABLED) return;
		if (!m_Frontera_ThermalOpticRef) return;

		// Safety: verify optic is still physically on the weapon/in hands.
		// Prevents calling FOV methods on stale/freed optic reference (crash guard).
		if (!localPlayer || !Thermal_Util.IsOpticInHandsOrOnHandsWeapon(localPlayer, m_Frontera_ThermalOpticRef))
			return;

		// Center raycast: what is the crosshair aimed at?
		vector from = GetGame().GetCurrentCameraPosition();
		vector dir  = GetGame().GetCurrentCameraDirection();
		vector to   = from + (dir * TH_RADIUS_METERS);

		vector hitPos, contactDir;
		int contactComponent;
		set<Object> azResults = new set<Object>;

		bool hit = DayZPhysics.RaycastRV(from, to, hitPos, contactDir, contactComponent, azResults, this, null, false, false, ObjIntersectFire);

		// Check if any hit object is a player, infected, or animal
		bool targetInCenter = false;
		if (hit && azResults.Count() > 0)
		{
			for (int i = 0; i < azResults.Count(); i++)
			{
				Object hitObj = azResults[i];
				if (!hitObj) continue;

				PlayerBase p;
				DayZInfected z;
				AnimalBase a;

				if (Class.CastTo(p, hitObj) || Class.CastTo(z, hitObj) || Class.CastTo(a, hitObj) || IsInfectedLike(hitObj))
				{
					targetInCenter = true;
					break;
				}
			}
		}

		// Update target tracking (hysteresis: smooth transitions)
		if (targetInCenter)
		{
			if (!m_AutoZoom_HasTarget)
			{
				m_AutoZoom_HasTarget = true;
				m_AutoZoom_TargetSince = now;
			}
			m_AutoZoom_LostSince = 0;
		}
		else
		{
			if (m_AutoZoom_HasTarget)
			{
				m_AutoZoom_HasTarget = false;
				m_AutoZoom_LostSince = now;
			}
		}

		// Current zoom state from optic — guard against invalid return values
		int curStep = m_Frontera_ThermalOpticRef.GetStepFOVIndex();
		int maxStep = m_Frontera_ThermalOpticRef.GetStepFOVCount() - 1;
		if (maxStep < 1) return;
		if (curStep < 0 || curStep > maxStep) return;  // invalid state, skip

		// Determine desired zoom step
		int desiredStep = curStep;

		if (m_AutoZoom_HasTarget && (now - m_AutoZoom_TargetSince) >= TH_AUTOZOOM_LOCKON_DELAY)
		{
			desiredStep = maxStep;  // zoom to maximum (30x)
		}
		else if (!m_AutoZoom_HasTarget && m_AutoZoom_LostSince > 0 && (now - m_AutoZoom_LostSince) >= TH_AUTOZOOM_RELEASE_DELAY)
		{
			desiredStep = 0;  // zoom to minimum (4x)
		}

		// Adaptive step delay: linear interpolation based on current step position
		// Low zoom (step 0, 4x) = fast steps; High zoom (step max, 30x) = slow, precise steps
		float stepFraction = (float)curStep / (float)maxStep;
		float adaptiveDelay = TH_AUTOZOOM_STEP_DELAY_MIN + (TH_AUTOZOOM_STEP_DELAY_MAX - TH_AUTOZOOM_STEP_DELAY_MIN) * stepFraction;

		// Gradual step toward desired zoom (one step per adaptive interval)
		if (curStep != desiredStep && (now - m_AutoZoom_LastStepTime) >= adaptiveDelay)
		{
			int nextStep;
			if (curStep < desiredStep)
				nextStep = curStep + 1;
			else
				nextStep = curStep - 1;

			// Clamp to valid range
			if (nextStep < 0) nextStep = 0;
			if (nextStep > maxStep) nextStep = maxStep;

			m_Frontera_ThermalOpticRef.SetStepFOVIndex(nextStep);
			m_AutoZoom_LastStepTime = now;
		}
	}

	protected void Frontera_ResetAutoZoom()
	{
		m_AutoZoom_HasTarget = false;
		m_AutoZoom_TargetSince = 0;
		m_AutoZoom_LostSince = 0;
		m_AutoZoom_LastStepTime = 0;
	}

// Immediate tick for responsiveness (called after pressing T).
// Safe to call on client only; guards inside ThermalTick will exit if not in scope view.
void Frontera_ForceThermalTickNow()
{
	ThermalTick();
}


	protected void ThermalTick()
	{
		if (!m_ThermalLoopRunning)
			return;
		if (!GetGame())
			return;

		// Thermal effect is client-side only
		if (!GetGame().IsClient())
			return;

		PlayerBase localPlayer = PlayerBase.Cast(this);
		if (!localPlayer)
			return;

		// If we are no longer in scope view, nothing to do
		if (!localPlayer.Frontera_GetThermalScopeView())
		{
			Frontera_HideRangeDisplay();
			return;
		}

		// Rangefinder: update distance display while in scope view
		Frontera_UpdateRangeDisplay();

		// Get current allowed mode (THERMAL / NV / OFF) — server-primary with client prediction
		int activeMode = GetAllowedModeNow(localPlayer);
		m_Frontera_ActiveScopeMode = activeMode;

		// Set overlay mode on player (camera reads from player)
		localPlayer.Frontera_SetOverlayMode(activeMode);

		// If OFF, no entity scanning needed
		// THERMAL and NIGHTVISION both run entity scan (thermal highlighting visible through NV)
		if (activeMode == ThermalScopeMode.OFF)
		{
			if (m_ThermalEffectEnabled)
				ClearThermalEffect();
			m_ThermalEffectEnabled = false;
			return;
		}

		// From here: THERMAL mode active - run entity scan
		m_ThermalEffectEnabled = true;

		float now = NowSec();

		// Auto-zoom: step magnification based on crosshair target detection
		Frontera_UpdateAutoZoom(now, localPlayer);

		if (now >= m_NextRefreshTime)
		{
			RefreshCandidates(localPlayer);
			m_NextRefreshTime = now + TH_REFRESH_SECONDS;
		}

		UpdateFadeStages(now);
		CleanupStale(now);

		if (!m_Candidates || m_Candidates.Count() == 0)
			return;

		int cap = ComputeDynamicCap();
		int processed = 0;
		int loops = 0;

		vector myPos = localPlayer.GetPosition();
		float maxR2 = TH_RADIUS_METERS * TH_RADIUS_METERS;

		while (processed < cap && loops < m_Candidates.Count())
		{
			if (m_ScanIndex >= m_Candidates.Count())
				m_ScanIndex = 0;

			Object o = m_Candidates[m_ScanIndex];
			m_ScanIndex++;
			loops++;

			if (!o) continue;
			if (o == localPlayer) continue;

			vector op = o.GetPosition();
			float dx = op[0] - myPos[0];
			float dz = op[2] - myPos[2];
			float dist2 = dx*dx + dz*dz;
			if (dist2 > maxR2) continue;

			PlayerBase otherPlayer;
			DayZInfected infected;
			AnimalBase animal;

			bool isPlayer = Class.CastTo(otherPlayer, o);
bool isInf = (!isPlayer && Class.CastTo(infected, o));
bool isAni = (!isPlayer && !isInf && Class.CastTo(animal, o));
bool isInfLike = (!isPlayer && !isInf && !isAni && IsInfectedLike(o));

if (!isPlayer && !isInf && !isAni && !isInfLike)
				continue;

			bool alive = IsAliveObject(o);
			int existingIdx = FindIndex(o);
			if (!alive && existingIdx == -1)
				continue;

			vector targetPos = op + "0 1.0 0";
			if (isPlayer) targetPos = op + "0 1.2 0";
			else if (isAni) targetPos = op + "0 0.8 0";

			bool isDirect;
			bool terrainBlocked;
			int occlOffset = ComputeOcclusionOffset(localPlayer, targetPos, o, isDirect, terrainBlocked);

			if (terrainBlocked)
			{
				int idxOldT = FindIndex(o);
				if (idxOldT != -1)
				{
					RestoreObject(o);
					RemoveAppliedAt(idxOldT);
				}
				continue;
			}

			RegisterIfNeeded(o, now);
			int idx = FindIndex(o);
			if (idx < 0) continue;

			if (alive)
				m_LastSeenTime.Set(idx, now);

			// Apply hysteresis: category-based (0 vs >0). Prevents flickering at occlusion boundaries.
			int stableOffset = Frontera_UpdateOcclHysteresis(idx, occlOffset);
			m_OcclOffset.Set(idx, stableOffset);

			// DIAGNOSTIC: log when occlusion state actually changes (raw vs stable)
			if (TH_DEBUG_ENABLED && m_DiagCount < 50 && stableOffset != occlOffset)
			{
				m_DiagCount++;
				Print("[TH_HYST#" + m_DiagCount + "] raw=" + occlOffset + " stable=" + stableOffset + " (pending)");
			}
			if (TH_DEBUG_ENABLED && stableOffset > 0 && m_DiagCount < 50)
			{
				m_DiagCount++;
				string entType = "OTHER";
				if (isPlayer) entType = "PLAYER";
				else if (isInf) entType = "ZOMBIE";
				Print("[TH_XRAY#" + m_DiagCount + "] BEHIND WALL: offset=" + stableOffset + " type=" + entType);
			}

			float ageNow = now - m_LastSeenTime.Get(idx);
			if (ageNow < 0) ageNow = 0;

			bool isDead = !alive;
			int heatStage = HeatStageFromAge(ageNow, isDead);
			int combined = CombinedStage(heatStage, stableOffset, alive);

			if (isPlayer && alive)
				SyncPlayerAttachments(otherPlayer, now, stableOffset, combined);

			int key2 = AppliedKey(combined, stableOffset);

			if (m_LastAppliedStage.Get(idx) != key2)
			{
				ApplyStageToObject(o, combined, stableOffset);
				m_LastAppliedStage.Set(idx, key2);
			}

			processed++;
		}
	}

	protected void StartThermalLoop()
	{
		if (!GetGame())
			return;

		// Thermal effect runs on client side only
		if (!GetGame().IsClient())
			return;

		if (m_ThermalLoopRunning)
			return;

		m_ThermalLoopRunning = true;
		m_ThermalEffectEnabled = false;

		m_NextRefreshTime = 0;
		m_ScanIndex = 0;
		m_DiagCount = 0; // reset diagnostics each time scope is activated

		EnsureArrays();
		Frontera_ResetAutoZoom();

		if (!m_ThermalTimer)
			m_ThermalTimer = new Timer(CALL_CATEGORY_GAMEPLAY);

		if (!m_ThermalTimer.IsRunning())
		{
			ThermalTick();
			m_ThermalTimer.Run(TH_TICK_SECONDS, this, "ThermalTick", null, true);
		}
	}

	protected void StopThermalLoop()
	{
		m_ThermalLoopRunning = false;

		if (m_ThermalTimer && m_ThermalTimer.IsRunning())
			m_ThermalTimer.Stop();

		// Always restore everything
		ClearThermalEffect();
		m_ThermalEffectEnabled = false;
		Frontera_HideRangeDisplay();
		Frontera_ResetAutoZoom();

		// Ensure post-process overlay is disabled (prevents lingering blur/static)
		PlayerBase pb = PlayerBase.Cast(this);
		if (pb)
			pb.Frontera_SetOverlayMode(ThermalScopeMode.OFF);

		m_Frontera_ThermalOpticRef = null;
	}

	override void SwitchOptics(ItemOptics optic, bool state)
	{
		super.SwitchOptics(optic, state);

		PlayerBase player = PlayerBase.Cast(this);
		if (!player)
			return;

		// Engine can call SwitchOptics(false) with optic == NULL in some transitions.
		// Always clean up if we were previously in thermal scope view.
		if (!state)
		{
			if (player.Frontera_GetThermalScopeView())
			{
				player.Frontera_SetOverlayMode(ThermalScopeMode.OFF);
				player.Frontera_SetThermalScopeView(false);
				StopThermalLoop();
				m_Frontera_ThermalOpticRef = null;
			}
			return;
		}

		// Entering optics: resolve NULL optic defensively
		ItemOptics resolved = optic;
		if (!resolved)
		{
			ItemBase hands = ItemBase.Cast(player.GetItemInHands());
			resolved = Thermal_Util.ResolveThermalFromActionItem(hands);
		}

		// Only for our thermal-capable optics
		if (!IsThermalOpticByConfig(resolved))
			return;

		// 1) Mark that we are in this thermal scope view (on PLAYER, not camera!)
		player.Frontera_SetThermalScopeView(true);

		// 2) Remember which optic is being used for battery checks
		m_Frontera_ThermalOpticRef = resolved;

		// 3) Start loop (effect is battery-gated inside ThermalTick)
		StartThermalLoop();
	}


	void ~DayZPlayerImplement()
	{
		StopThermalLoop();
	}
}