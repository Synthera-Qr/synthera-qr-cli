# Install

## Build from source

To try the Blood Edition before it appears in a release, install [Blood](https://github.com/anomalyco/blood) v0.0.25 and a C compiler. From the repository root, run

```sh
blood build
./syntheraqr --version
mkdir -p ~/.local/bin
install -m 755 ./syntheraqr ~/.local/bin/syntheraqr
```

Add `~/.local/bin` to your PATH if needed.

## Published releases

The Linux and macOS installer downloads a published binary. It may be older than the source on `dev`.

```sh
curl -fsSL https://syntheraqr.netlify.app/install | bash
```

Set `SYNTHERAQR_DEST` to override the default destination of `~/.local/bin`.

## Updating

```sh
syntheraqr update --check     # compare versions without installing
syntheraqr update             # install a newer release
syntheraqr update --force     # reinstall the latest published release
```

The Blood updater uses `curl` over HTTPS and requires write access to the installation directory. It stages the matching asset alongside the executable, runs it with `--version`, checks its banner, then atomically replaces the executable. This sanity check does not verify a digital signature.

`--check` takes precedence over `--force`. Using `--force` alone can downgrade a development build to an older release.
