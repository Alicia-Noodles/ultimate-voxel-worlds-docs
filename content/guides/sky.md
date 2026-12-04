# Stylized sky (Blueprints and materials)

Placed in `/Game/M_Test`: **Stylized Sky**, using `/Game/StylizedSky/BP_StylizedSky`.
No C++ changes or runtime Python are required.

## Controls

Select **Stylized Sky** in the Outliner. Its Details panel exposes:

- **01 Time**: Time Of Day in hours (0 midnight, 6 sunrise, 12 noon, 18 sunset); Sun Azimuth rotates the sun path; Animate Time enables the cycle; Day Length Minutes controls the full 24-hour cycle. Default: 09:30, animation off, 20 minutes.
- **02 Celestial**: Sun Size and Moon Size are angular diameters in degrees. Stars Intensity controls the procedural night stars.
- **03 Palette**: Zenith Colour, Horizon Colour, Night Zenith, Night Horizon, Sunset Colour, Gradient Power and Sky Brightness.
- **04 Lighting**: Sunlight/Moonlight Intensity and Colour; Ambient Intensity and Night Ambient Intensity. Sun and moon lighting follows the drawn squares. Only the light above the horizon is visible.
- **05 Fog**: Fog Density and Fog Start Distance in centimetres. The fog colour follows the day/night horizon palette.

Changes preview immediately through the Construction Script. Gameplay calls **UpdateSky** from a 0.1-second looping timer. **AdvanceTime** uses elapsed game time and wraps the hour at 24. The dome follows the player camera; fog stays at the actor's height. Place one sky actor per level.

For exposure, select the **Exposure** component in the Blueprint. Auto Exposure Min/Max Brightness are both **EV100 1**, with compensation 0. Equal bounds lock exposure. Local exposure contrast scales are 1; bloom is low; motion blur is disabled.

## Assets and existing scene

- `M_StylizedSky`: opaque, two-sided, Unlit, Is Sky. Its Custom material node contains HLSL for the gradient, squares, moon craters, dusk and stars. This is shader code, not C++.
- `MI_StylizedSky`: assigned to SkyDome. The Blueprint creates a dynamic instance through Set Parameter Value on Materials.
- SkyDome uses the engine sphere at a 100 km radius, with collision, shadows and distance-field influence disabled.
- SunLight and MoonLight are movable directional lights with atmosphere indices 0 and 1.
- AmbientLight is a movable Sky Light using Real Time Capture.
- The original DirectionalLight_0 and SkyLight_0 remain in the map with visibility disabled; original sun atmosphere contribution and original sky real-time capture are also disabled.
- Existing **SkyAtmosphere** and **VolumetricCloud**, including `/UltimateVoxelWorlds/Materials/MI_BlockClouds`, are retained. Cloud height, material, wind and coverage are unchanged.

The Blueprint owns its lights so it can be reused. Disable any other active sun/ambient lights when adding it to another level. Add SkyAtmosphere and the existing cloud actor separately if needed.



---

[Version and validation](../integration/status.md) · [API reference](../reference/index.md)
