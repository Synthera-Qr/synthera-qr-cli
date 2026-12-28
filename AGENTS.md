# AGENTS.md

SyntheraQr is a Blood CLI for generating, styling, previewing and decoding QR codes. Read [the development guide](docs/development.md) for the source map and build commands. The web reference is [SyntheraQr](https://github.com/goldstac/SyntheraQr) using qr-code-styling 1.5.0.

## Workflow

- Use Blood v0.0.25. Run `blood check`, `blood test -k syntheraqr` and `blood lint`. Use a temporary output path for build checks. Keep generated executables out of commits.
- Update the README and relevant docs when flags or behavior change.
- Keep comments focused on non-obvious protocol or shape logic.
- Keep the vendored packages in `deps/` separate from application code. Register native symbols in `package.blood`.

## Rendering and CLI behavior

- Keep raster and SVG module shapes, finder masks and neighbor-aware rounded styles consistent with the web version. Keep finder rings and center dots styled module by module.
- Defaults are 260 px, margin 4 px, ECC M, foreground #0f172a and background #f8fafc. Center integer-sized modules. Reject canvases too small for the matrix.
- Use a diagonal per-module gradient and a userSpaceOnUse SVG gradient spanning the matrix. Flatten JPEG transparency onto white.
- Saved images keep their margin. Re-render previews with zero margin at 512 px for Kitty or twice the terminal columns for half-blocks.
- Honor force-block before force-kitty, environment hints and the live probe. Only probe when both streams are terminals. Restore termios and keep Kitty chunks within 4096 bytes.
- Keep redirected image bytes separate from diagnostics. Prompt for one line only on interactive stdin.
- Preserve the five completion targets and the updater’s check-only path, version sanity check and atomic replacement.

## Social / announcements

- When the user asks for a tweet announcing a release or website update,
  draft it in chat (not in this file). Style: punchy opener, what's new in
  bullet form, a usage/install one-liner, hashtags (#OpenSource #Blood #QRCode
  #DevTools #Terminal). Keep the tone energetic but factual.

## Related resources

- Web repo: https://github.com/goldstac/SyntheraQr (context source for look &
  feature parity)
- Kitty graphics protocol spec: https://sw.kovidgoyal.net/kitty/graphics-protocol/
