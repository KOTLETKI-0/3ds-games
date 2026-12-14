# Fortnite Demake — Alpha 0.1 (Nintendo 3DS)

A small, original, Fortnite-inspired 3D island exploration prototype for Nintendo 3DS homebrew.
This first playable milestone focuses on a third-person character, a low-poly island, cabins,
trees, and collectible crystals. It has no online multiplayer or combat.

## Controls
- Circle Pad: move around the island
- C-Stick: rotate the camera
- A: collect a nearby crystal
- START: exit

## Build on GitHub (phone-friendly)
1. Upload the contents of this folder into the root of your `3ds-games` repository.
2. Make sure `.github/workflows/build.yml` is included.
3. Open the repository's **Actions** tab.
4. Select **Build Fortnite Demake for 3DS** and press **Run workflow**.
5. When it finishes, open the run and download the `fortnite-demake-alpha01` artifact.
6. Extract it and copy `fortnite-demake.3dsx` to your 3DS SD card.

## Notes
- Requires a Nintendo 3DS with a homebrew environment to run `.3dsx` files.
- Built with devkitARM, libctru, and Citro3D.
- This is Alpha 0.1: simple colored low-poly geometry, no imported character models yet.
