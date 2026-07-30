#!/usr/bin/env python3
"""CLI para ler/escrever parâmetros de animação do borne-m57 via VIA raw HID.

Uso:
  anim-config.py list                  lista todos os parâmetros
  anim-config.py get <nome>            lê um parâmetro
  anim-config.py set <nome> <valor>    escreve um parâmetro

Requer: pip install hid
"""

import struct
import sys

try:
    import hid
except ImportError:
    sys.exit("erro: biblioteca 'hid' não instalada. Execute: pip install hid")

# === identificação USB ===
VID        = 0x6401
PID        = 0x45D4
USAGE_PAGE = 0xFF60
USAGE_ID   = 0x61

# === constantes do protocolo VIA ===
CMD_SET_VALUE = 0x07
CMD_GET_VALUE = 0x08
CHANNEL       = 0x00  # id_custom_channel
PACKET_SIZE   = 32

# === mapeamento value_id → (nome, struct.fmt, size_bytes) ===
# Deve bater com o enum anim_value_id em borne_anim_config.h
VALUE_MAP = {
    0x01: ("splash_speed",           'B', 1),  # uint8
    0x02: ("splash_ms",              'H', 2),  # uint16
    0x03: ("splash_radius",          'B', 1),  # uint8
    0x04: ("thumb_pop",              'B', 1),  # uint8
    0x05: ("thumb_base",             'B', 1),  # uint8
    0x06: ("thumb_half",             'H', 2),  # uint16
    0x07: ("heatmap_decay_ms",       'H', 2),  # uint16
    0x08: ("heatmap_brightness_cap", 'B', 1),  # uint8
    0x09: ("mod_blend_ms",           'H', 2),  # uint16
    0x0A: ("lock_blink_period_ms",   'H', 2),  # uint16
}

NAME_TO_ID = {v[0]: k for k, v in VALUE_MAP.items()}


def find_device():
    """Enumera dispositivos HID e retorna o primeiro que bate usage_page+usage."""
    for d in hid.enumerate(VID, PID):
        if d['usage_page'] == USAGE_PAGE and d['usage'] == USAGE_ID:
            return d
    return None


def send_command(dev, cmd, value_id, value_bytes=b''):
    """Envia um comando VIA custom value e retorna a resposta de 32 bytes."""
    packet = bytearray(PACKET_SIZE)
    packet[0] = cmd
    packet[1] = CHANNEL
    packet[2] = value_id
    packet[3:3 + len(value_bytes)] = value_bytes
    dev.write(bytes(packet))
    return bytes(dev.read(PACKET_SIZE, timeout_ms=1000))


def cmd_list(dev):
    """Lista todos os parâmetros e seus valores atuais."""
    print(f"{'parâmetro':<24} {'valor':>8}  {'id':>4}")
    print("-" * 40)
    for vid in sorted(VALUE_MAP.keys()):
        name, fmt, size = VALUE_MAP[vid]
        resp = send_command(dev, CMD_GET_VALUE, vid)
        if not resp or len(resp) < 3 + size:
            print(f"{name:<24} {'(timeout)':>8}  {vid:#04x}")
            continue
        val = struct.unpack('<' + fmt, resp[3:3 + size])[0]
        print(f"{name:<24} {val:>8}  {vid:#04x}")


def cmd_get(dev, name):
    """Lê um parâmetro específico."""
    if name not in NAME_TO_ID:
        print(f"erro: parâmetro desconhecido '{name}'")
        print(f"conhecidos: {', '.join(sorted(NAME_TO_ID.keys()))}")
        return 1

    vid = NAME_TO_ID[name]
    _vname, fmt, size = VALUE_MAP[vid]
    resp = send_command(dev, CMD_GET_VALUE, vid)

    if not resp or len(resp) < 3 + size:
        print(f"erro: timeout ao ler '{name}'")
        return 1

    if resp[0] == 0xFF:
        print(f"erro: comando não reconhecido pelo firmware")
        return 1

    val = struct.unpack('<' + fmt, resp[3:3 + size])[0]
    print(val)
    return 0


def cmd_set(dev, name, value):
    """Escreve um parâmetro."""
    if name not in NAME_TO_ID:
        print(f"erro: parâmetro desconhecido '{name}'")
        print(f"conhecidos: {', '.join(sorted(NAME_TO_ID.keys()))}")
        return 1

    vid = NAME_TO_ID[name]
    _vname, fmt, size = VALUE_MAP[vid]

    # valida faixa
    if fmt == 'B' and (value < 0 or value > 255):
        print(f"erro: '{name}' é uint8 (0-255), recebeu {value}")
        return 1
    if fmt == 'H' and (value < 0 or value > 65535):
        print(f"erro: '{name}' é uint16 (0-65535), recebeu {value}")
        return 1

    packed = struct.pack('<' + fmt, value)
    resp = send_command(dev, CMD_SET_VALUE, vid, packed)

    if not resp:
        print(f"erro: timeout ao escrever '{name}'")
        return 1

    if resp[0] == 0xFF:
        print(f"erro: comando não reconhecido pelo firmware")
        return 1

    # verifica se o valor foi aplicado
    return cmd_get(dev, name)


def print_usage():
    print(__doc__)


def main():
    if len(sys.argv) < 2:
        print_usage()
        sys.exit(1)

    cmd = sys.argv[1]

    if cmd in ('help', '--help', '-h'):
        print_usage()
        return

    dev_info = find_device()
    if dev_info is None:
        sys.exit("erro: teclado não encontrado. Conecte o borne-m57 via USB.")

    try:
        dev = hid.device()
        dev.open_path(dev_info['path'])
    except Exception as e:
        sys.exit(f"erro: não foi possível abrir o dispositivo: {e}")

    try:
        if cmd == 'list':
            return cmd_list(dev)

        if len(sys.argv) < 3:
            print_usage()
            return 1

        name = sys.argv[2]

        if cmd == 'get':
            return cmd_get(dev, name)

        if cmd == 'set':
            if len(sys.argv) < 4:
                print(f"uso: anim-config.py set <nome> <valor>")
                return 1
            try:
                value = int(sys.argv[3])
            except ValueError:
                print(f"erro: valor inválido '{sys.argv[3]}'")
                return 1
            return cmd_set(dev, name, value)

        print(f"erro: comando desconhecido '{cmd}'")
        print_usage()
        return 1

    finally:
        dev.close()


if __name__ == '__main__':
    sys.exit(main())
