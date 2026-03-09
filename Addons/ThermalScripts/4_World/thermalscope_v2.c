// FILE: ThermalScripts/4_World/thermalscope_v2.c
// PURPOSE:
//  - Concrete script class for CfgVehicles type: ThermalScope_V2
//  - Server-authoritative mode toggle via RPC on optic entity.
//  - Net-synced mode (OFF/THERMAL/NV) replaces boolean ON/OFF.

class ThermalScope_V2 : ItemOptics
{
	// Network-synced mode (authoritative on server)
	protected int m_Frontera_ScopeMode;     // ThermalScopeMode enum
	protected int m_Frontera_ScopeMode_Last;

	void ThermalScope_V2()
	{
		RegisterNetSyncVariableInt("m_Frontera_ScopeMode", 0, 2);
		m_Frontera_ScopeMode = ThermalScopeMode.OFF;
		m_Frontera_ScopeMode_Last = ThermalScopeMode.OFF;
	}

	int Frontera_GetScopeMode()
	{
		return m_Frontera_ScopeMode;
	}

	// Public setter — needed by Thermal_Util.ServerSetThermalMode() for SP/offline
	void Frontera_SetScopeMode(int mode)
	{
		m_Frontera_ScopeMode = mode;
		SetSynchDirty();
	}

	// Backwards compat for IsThermalAllowedNow checks
	bool Frontera_IsThermalNetOn()
	{
		return (m_Frontera_ScopeMode == ThermalScopeMode.THERMAL);
	}

	bool Frontera_IsNVNetOn()
	{
		return (m_Frontera_ScopeMode == ThermalScopeMode.NIGHTVISION);
	}

	// =========================================================
	// LIFECYCLE
	// =========================================================

	override void EEInit()
	{
		super.EEInit();

		if (!GetGame())
			return;

		// Ensure OFF by default on server
		if (GetGame().IsServer())
		{
			if (HasEnergyManager())
			{
				ComponentEnergyManager em = GetCompEM();
				if (em && em.IsSwitchedOn())
					em.SwitchOff();
			}

			m_Frontera_ScopeMode = ThermalScopeMode.OFF;
			SetSynchDirty();
		}
	}

	// =========================================================
	// BATTERY / ENERGY
	// =========================================================

	override void EEItemAttached(EntityAI item, string slot_name)
	{
		super.EEItemAttached(item, slot_name);

		if (!GetGame() || !GetGame().IsServer())
			return;

		if (slot_name != "BatteryD")
			return;

		if (item && !item.IsKindOf("Battery9V"))
			return;

		if (!HasEnergyManager())
			return;

		ComponentEnergyManager em = GetCompEM();
		if (!em)
			return;

		// Force OFF on battery insert
		if (em.IsSwitchedOn())
			em.SwitchOff();

		m_Frontera_ScopeMode = ThermalScopeMode.OFF;
		SetSynchDirty();
	}

	// If battery truly drains, sync OFF. Do NOT reset mode on EM init failures —
	// the EM often fails to establish energy source connection on SwitchOn(),
	// causing OnWorkStop() within ~1s and prematurely killing thermal mode.
	// Battery drain is also handled client-side by ThermalIsPowered() in GetAllowedModeNow().
	override void OnWorkStop()
	{
		super.OnWorkStop();

		if (!GetGame() || !GetGame().IsServer())
			return;

		if (m_Frontera_ScopeMode == ThermalScopeMode.OFF)
			return;

		// Only reset mode if battery is truly gone or drained (quantity == 0)
		if (!Thermal_Util.HasAnyBatteryAttached(this))
		{
			m_Frontera_ScopeMode = ThermalScopeMode.OFF;
			SetSynchDirty();
		}
	}

	// =========================================================
	// NET SYNC
	// =========================================================

	override void OnVariablesSynchronized()
	{
		super.OnVariablesSynchronized();

		if (!GetGame() || !GetGame().IsClient())
			return;

		if (m_Frontera_ScopeMode_Last != m_Frontera_ScopeMode)
			m_Frontera_ScopeMode_Last = m_Frontera_ScopeMode;

		// Mirror EM state for client-side checks
		if (HasEnergyManager())
		{
			ComponentEnergyManager em = GetCompEM();
			if (em)
			{
				bool shouldBeOn = (m_Frontera_ScopeMode != ThermalScopeMode.OFF);
				if (shouldBeOn && !em.IsSwitchedOn())
					em.SwitchOn();
				else if (!shouldBeOn && em.IsSwitchedOn())
					em.SwitchOff();
			}
		}
	}

	// =========================================================
	// RPC — server-authoritative mode toggle
	// =========================================================

	override void OnRPC(PlayerIdentity sender, int rpc_type, ParamsReadContext ctx)
	{
		if (rpc_type == THERMALSCOPE_RPC_TOGGLE)
		{
			if (!GetGame() || !GetGame().IsServer())
				return;

			// Read desired mode from RPC param
			Param1<int> data = new Param1<int>(0);
			if (!ctx.Read(data))
				return;

			int requestedMode = data.param1;

			// Resolve controlling player
			PlayerBase player = null;
			if (sender)
				player = Thermal_Util.GetPlayerByIdentity(sender);

			if (!player)
			{
				array<Man> players = new array<Man>();
				GetGame().GetPlayers(players);
				foreach (Man m : players)
				{
					PlayerBase p = PlayerBase.Cast(m);
					if (p && Thermal_Util.IsOpticInHandsOrOnHandsWeapon(p, this))
					{
						player = p;
						break;
					}
				}
			}

			if (!player)
				return;

			// Security: only allow toggle if optic is in hands or on weapon
			if (!Thermal_Util.IsOpticInHandsOrOnHandsWeapon(player, this))
				return;

			// If requesting ON mode (thermal or NV), check power
			int wantMode = requestedMode;
			if (wantMode != ThermalScopeMode.OFF)
			{
				bool requiresBattery = false;
				string cfgPath = "CfgVehicles " + GetType() + " thermalRequiresBattery";
				if (GetGame().ConfigIsExisting(cfgPath))
					requiresBattery = (GetGame().ConfigGetInt(cfgPath) == 1);

				if (requiresBattery)
				{
					bool hasPower = true;
					if (HasEnergyManager())
					{
						ComponentEnergyManager em2 = GetCompEM();
						hasPower = Thermal_Util.HasPower(this, em2) || Thermal_Util.HasAnyBatteryAttached(this) || (em2 && em2.CanWork());
					}

					if (!hasPower)
						wantMode = ThermalScopeMode.OFF;
				}
			}

			// Apply EM state
			if (HasEnergyManager())
			{
				ComponentEnergyManager em3 = GetCompEM();
				if (em3)
				{
					if (wantMode != ThermalScopeMode.OFF)
					{
						if (!em3.IsSwitchedOn())
							em3.SwitchOn();
					}
					else
					{
						if (em3.IsSwitchedOn())
							em3.SwitchOff();
					}
				}
			}

			m_Frontera_ScopeMode = wantMode;
			SetSynchDirty();
			return;
		}

		super.OnRPC(sender, rpc_type, ctx);
	}
}
