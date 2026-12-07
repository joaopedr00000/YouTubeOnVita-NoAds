# V8 Atomic GC laboratory — Cobalt 25.50

Experimental only, no release and no proven fix. Branch based on main 82cc53e1, preserving fork storage and SponsorBlock/AdBlock. Cobalt revision 762d9bfda894dd22cc5d47200f9994c3027514eb. The prior four DFSR=7 failures at old ELF offset 0x95a194 persisted despite page-granular protection. Serial GC beta had only 15 minutes of preliminary device validation.

This candidate adds --single-threaded-gc and --noincremental_marking to the existing V8 initialization list. The pinned V8 flag definitions confirm both flags; no security protection is weakened. Disabling incremental marking may increase UI pauses and memory pressure. Do not interpret the new ELF's crash offsets using the old binary.

## Test on hardware
Back up existing data; experimental IDs YTNS00003 (Full) and YTNS00004 (Lite). Current fork config root is ux0:data/youtubevita-noads-v2/. Close and reopen app after each config change. Keep other settings identical (same hardware, plugins, network, quality, sequence of videos; initially disable SponsorBlock and leave AdBlock setting consistent).
1. Existing serial GC beta, JIT enabled: control, 30 min and 30 video switches. Note older native build/identity is a confounder.
2. New atomic GC lab, JIT enabled: same workload, 30 min, 30 switches, repeat twice if no crash.
3. Same exact new lab VPK, JIT disabled: edit cobalt_config.txt, set jit=0 and confirm YTV_LIFECYCLE_CONFIG jit=0 at next boot. Repeat. Restore jit=1 afterward.
4. If stable, 60 min mixed Shorts, normal videos, quality changes and optional SponsorBlock separately. Track crash count, time to crash, switches, dropped frames, responsiveness and memory. Test Full first; Lite separately.
Preserve cobalt_boot.log and starboard15.log (and _prev if app restarted), exact package and private dump. Do not post raw dumps publicly. Compare matching runtime SHA, PC instruction and DFAR; no assumption that identical offset identifies the same function across builds.

Research: https://v8.dev/blog/concurrent-marking and https://v8.dev/blog/trash-talk ; pinned flags https://github.com/youtube/cobalt/blob/762d9bfda894dd22cc5d47200f9994c3027514eb/v8/src/flags/flag-definitions.h .
