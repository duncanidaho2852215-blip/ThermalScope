class CfgPatches
{
	class Test_Scope
	{
		units[] = {};
		weapons[] = {};
		requiredVersion = 0.1;
		requiredAddons[] = {"DZ_Data","DZ_Weapons_Optics","DZ_Gear_Optics","ThermalScripts"};
	};
};

class CfgVehicles
{
	class ItemOptics;

	class ThermalScope_V2 : ItemOptics
	{
		thermalScope = 1;
		thermalRequiresBattery = 1;

		scope = 2;
		displayName = "ThermalScope V2";
		descriptionShort = "Battery powered optic with Thermal and Night Vision modes. Press T while scoped to cycle modes.";

		model = "Test_Scope\FLIR\FLIR_Scope.p3d";

		// hiddenSelections for dynamic BDC texture swap per zoom level
		// "scope" matches the P3D selection name in FLIR_Reticle_v3.p3d
		hiddenSelections[] = {"scope"};
		hiddenSelectionsTextures[] = {"Test_Scope\Reticle\bdc_reticle_10x.paa"};

		attachments[] = {"BatteryD"};

		inventorySlot[] = {
			"weaponOptics",
			"weaponOpticsHunting",
			"weaponOpticsAK",
			"weaponOpticsM4",
			"weaponOpticsCrossbow",
			"weaponOpticsMosin",
			"weaponOpticsSVD",
			"weaponOpticsKar98",
			"weaponOpticsFAL",
			"weaponOpticsLAR",
			"weaponOpticsBlaze",
			"weaponOpticsSKS",
			"weaponOpticsVSS",
			"weaponOpticsMP5",
			"pistolOptics"
		};

		rotationFlags = 17;
		reversed = 0;
		weight = 1000;
		itemSize[] = {3,2};

		animClass = "Binoculars";
		simulation = "itemoptics";
		absorbency = 0;

		repairableWithKits[] = {5,2};
		repairCosts[] = {30,25};

		opticType = 1;
		optics = 1;

		ContinuousActions[] = {236};
		dispersionModifier = -0.00025;
		dispersionCondition = "true";
		recoilModifier[] = {1, 1, 1};
		swayModifier[] = {1, 1, 1};

		memoryPointCamera = "eyeScope";
		cameraDir = "cameraDir";

		class AnimationSources
		{
			class hide
			{
				source = "user";
				initPhase = 0;
				animPeriod = 0.01;
			};
		};

		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 100;
					healthLevels[] =
					{
						{1.0, {"DZ\weapons\attachments\data\scope_alpha_clear_ca.paa","DZ\weapons\attachments\data\terra.rvmat"}},
						{0.7, {}},
						{0.5, {"DZ\weapons\attachments\data\scope_alpha_damaged_ca.paa","DZ\weapons\attachments\data\terra_damage.rvmat"}},
						{0.3, {}},
						{0.0, {"DZ\weapons\attachments\data\scope_alpha_destroyed_ca.paa","DZ\weapons\attachments\data\terra_destruct.rvmat"}}
					};
				};
			};
		};

		class OpticsInfo
		{
			memoryPointCamera = "eyeScope";
			cameraDir = "cameraDir";

			// P3D approach (same as vanilla HuntingOptic)
			// P3D tiles texture 2x2 — crosshair data must be on texture EDGES
			useModelOptics = 1;
			modelOptics = "Test_Scope\Reticle\opticview_longrange_custom.p3d";
			preloadOpticType = "Preload2DOptic_Longrange";

			opticsDisablePeripherialVision = 0.67;
			opticsPPEffects[] = {"OpticsCHAbera3", "OpticsBlur1"};
			opticsFlare = 1;

			// Zoom: 4x (CQB) → 30x (spotting), 18 geometrically-spaced steps (ratio ≈ 1.126x per step)
			// Auto-zoom steps through these gradually with adaptive speed
			opticsZoomMin = 0.09815;        // 4x zoom (minimum/widest)
			opticsZoomMax = 0.01312;        // 30x zoom (maximum/tightest)
			opticsZoomInit = 0.09815;       // Initial zoom level (starts at 4x)

			discretefov[] = {
				0.09815,  // step 0:  4.0x
				0.08718,  // step 1:  4.5x
				0.07744,  // step 2:  5.1x
				0.06880,  // step 3:  5.7x
				0.06112,  // step 4:  6.4x
				0.05429,  // step 5:  7.2x
				0.04823,  // step 6:  8.2x
				0.04284,  // step 7:  9.2x
				0.03806,  // step 8:  10.3x
				0.03381,  // step 9:  11.6x
				0.03003,  // step 10: 13.1x
				0.02668,  // step 11: 14.7x
				0.02370,  // step 12: 16.6x
				0.02106,  // step 13: 18.7x
				0.01871,  // step 14: 21.0x
				0.01662,  // step 15: 23.6x
				0.01476,  // step 16: 26.6x
				0.01312   // step 17: 30.0x
			};
			discreteInitIndex = 0;

			distanceZoomMin = 100;
			distanceZoomMax = 3000;

			discreteDistance[] = {100, 200, 300, 400, 500, 600, 700, 800, 900, 1000, 1100, 1200, 1300, 1400, 1500};
			discreteDistanceInitIndex = 1;

			PPMaskProperties[] = {0.5, 0.5, 0.47, 0.1};
			PPLensProperties[] = {0.075, 0.15, 0, 0};
			PPBlurProperties = 0.3;
		};

		class EnergyManager
		{
			hasIcon = 1;
			switchOnAtSpawn = 0;
			isPassiveDevice = 0;
			energyUsagePerSecond = 0.01;
			plugType = 1;
			powerSocketsCount = 1;
			compatiblePlugTypes[] = {1, 2};
			attachmentAction = 0;
			updateInterval = 1;
		};
	};
};
