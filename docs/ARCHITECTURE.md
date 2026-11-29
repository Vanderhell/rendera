# Architecture

The library is a C99 static target with 18 explicitly listed production translation units. Public declarations live in self-contained headers under `include/rendera/`; the pre-release compatibility alias header has been removed. Internal interpolation support is private under `src/internal/`.

Operations use fixed-width integer types and caller-owned buffers. There is no required heap, operating-system service, global mutable state or external production dependency. CMake exposes `Rendera::Rendera`, supports `add_subdirectory()`, installation and `find_package(Rendera CONFIG)`. Tests and examples are opt-in.

The historical headers, module snapshots and source catalogs are retained under `tests/` for migration/oracle review and are excluded from the installed include tree and production target.
