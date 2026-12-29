"""Validate the merged image's declared flash layout; no device access."""
import json
from pathlib import Path

build = Path("build")
merged = Path("dist/firmware.bin").read_bytes()
args = json.loads((build / "flasher_args.json").read_text())
assert args["flash_settings"]["flash_size"] == "16MB", args["flash_settings"]
files = {int(k, 0): v for k, v in args["flash_files"].items()}
assert {0x0, 0x8000, 0x10000} <= files.keys(), files
assert 0 < len(merged) <= 16 * 1024 * 1024
assert merged[0] == 0xE9, "missing bootloader image magic"
end = 0
for offset, name in sorted(files.items()):
    raw = (build / name).read_bytes()
    assert offset >= end and offset + len(raw) <= len(merged), (offset, name)
    if offset != 0:  # esptool may update the bootloader flash header
        assert merged[offset:offset + len(raw)] == raw, name
    print(f"PASS segment {offset:#010x}: {name} ({len(raw)} bytes)")
    end = offset + len(raw)
for marker in (b"J03_BOOT", b"J03_READY", b"J03_CONNECTED", b"J03_STATE"):
    assert marker in merged, marker
print("PASS merged image layout and diagnostic markers")
