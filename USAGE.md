# dnf5-si — Quick Reference

A one-page cheat sheet for checking, disabling, and re-enabling `dnf5-si`.

## Check Status

### Is the extension active?

```bash
dnf5 install --assumeno vim-enhanced 2>&1 | grep -E "vim-enhanced|gpm-libs|vim-common"
```

| Output contains | Meaning |
|-----------------|---------|
| `MB`, `kB`      | ✅ Active (decimal / SI units) |
| `MiB`, `KiB`    | ❌ Disabled (binary / IEC units) |

### Is the wrapper in use?

```bash
which dnf5
```

Expected: `/usr/local/bin/dnf5`

If it prints `/usr/bin/dnf5`, run `hash -r` and try again.

### Is the shared library actually loaded?

```bash
LD_DEBUG=bindings dnf5 install --assumeno vim-enhanced 2>&1 | grep format_size
```

Expected line:

```
binding file /usr/bin/dnf5 [0] to /usr/lib64/dnf5-si/libdnf5-si.so [0]: ...
```

### Show current configuration

```bash
cat /etc/dnf5-si/config           # system-wide
cat ~/.config/dnf5-si/config      # per-user (if present)
echo "$DNF5_SI_UNITS"             # environment variable (empty = unset)
```

---

## Disable

Priority order: **environment variable > per-user config > system config**.

### A. For a single command (environment variable)

```bash
DNF5_SI_UNITS=0 dnf5 install --assumeno vim-enhanced
```

- Applies only to that one command.
- Not persistent.

### B. Per-user (persistent)

```bash
mkdir -p ~/.config/dnf5-si
echo "enabled=no" > ~/.config/dnf5-si/config
```

- Affects only the current user.
- Applies to all terminals and all `dnf5` invocations.

### C. System-wide (persistent)

```bash
sudo sed -i 's/^enabled=yes/enabled=no/' /etc/dnf5-si/config
```

- Affects all users.
- Requires `sudo`.

> Note: `sudo dnf5 ...` may bypass the wrapper if `sudo`'s `secure_path`
> does not include `/usr/local/bin`. Such commands already show `MiB`.

---

## Enable

### Undo method A (environment variable)

Nothing to do — the setting was only for that one command.

### Undo method B (per-user config)

```bash
rm ~/.config/dnf5-si/config
```

Or, to keep the file:

```bash
echo "enabled=yes" > ~/.config/dnf5-si/config
```

### Undo method C (system config)

```bash
sudo sed -i 's/^enabled=no/enabled=yes/' /etc/dnf5-si/config
```

---

## Install / Uninstall

```bash
# Install (from project root)
sudo bash scripts/install.sh

# Uninstall
sudo bash scripts/uninstall.sh
```

After installing, run `hash -r` in any already-open shell.

---

## Summary Table

| Task                          | Command |
|-------------------------------|---------|
| Is it active?                 | `dnf5 install --assumeno vim-enhanced` → `MB` or `MiB`? |
| Is the wrapper in use?        | `which dnf5` → `/usr/local/bin/dnf5` |
| Is the library loaded?        | `LD_DEBUG=bindings dnf5 ... 2>&1 \| grep format_size` |
| Disable for one command       | `DNF5_SI_UNITS=0 dnf5 ...` |
| Disable per-user              | `mkdir -p ~/.config/dnf5-si && echo "enabled=no" > ~/.config/dnf5-si/config` |
| Disable system-wide           | `sudo sed -i 's/^enabled=yes/enabled=no/' /etc/dnf5-si/config` |
| Enable per-user               | `rm ~/.config/dnf5-si/config` |
| Enable system-wide            | `sudo sed -i 's/^enabled=no/enabled=yes/' /etc/dnf5-si/config` |
| Install                       | `sudo bash scripts/install.sh` |
| Uninstall                     | `sudo bash scripts/uninstall.sh` |