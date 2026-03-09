// FILE: ThermalScripts/4_World/PlayerBase_Thermal.c
// PURPOSE:
//  - Store thermal/NV state on PLAYER (not camera, since camera instances change!)
//  - Client entrypoint for ThermalScope toggle (keybind)

modded class PlayerBase
{
	// Is player looking through a thermal-capable optic right now?
	protected bool m_Frontera_ThermalScopeView;

	// Active overlay mode on this player (camera reads this)
	protected int m_Frontera_OverlayMode; // ThermalScopeMode enum

	// Client-side predicted desired mode (instant feedback on key press)
	protected int   m_Frontera_DesiredMode; // ThermalScopeMode enum
	protected float m_Frontera_DesiredModeAt;

	// --- Thermal scope view (are we looking through thermal optic?) ---
	void Frontera_SetThermalScopeView(bool state)
	{
		m_Frontera_ThermalScopeView = state;

		// If scope view ends, kill overlay state immediately
		if (!state)
		{
			m_Frontera_OverlayMode = ThermalScopeMode.OFF;
		}
	}

	bool Frontera_GetThermalScopeView()
	{
		return m_Frontera_ThermalScopeView;
	}

	// --- Desired mode (client prediction) ---
	int Frontera_GetDesiredMode()
	{
		return m_Frontera_DesiredMode;
	}

	float Frontera_GetDesiredModeAge()
	{
		if (!GetGame())
			return 9999.0;

		float now = GetGame().GetTime() * 0.001;
		return now - m_Frontera_DesiredModeAt;
	}

	void Frontera_SetDesiredMode(int mode)
	{
		m_Frontera_DesiredMode = mode;
		if (GetGame())
			m_Frontera_DesiredModeAt = GetGame().GetTime() * 0.001;
	}

	// --- Overlay mode (what the camera should render) ---
	void Frontera_SetOverlayMode(int mode)
	{
		m_Frontera_OverlayMode = mode;
	}

	int Frontera_GetOverlayMode()
	{
		return m_Frontera_OverlayMode;
	}

	// --- Config RPC handler (server sends config on connect) ---
	override void OnRPC(PlayerIdentity sender, int rpc_type, ParamsReadContext ctx)
	{
		if (rpc_type == THERMALSCOPE_RPC_CONFIG)
		{
			if (GetGame() && GetGame().IsClient())
			{
				ThermalScopeConfig.ReceiveFromRPC(ctx);
				DayZPlayerImplement.Frontera_ApplyConfig();
			}
			return;
		}
		super.OnRPC(sender, rpc_type, ctx);
	}

	// --- HUD message (bottom-left system chat) ---
	protected void Frontera_ShowModeMessage(int mode)
	{
		if (!GetGame())
			return;
		if (!GetGame().GetMission())
			return;

		string msg = "[Scope] " + ThermalScopeMode_Name(mode);

		// Trigger local chat message event (bottom-left chat widget)
		// CCDirect = 1 (direct channel), displayed in chat area
		Param4<int, string, string, string> chatParams = new Param4<int, string, string, string>(1, "", msg, "");
		GetGame().GetMission().OnEvent(ChatMessageEventTypeID, chatParams);
	}

	// ----------------------------
	// Keybind -> request toggle
	// ----------------------------
	void Frontera_RequestToggleThermal()
	{
		ItemBase hands = ItemBase.Cast(GetItemInHands());
		ItemOptics optic = Thermal_Util.ResolveThermalFromActionItem(hands);

		if (!optic)
			return;

		// Cycle to next mode
		int nextMode = ThermalScopeMode_Next(m_Frontera_DesiredMode);
		Frontera_SetDesiredMode(nextMode);

		// Show HUD message immediately (client prediction)
		Frontera_ShowModeMessage(nextMode);

		// Immediate visual feedback: set overlay and force tick
		if (IsInOptics())
		{
			Frontera_SetOverlayMode(nextMode);
			// PlayerBase IS-A DayZPlayerImplement, call directly
			Frontera_ForceThermalTickNow();
		}

		// SP/offline: direct toggle with mode
		if (!GetGame() || !GetGame().IsMultiplayer())
		{
			Thermal_Util.ServerSetThermalMode(optic, null, nextMode);
			return;
		}

		// MP: send RPC with desired mode
		if (GetGame().IsClient())
		{
			optic.RPCSingleParam(THERMALSCOPE_RPC_TOGGLE, new Param1<int>(nextMode), true);
		}
	}
}
