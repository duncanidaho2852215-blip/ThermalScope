class CfgPatches
{
	class ThermalScripts
	{
		units[] = {};
		weapons[] = {};
		requiredVersion = 0.1;
		requiredAddons[] = {"DZ_Data","DZ_Scripts"};
	};
};

class CfgMods
{
	class ThermalScripts
	{
		dir = "ThermalScripts";
		picture = "";
		action = "";
		hideName = 1;
		hidePicture = 1;
		name = "ThermalScripts";
		credits = "Frontera";
		author = "Frontera";
		authorID = "0";
		version = "1.1";
		extra = 0;
		type = "mod";

		dependencies[] = {"Game","World","Mission"};

		inputs = "ThermalScripts\data\inputs.xml";

		class defs
		{
			class gameScriptModule
			{
				value = "";
				files[] = {"ThermalScripts/3_Game"};
			};
			class worldScriptModule
			{
				value = "";
				files[] = {"ThermalScripts/4_World"};
			};
			class missionScriptModule
			{
				value = "";
				files[] = {"ThermalScripts/5_Mission"};
			};
		};
	};
};
