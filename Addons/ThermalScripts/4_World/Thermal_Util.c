// FILE: ThermalScripts/4_World/Thermal_Util.c
// PURPOSE:
//   Shared helpers for reliably detecting thermal optics and checking power.
// NOTES:
//   We intentionally do NOT rely on custom actions being added via SetActions() because many mods
//   override ItemBase/Weapon_Base.SetActions() and forget super.SetActions().
//   Instead, we extend existing vanilla actions (weapon flashlight / turn on while in hands).

class Thermal_Util
{
	static bool IsThermalOptic(ItemOptics optic)
	{
		if (!optic)
			return false;

		if (!GetGame())
			return false;

		string cls = optic.GetType();

		// Prefer cfgVehicles (vanilla optics live here)
		string pathV = "CfgVehicles " + cls + " thermalScope";
		if (GetGame().ConfigIsExisting(pathV) && GetGame().ConfigGetInt(pathV) == 1)
			return true;

		// Fallback: some mods define optics under cfgWeapons
		string pathW = "CfgWeapons " + cls + " thermalScope";
		if (GetGame().ConfigIsExisting(pathW) && GetGame().ConfigGetInt(pathW) == 1)
			return true;

		return false;
	}

	static bool HasAnyBatteryAttached(ItemBase device)
	{
		if (!device)
			return false;

		if (!device.GetInventory())
			return false;

		// Primary: dedicated BatteryD slot (vanilla Battery9V uses quantity/charge, not always EnergyManager).
		EntityAI battEnt = device.FindAttachmentBySlotName("BatteryD");
		ItemBase batt = ItemBase.Cast(battEnt);
		if (batt)
		{
			// Quantity-based batteries (e.g., Battery9V): treat >0 as valid power.
			if (batt.GetQuantity() > 0)
				return true;

			// Some power sources still expose EnergyManager.
			if (batt.HasEnergyManager())
			{
				ComponentEnergyManager bem = batt.GetCompEM();
				if (bem && bem.CanWork())
					return true;
			}
		}

		// Fallback: any attached item with a WORKING EnergyManager is a valid power source.
		int c = device.GetInventory().AttachmentCount();
		for (int i = 0; i < c; i++)
		{
			EntityAI att = device.GetInventory().GetAttachmentFromIndex(i);
			ItemBase ib = ItemBase.Cast(att);
			if (!ib) continue;

			if (!ib.HasEnergyManager()) continue;
			ComponentEnergyManager em = ib.GetCompEM();
			if (em && em.CanWork())
				return true;
		}

		return false;
	}

	static bool HasPower(ItemBase device, ComponentEnergyManager em)
	{
		if (!device || !em)
			return false;

		// Best signal: EnergyManager already resolved an energy source
		if (em.GetEnergySource())
			return true;

		// Physical power present (battery attached) even if EM is strict
		if (HasAnyBatteryAttached(device))
			return true;

		return false;
	}

	static ItemOptics FindThermalOpticOnWeapon(ItemBase weapon)
	{
		if (!weapon)
			return null;

		if (!weapon.GetInventory())
			return null;

		// Fast path: common optic slots
		EntityAI att;
		ItemOptics optic;

		att = weapon.FindAttachmentBySlotName("weaponOptics");
		if (Class.CastTo(optic, att) && IsThermalOptic(optic))
			return optic;

		att = weapon.FindAttachmentBySlotName("weaponOpticsHunting");
		if (Class.CastTo(optic, att) && IsThermalOptic(optic))
			return optic;

		// Compatibility path: scan all attachments (covers modded slot names)
		int c = weapon.GetInventory().AttachmentCount();
		for (int i = 0; i < c; i++)
		{
			att = weapon.GetInventory().GetAttachmentFromIndex(i);
			if (!att) continue;

			if (Class.CastTo(optic, att) && IsThermalOptic(optic))
				return optic;
		}

		return null;
	}

	static ItemOptics ResolveThermalFromActionItem(ItemBase item)
	{
		if (!item)
			return null;

		// Weapon in hands -> resolve attached optic
		if (item.IsInherited(Weapon_Base))
			return FindThermalOpticOnWeapon(item);

		// Optic itself
		ItemOptics optic;
		if (Class.CastTo(optic, item) && IsThermalOptic(optic))
			return optic;

		return null;
	}


	// ----------------------------
	// Multiplayer validation helpers
	// ----------------------------
	static PlayerBase GetPlayerByIdentity(PlayerIdentity id)
	{
		if (!id)
			return null;

		if (!GetGame())
			return null;

		array<Man> players = new array<Man>();
		GetGame().GetPlayers(players);

		foreach (Man m : players)
		{
			PlayerBase p = PlayerBase.Cast(m);
			if (p && p.GetIdentity() == id)
				return p;
		}
		return null;
	}

	static bool IsOpticInHandsOrOnHandsWeapon(PlayerBase player, ItemOptics optic)
	{
		if (!player || !optic)
			return false;

		ItemBase hands = ItemBase.Cast(player.GetItemInHands());
		if (!hands)
			return false;

		if (hands == optic)
			return true;

		if (hands.IsInherited(Weapon_Base))
		{
			if (!hands.GetInventory())
				return false;
				
			int c = hands.GetInventory().AttachmentCount();
			for (int i = 0; i < c; i++)
			{
				EntityAI att = hands.GetInventory().GetAttachmentFromIndex(i);
				if (att == optic)
					return true;
			}
		}
		return false;
	}

	// ----------------------------
	// Server-side mode set (authoritative, used for SP/offline)
	// ----------------------------
	static void ServerSetThermalMode(ItemOptics optic, PlayerIdentity sender, int requestedMode)
	{
		if (!optic)
			return;

		// For ThermalScope_V2: set mode directly on the scope
		ThermalScope_V2 ts = ThermalScope_V2.Cast(optic);
		if (ts)
		{
			// Power check for non-OFF modes
			int wantMode = requestedMode;
			if (wantMode != ThermalScopeMode.OFF)
			{
				bool requiresBattery = false;
				if (GetGame())
				{
					string cfgPath = "CfgVehicles " + optic.GetType() + " thermalRequiresBattery";
					if (GetGame().ConfigIsExisting(cfgPath))
						requiresBattery = (GetGame().ConfigGetInt(cfgPath) == 1);
				}

				if (requiresBattery && optic.HasEnergyManager())
				{
					ComponentEnergyManager em = optic.GetCompEM();
					bool hasPower = HasPower(optic, em) || HasAnyBatteryAttached(optic) || (em && em.CanWork());
					if (!hasPower)
						wantMode = ThermalScopeMode.OFF;
				}
			}

			// Apply EM state
			if (optic.HasEnergyManager())
			{
				ComponentEnergyManager em2 = optic.GetCompEM();
				if (em2)
				{
					if (wantMode != ThermalScopeMode.OFF && !em2.IsSwitchedOn())
						em2.SwitchOn();
					else if (wantMode == ThermalScopeMode.OFF && em2.IsSwitchedOn())
						em2.SwitchOff();
				}
			}

			ts.Frontera_SetScopeMode(wantMode);
			return;
		}

		// Fallback for non-V2 optics: simple EM toggle
		if (!optic.HasEnergyManager())
			return;

		ComponentEnergyManager emFallback = optic.GetCompEM();
		if (!emFallback)
			return;

		if (requestedMode == ThermalScopeMode.OFF)
		{
			if (emFallback.IsSwitchedOn())
				emFallback.SwitchOff();
		}
		else
		{
			if (!emFallback.IsSwitchedOn())
				emFallback.SwitchOn();
		}

		optic.SetSynchDirty();
	}

}
