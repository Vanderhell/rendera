# Functional guide

Rendera groups 18 independent operations into five practical areas:

- **Animation:** normalized cubic easing and tick-based ping-pong progress.
- **Raster and glyph metrics:** vertical nonzero run scans and row-byte/pixel-size calculations.
- **Color conversion:** HSV/HSL fixed-point inputs to RGB byte channel values.
- **Integer layout:** centering, fit/cover scaling, letterboxing, margins and padding with checked dimensions.
- **Text metrics:** cursor placement, advance summation, line counting and wrap-index lookup.

Each implementation is a separate C source file. Include only the required operation header and compile the corresponding source for direct source integration. All public names use the `rendera_` namespace. See [API Reference](API_REFERENCE.md) for exact arithmetic and failure behavior.
