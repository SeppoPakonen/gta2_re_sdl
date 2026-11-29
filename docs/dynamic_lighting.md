# Dynamic Lighting (modern build)

The modern SDL/OpenGL build renders the original day/night lighting. The 32-bit VC6 matching
build is unaffected: everything here is inside `GTA2_MODERN_BUILD` code or `Source/hal/`.

## Controls

- `--noon` / `--dusk` on the command line override the setting.
- Otherwise the `lighting` value in the screen settings (`GameLoop_Initialize`, default `1` = dusk).
  `0` selects noon.
- Setting `GTA2_SCREEN_LIGHTS` (any value) in the environment enables the Phase 1 screen-space light overlay.
  It is off by default so it does not double-count with Phase 2.
- `gGbhLightIntensityScale` (`Source/gbh_graphics.cpp`, currently `1/3`) scales the per-vertex
  light strength.

## Pipeline

1. **Ambient.** `pgbh_SetAmbient` stores the ambient level. The fragment shader multiplies the
   colour by `u_ambient`, which is 1.0 for HUD and frontend.
2. **World lights.** `Light.cpp` (`SubmitLightsInArea_4D6E50`) calls `pgbh_AddLight` for each light
   in view. `pgbh_ResetLights` clears the list at z-layer 0 (`MapRenderer.cpp`).
3. **Per-vertex light (Phase 2).** `ComputeVertexLight()` in `gbh_graphics.cpp` runs for each world
   quad, tile part and triangle. It packs an `0xFFRRGGBB` colour into `HalVertex.spec`, sets the
   draw flag `kHalDrawPerVertexLit`, and the shader adds it after the ambient multiply. The renderer
   reads it as the `a_light` attribute with the `u_lightEnabled` uniform (`Source/hal/OpenGLRenderer.cpp`).
5. **Car light overlay.** `Sprite::Draw_59EFF0` re-draws a car's light pixels with flag `128`, from a
   car damage texture, only when dusk is on. The bridge maps exactly that case to
   `kHalDrawCarOverlay`; the renderer draws it additively and does not dim it by ambient.

### Modern draw flags

The game already uses the low bits of the quad flag word (`Draw.cpp` `quad_flag`:
`fit_to_texture` = `0x10000`, `texture_filtering` = `0x20000`, plus the lighting bit `0x8000`).
Modern-only flags must therefore use bits the game never sets. They live in
`Source/hal/HalTypes.hpp`:

- `kHalDrawPerVertexLit` = `0x100000`
- `kHalDrawCarOverlay` = `0x400000`

Before adding a flag, grep the whole of `Source/` for the value. An earlier version reused
`0x10000`/`0x20000`, which lit and blended ordinary HUD sprites.
4. **Phase 1 overlay.** When `GTA2_SCREEN_LIGHTS` is set, `Bridge_gbh_EndScene` calls
   `DrawLights` to draw the screen-space light pools.

### World position reconstruction

The legacy projection (`MapRenderer` `VertProjector`) stores `invZ` in `Vert.z`. Each vertex's world
position is recovered from its projected x/y and that `invZ`, so no matched code is edited:

```
invZ = 1 / (camZ + (8 - wz))     ->  wz = camZ + 8 - 1/invZ
sx   = (wx - camX) * scale * invZ + cx  ->  wx = camX + (sx - cx) / (scale * invZ)
sy   = (wy - camY) * scale * invZ + cy  ->  wy = camY + (sy - cy) / (scale * invZ)
```

Each light contributes `attenuation * (intensity / 255) * gGbhLightIntensityScale`, where
`intensity` is the low byte of `SLight::field_0`.

## Not yet implemented

The player's cigarette ember is not implemented. It was skipped at the user's request, and the original
mechanism was not investigated. `ParticleManager::SpawnCigaretteSmokePuff_5406B0` is the smoke puff only.

Car headlights and taillights are done (task 06-07), confirmed on screen at dusk. They are gated by
the texture test in `Bridge_gbh_DrawQuad`, so if they stop showing, check that the overlay draw still
uses flag `128` and a car damage texture.

## Verifying

```bash
./scripts/build_linux64.sh          # must end with "Done: build_debug/gta2"
./build_debug/gta2 --noon           # flat, fully lit
./build_debug/gta2 --dusk           # darker scene with light pools
```

A full-frame brightness mean is a rough check only. Noon is stable at about 0.270. Dusk varies
between about 0.09 and 0.21 because of the fade-in timing, so compare crops around the lights
when judging a change.

Changes to `Source/sprite.cpp` or `Source/MapRenderer.cpp` must not alter matched code. Run
`python3 build.py` and confirm the match count is unchanged.
