# Fluid contact and buoyancy

The two components have separate jobs. **VWV Fluid Interaction** reports fluid contact to your Blueprint; it never changes character movement, movement mode, gravity, speed or velocity. **VWV Buoyancy** applies pontoon forces to a simulated rigid body such as a boat. Neither component changes voxel generation or fluid propagation. No Unreal Water System dependency, water PhysicsVolume, per-cell actor, swimming implementation, damage or underwater effects are added.

For executed build and test coverage, see [Release validation](../integration/status.md). These components provide contact and force contracts; your character and boat integration still needs gameplay testing.

## Character events

After rebuilding/restarting, open your character Blueprint, choose **Add Component > VWV Fluid Interaction**, and compile/save that Blueprint. No replacement character or movement component is required.

The component finds the first VWV World once when unassigned, retrying at most once per second if none is available. With multiple worlds, set **Voxel World** explicitly in BeginPlay or on the placed actor. It uses the current scaled character capsule, including crouching. Non-character actors can disable **Use Character Capsule** and specify **Probe Component**, **Feet Offset** and **Head Offset**. Set **Head Probe** to a camera/eye component if head immersion should follow it.

Select the component and add its events in your character's Event Graph:

- **On Entered Fluid**: receives the new contact state. Use it to run your own movement/gameplay logic.
- **On Exited Fluid**: receives the previous contact state, including its fluid ID/definition.
- **On Fluid Changed**: contact continues but the dominant fluid changes; supplies the old/new stable IDs.
- **On Head Entered Fluid / On Head Exited Fluid**: supplies the corresponding point sample. Changing fluid while the head stays immersed sends an exit for the old head fluid and an enter for the new one.
- **On Immersion Changed**: supplies the state when contact, sampled immersed fraction or data availability changes.
- **On Data Availability Changed**: distinguishes missing chunk data from dry air.

Read **State** for the latest feet/body/head samples, dominant definition/ID, **Immersion Fraction**, and **Data Available**. The body fluid takes precedence when wet; otherwise the most frequently sampled contact wins (stable sample-order tie break). Default **Body Samples** is five evenly spaced midpoint samples; the fraction estimates immersed length along the body segment, not exact capsule volume. Endpoint contacts can trigger entry even while this fraction is zero. The default tick interval is 0.05 seconds; change the normal component tick interval or call **Refresh Fluid State** explicitly if needed.

When any required probe is unknown, `State.bDataAvailable` becomes false and contact fields retain the last valid reading. No false exit is synthesized. Check availability before using retained values. Valid data resumes ordinary transitions. **Reset Fluid State** explicitly clears contact and sends exits; component deactivation also resets it. This is deliberately not a character physics policy: your Blueprint decides whether to preserve swimming, wait or handle missing terrain differently.

## Boats and physics objects

1. Open your boat/object Blueprint. Use a mesh/primitive with a suitable collision shape, enable **Simulate Physics**, enable gravity, and set its mass as desired. A simulated mesh root is the simplest setup.
2. Add **VWV Buoyancy**. Set **Target Component** to that primitive when necessary; otherwise the component uses the simulated root/first simulated primitive. The implementation targets one rigid body, not a multi-bone ragdoll.
3. Set **Voxel World** when auto-discovery is ambiguous.
4. Arrange **Float Points** around the hull. Positions are relative to the simulated component, so they move/rotate with the boat. Radius is in world centimetres; scaling the body scales point positions, not radii. The initial four points are at `(±100, ±50, -30)` cm with radius 50 cm. These are starting values, not hull fitting. Use **Draw Float Points** on a placed actor, or enable **Draw Debug** during play, to inspect them.
5. Tune the point radii/count/lift multipliers against the body's mass. Leave water collision disabled on the Fluid Definition. Normal terrain/body collision still applies.

Each point approximates a spherical displacement volume. A bounded query from its bottom finds the contiguous fluid surface in the loaded voxel column. The submerged spherical-cap fraction changes continuously as the point crosses that surface. A 50 cm radius sphere displaces approximately 0.524 cubic metres when full, supporting about 524 kg in density-1000 water before multipliers/caps. Four such points give approximately 2,094 kg of full-submersion support. Overlapping spheres intentionally add displacement; they do not compute a watertight hull.

Lift uses `density (kg/m³) × displaced volume (m³) × gravity (cm/s²)`, applied at each point to produce pitch/roll response. **Max Lift Acceleration** caps total lift distributed by point volume (default 4,000 cm/s²). This can limit maximum support. Zero disables that cap. Density/multiplier and float geometry, rather than an automatic mass adjustment, determine equilibrium.

