# Development

Use [Blood](https://github.com/anomalyco/blood) v0.0.25 and a C compiler on Linux or macOS. The workspace includes the image library and its verification dependency in `deps/`.

```sh
blood check
blood test -k syntheraqr
blood test                   # include vendored package tests
blood lint
blood build -o /tmp/syntheraqr
/tmp/syntheraqr --version
```

## Architecture

| Source | Responsibility |
| --- | --- |
| `src/main.blood` | CLI, banner, stdin, output and preview dispatch |
| `src/util.blood` | Color and format parsing, system viewer |
| `src/qr.blood` | Matrix, finder masks, shapes, pixel layout, colors and Lanczos rendering |
| `src/output.blood` | Raster encoders, JPEG flattening and SVG paths |
| `src/decode.blood` | Image decoding and luminance conversion |
| `src/terminal.blood`, `src/block.blood` | Kitty protocol and ANSI half-block previews |
| `src/completions.blood` | Completion scripts for five shells |
| `src/update.blood` | GitHub release selection, validation and atomic replacement |
| `src/roundtrip_tests.blood` | Application regression tests |
| `ffi/` | qrcodegen, quirc and native terminal and executable-path helpers |

The CLI uses the Blood image package for PNG, JPEG, WebP and resampling. The C sources in `package.blood` are linked at build time. No external QR utility is needed.

## Release preparation

Keep the package version in `package.blood` and `VERSION` in `src/update.blood` in sync. Test each platform before publishing a tag named `vX.Y.Z`. The updater expects assets named `syntheraqr-<os>-<arch>` with OS `linux` or `macos` and architecture `x86_64` or `aarch64`. Keep local builds out of commits.
