# YouTubeOnVita-NoAds v0.0.5-beta.1 — Stability Update

**Public beta / pré-release pública. The PSP2Crash issue is NOT confirmed fixed.**

## English

This update focuses on Cobalt/V8 stability rather than adding features. The maintainer reports no crashes during the recent physical PS Vita tests, including a session of approximately 30 minutes. This is encouraging, but not proof that all crashes have been eliminated. Please report any recurring crashes.

- Retains the verified Atomic GC Cobalt runtime: serial garbage collection and incremental marking disabled.
- Hardens native Starboard mutexes, semaphores, memory ordering and thread/configuration initialization.
- Adds a circular VM diagnostic journal, independent of verbose logging.
- Defaults to three CPU cores for stability testing; JIT remains enabled and configurable. Optional CapUnlocker test: set `cpu_cores=4` in `ux0:data/youtubevita-noads-v2/cobalt_config.txt` and restart. Four-core stability is not yet validated.
- Preserves the existing UI, hardware video decoding, NoAds runtime and optional SponsorBlock.
- Known issue: some portrait video decoder configurations can fail; further testing is needed. Non-incremental GC may cause UI pauses.

## Português (Brasil)

Atualização focada na estabilidade do Cobalt/V8, sem mudanças na interface. Durante os testes recentes no PS Vita físico, incluindo uma sessão de aproximadamente 30 minutos, o mantenedor não presenciou nenhum crash. É um resultado positivo, mas **ainda não podemos afirmar que os PSP2Crash foram definitivamente corrigidos**.

- Coleta de lixo serial, com marcação incremental desativada.
- Correções na sincronização de threads, mutexes, semáforos e inicialização de configurações.
- Novos logs circulares de operações de memória.
- Três núcleos por padrão durante os testes de estabilidade. JIT ativo e quarto núcleo opcional via `cpu_cores=4` no arquivo de configuração acima. Estabilidade com quatro núcleos ainda não confirmada.
- Interface, decodificação por hardware e recursos existentes preservados.
- Limitação conhecida: alguns vídeos verticais podem falhar ao inicializar o decodificador; pausas de interface durante GC são possíveis.

## Installation / Instalação

Choose Full or Lite. These are the **experimental laboratory packages**, with separate Title IDs `YTNS00003` (Full) and `YTNS00004` (Lite) and data root `ux0:data/youtubevita-noads-v2/`. They do not replace the production title IDs. Back up your data before installing; do not delete the older app or session files. Requires kubridge and libshacccg as documented by the original project.

If a crash occurs, retain `cobalt_boot.log`, `starboard15.log`, their previous versions, `vm_trace_a.log`, `vm_trace_b.log`, and the full `.psp2dmp` privately. Raw memory dumps may contain session credentials; do not post them publicly.

## Verification / Verificação

Exact, unchanged Full/Lite VPKs from successful [Actions run 49083322516](https://github.com/joaopedr00000/YouTubeOnVita-NoAds/actions/runs/49083322516), commit `32dc9d097be3fe324cbe7035f27d5653115ce464`. Host synchronization and VM tests, compilation, package identity and runtime hash checks passed. Cobalt SHA-256: `2b99fac8439e291e91346dee0f92cd48b6a3e579279dd67be5557c663beff3bf`. Hardware observations are preliminary; no claim of a permanent crash fix.

## Credits / Créditos

Original application and principal developer: [Wolff's Room — YouTubeOnVita](https://github.com/WolffsRoom/YouTubeOnVita). Thanks to the Cobalt, V8, VitaSDK, vitaGL, kubridge and PS Vita homebrew communities, and everyone testing and reporting issues. Independent fork, unaffiliated with Google, YouTube, Sony or the original developer.
