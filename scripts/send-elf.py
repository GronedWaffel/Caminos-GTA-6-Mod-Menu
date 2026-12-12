#!/usr/bin/env python3
"""Send the compiled CAMINOS PS5 ELF payload over TCP to elfldr."""
import argparse
import pathlib
import socket
import sys


def main() -> int:
    parser = argparse.ArgumentParser(description="Send CAMINOS ELF payload to a PS5 running elfldr.")
    parser.add_argument("host", help="PS5 IP address (e.g. 192.168.1.50)")
    parser.add_argument("--port", type=int, default=9021, help="elfldr TCP port (default: 9021)")
    parser.add_argument(
        "--elf",
        type=pathlib.Path,
        default=pathlib.Path(__file__).resolve().parent.parent / "build" / "Caminos.elf",
        help="Path to compiled ELF payload (default: build/Caminos.elf)",
    )
    args = parser.parse_args()

    if not args.elf.is_file():
        print(f"Error: ELF not found at {args.elf}. Run scripts/build-ingame-menu.sh first.", file=sys.stderr)
        return 1

    data = args.elf.read_bytes()
    with socket.create_connection((args.host, args.port), timeout=10) as sock:
        sock.sendall(data)
    print(f"Sent {len(data)} bytes ({args.elf.name}) to {args.host}:{args.port}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