Linear drag uses the body's velocity at the point relative to any configured fluid current; angular drag damps rotation separately. Rates are weighted by submerged volume and limited against the current component delta time. Default acceleration caps are 4,000 cm/s² for linear drag and 20 radians/s² for angular drag; zero disables a cap. **Apply Lift**, **Apply Linear Drag**, and **Apply Angular Drag** can be toggled independently. The component does not overwrite the primitive's own damping or physics settings. Keep the buoyancy tick interval at its default zero for per-frame pre-physics forces.

Debug spheres are cyan when wet, red when known dry, and yellow when required fluid data is unavailable. **Point States**, **Submerged Fraction**, **Wet Point Count**, and **Unknown Point Count** expose the result. Fraction is weighted by configured displacement volume. Only the first 64 points are processed; a few widely spaced points normally suffice. Per-point evaluation searches at most 64 cells upwards and never requests chunks.

## Per-fluid settings

On any **VWV Fluid Definition**, expand **Interaction**:

- **Supports Buoyancy** gates lift, leaving contact detection and drag available.
- **Density** defaults to 1,000 kg/m³. Set it independently for custom water/lava/other liquids; IDs/names are not hardcoded.
- **Linear Drag / Angular Drag** default to 1.5 / 1.0 per second at full immersion.
- **Current Speed** defaults to zero. An optional nonzero value supplies an authored cm/s velocity along non-source cells' stored flow direction for point drag. Stationary sources/reservoirs have no current. This is not a measured physical fluid velocity.

Gameplay can inspect the same definition and its existing gameplay tags in character events. These coefficients do not change propagation, fluid levels, source status or water shaders. Interaction reads definitions on the game thread; no UObject references are added to individual voxels.

## World-space query

On a VWV World, **Sample Fluid At World Location** accepts Unreal world centimetres and returns **Data Available** plus `FVWVFluidPointSample`. It uses the actor transform/voxel size, correct floor conversion for negative coordinates, actual loaded block/fluid edits and the same shared-corner heights/quad triangle split as the water mesh.

Known dry air or solid returns true with `Inside Fluid=false`; unknown voxel/partial-surface neighbor data returns false. Points above a partial cell's rendered surface count as dry. Default **Max Surface Search Cells=0** only samples that cell; a nonzero value scans upwards through the same contiguous fluid ID, capped at 64. If a search stops at its limit or unavailable upper data, **Surface Resolved=false** and **Depth** is only a known filled lower bound. It never substitutes global sea level or floods a cave. **Surface Location** is the top of the contiguous fluid volume, including a ceiling or interface with another fluid; it does not necessarily indicate open air.

The buoyancy component only applies a point force when the surface resolves or known depth proves that the full sphere is submerged. Otherwise that point is unknown and applies no force. Queries do not generate missing terrain, consult procedural fallback, mutate fluids or perform a whole-world search. These APIs/components are game-thread only.

## Limits and manual verification

Keep the boat/contact region's voxel data loaded, including vertical chunks crossing the surface. Existing terrain preload is useful before enabling boat physics. Unknown points do not freeze the body, invent water or stop gravity; streaming policy belongs to your game.

Pontoon displacement samples one fluid column per point and treats its top as a local surface. It approximates sloped water and shore edges, supports different fluids at different pontoons, and does not integrate a hull across stacked fluid types or thin fluid layers below a dry probe. Wave-shader motion is visual and does not displace these queries. Use positive voxel-world scale; point sampling rejects zero/negative scales. The buoyancy force follows world gravity; the surface sampling follows the voxel world's up axis. Ordinary upright/yaw-rotated worlds are the intended boat setup.

No boat propulsion/steering, automatic hull fitting, force substepping, physics replication, character swimming, breathing/drowning, lava hazards, underwater post-process or finite-volume fluid solver is included. **Apply Forces On Authority Only** is enabled by default; it is a force-admission rule, not a networking implementation. Multiple buoyancy components on the same rigid body would add their forces.

After rebuilding, manually bind character events and enter/leave different fluids, including head immersion and chunk boundaries. For buoyancy, place a single simulated box/boat with adjusted float points onto generated or placed water, inspect lift/roll/drag and contact with land, and revisit loaded/unloaded boundaries. These instructions do not imply that your character or boat integration has been tested. See the release validation record for checks executed against this version.


---

[Version and validation](../integration/status.md) · [API reference](../reference/index.md)
