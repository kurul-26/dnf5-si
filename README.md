# dnf5-si

For a quick command reference, see [USAGE.md](USAGE.md).

Display DNF5 download sizes and transfer speeds using **decimal (SI)** units
(kB, MB, GB) instead of **binary (IEC)** units (KiB, MiB, GiB).

## Motivation

By default, DNF5 reports download sizes and speeds using binary units based
on powers of 1024 (KiB, MiB, GiB). Storage vendors and network speed
measurements commonly use decimal units based on powers of 1000 (kB, MB, GB).

This project makes DNF5 match the decimal convention, so that `1.9 MiB` is
shown as `2.0 MB` — the same number a network engineer or a storage spec sheet
would report.

## How it works

`dnf5-si` consists of two components:

1. **`libdnf5-si.so`** — a shared library that intercepts
   `libdnf5::cli::utils::units::format_size_aligned()` and
   `libdnf5::cli::utils::units::to_size()` via `LD_PRELOAD`, and reformats the
   sizes with decimal (SI) units.
2. **`/usr/local/bin/dnf5`** and **`/usr/local/bin/dnf`** — wrapper scripts
   that set `LD_PRELOAD` and invoke the real `/usr/bin/dnf5`. Wrapping both
   names ensures SI units apply whether you type `dnf5` or `dnf` (on
   Fedora 41+, `/usr/bin/dnf` is a symlink to `dnf5`).

Because `/usr/local/bin` comes before `/usr/bin` in the default `PATH`, users
simply type `dnf5` or `dnf` and get SI units automatically, with no extra
commands.

## Installation

Requirements: Fedora 45+ with DNF5, `cmake`, `gcc-c++`, `make`.

```bash
git clone https://github.com/kurul-26/dnf5-si.git
cd dnf5-si
mkdir -p build && cd build
cmake ..
make
cd ..
sudo bash scripts/install.sh
```

After installation, run `hash -r` in any already-open shell (or open a new
terminal).

## Usage

Just use `dnf5` as usual:

```bash
$ dnf5 download --destdir=/tmp bash
 bash-0:5.3.15-2.fc45.x86_64  100% | 1,9 MB/s | 2,0 MB | 00m01s
```

### Disabling

There are three ways to revert to the original binary (IEC) units:

1. **Per-command (environment variable):**
   ```bash
   DNF5_SI_UNITS=0 dnf5 download bash
   ```

2. **Per-user (config file):**
   ```bash
   mkdir -p ~/.config/dnf5-si
   echo "enabled=no" > ~/.config/dnf5-si/config
   ```

3. **System-wide (config file):**
   ```bash
   sudo sed -i 's/^enabled=yes/enabled=no/' /etc/dnf5-si/config
   ```

### Uninstalling

```bash
sudo bash scripts/uninstall.sh
```

## Configuration

| Path                        | Scope          |
|-----------------------------|----------------|
| `/etc/dnf5-si/config`       | System-wide    |
| `~/.config/dnf5-si/config`  | Per-user       |
| `DNF5_SI_UNITS` env var     | Current command|

Each level overrides the previous one. `enabled=yes|no` is the only option.

## Project layout

```
dnf5-si/
├── CMakeLists.txt
├── LICENSE
├── README.md
├── config/
│   └── dnf5-si.conf
├── scripts/
│   ├── dnf5-wrapper.sh
│   ├── install.sh
│   └── uninstall.sh
└── src/
    └── dnf5_si_intercept.cpp
```

## Supported versions

Tested with:

- Fedora 45
- DNF5 5.4.x
- libdnf5-cli 5.4.x

The library intercepts the following C++ symbols from `libdnf5-cli`:

- `_ZN7libdnf53cli5utils5units19format_size_alignedB5cxx11El`
- `_ZN7libdnf53cli5utils5units7to_sizeEl`

If DNF5 changes these symbols in a future major release, the library will
need to be updated. You can check the symbols on your system with:

```bash
nm -D /usr/lib64/libdnf5-cli.so | grep -E "format_size_aligned|to_size"
```

## Known limitations

- The `LD_PRELOAD` interception depends on the C++ symbol names
  `_ZN7libdnf53cli5utils5units19format_size_alignedB5cxx11El` and
  `_ZN7libdnf53cli5utils5units7to_sizeEl`. If DNF5 changes these symbols in a
  future major release, the library will need to be updated.
- Commands invoked via `sudo` may bypass the wrapper if `sudo`'s `secure_path`
  does not include `/usr/local/bin`.
- DNF5 reports download speeds in bytes/second. `dnf5-si` only changes the
  unit prefix (MiB/s → MB/s); it does not convert between bits and bytes.

## Disclaimer

This project is not affiliated with, endorsed by, or sponsored by the Fedora
Project or Red Hat, Inc. "Fedora" and "DNF5" are trademarks or registered
trademarks of Red Hat, Inc. or its subsidiaries.

## License

MIT — see [LICENSE](LICENSE).

## Contact

For questions, bug reports, or suggestions, please contact:

**fatih.kurul.26@hotmail.com**