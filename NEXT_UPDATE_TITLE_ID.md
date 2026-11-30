# Pending: next regular update

Do not implement, build, deploy or release this migration separately now. Include it in the next normal update before publishing.

- Current shared ID(s): `YTVCB0001, YTVCB0002 and shared laboratory IDs`
- Proposed new ID(s): `YTNS00001 (main), YTNS00002 (Lite), distinct laboratory IDs` (verify uniqueness and Vita nine-character format before use).
- Data separation: Audit and isolate downloads, cache and settings.

## Checklist
- [ ] Audit all production and experimental package IDs, packaging definitions, hardcoded runtime paths, update checks and workflows.
- [ ] Use independent unique IDs for production and laboratory packages.
- [ ] Isolate storage, logs, caches and credentials; keep upstream data intact. Offer explicit optional migration of non-sensitive data; require reauthentication where necessary.
- [ ] Explain in README and release notes that the new ID installs a separate bubble and existing users may need to install the new VPK manually.
- [ ] Validate the final VPK param.sfo in CI and test coexistence with upstream on physical Vita hardware.
- [ ] Preserve upstream credits and licenses.
- [ ] Build and test only as part of the next regular update.
