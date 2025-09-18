#!/usr/bin/env python3
# -*- coding: utf-8 -*-

import socket
import struct
import msvcrt   # leitura de teclado no Windows

# =========================
# Configuração de rede/OSC
# =========================
BROADCAST_IP = "192.168.8.255"
PORT = 7000

ADDR_INT = "/composition/layers/1/clips/4/connect"
ADDR_FLOAT = "/composition/layers/1/clips/4/video/opacity"

CONNECT_KEYS = ['1','2']
SCALE_KEYS = ['q','w','e','r','t','y','u','i','o','p','[']

# ==============
# Funções OSC
# ==============
def _pad_osc_string(s: bytes) -> bytes:
    s += b'\x00'
    pad = (4 - (len(s) % 4)) % 4
    return s + (b'\x00' * pad)

def _osc_typetag(args):
    tags = [',']
    for a in args:
        if isinstance(a, int):
            tags.append('i')
        elif isinstance(a, float):
            tags.append('f')
        elif isinstance(a, str):
            tags.append('s')
    return _pad_osc_string(''.join(tags).encode('utf-8'))

def _osc_argblob(args):
    out = bytearray()
    for a in args:
        if isinstance(a, int):
            out += struct.pack(">i", a)
        elif isinstance(a, float):
            out += struct.pack(">f", a)
        elif isinstance(a, str):
            out += _pad_osc_string(a.encode('utf-8'))
    return bytes(out)

def build_osc_message(address, *args):
    addr = _pad_osc_string(address.encode('utf-8'))
    tags = _osc_typetag(args)
    data = _osc_argblob(args)
    return addr + tags + data

def make_broadcast_socket():
    s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    s.setsockopt(socket.SOL_SOCKET, socket.SO_BROADCAST, 1)
    s.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
    return s

def send_osc(sock, address, *args):
    pkt = build_osc_message(address, *args)
    sock.sendto(pkt, (BROADCAST_IP, PORT))
    print(f"[OSC] {address} {args}")

# ============
# Programa
# ============
def main():
    print(f"\nOSC Broadcast para {BROADCAST_IP}:{PORT}")
    print("Controles:")
    print("  1..2 -> conectar/desconectar")
    print("  q..[ -> escala 0.0..1.0")
    print("  ESC -> sair\n")

    sock = make_broadcast_socket()

    # mapa das teclas q..[ para valores 0..1
    steps = len(SCALE_KEYS) - 1
    scale_values = {k: i/steps for i,k in enumerate(SCALE_KEYS)}

    while True:
        if msvcrt.kbhit():
            ch = msvcrt.getch()

            # ESC = b'\x1b'
            if ch == b'\x1b':
                print("Saindo do programa...")
                break

            try:
                key = ch.decode('utf-8').lower()
            except:
                continue

            if key == CONNECT_KEYS[0]:
                send_osc(sock, ADDR_INT, 1)
            elif key == CONNECT_KEYS[1]:
                send_osc(sock, ADDR_INT, 0)
            elif key in scale_values:
                val = scale_values[key]
                send_osc(sock, ADDR_FLOAT, val)
            else:
                print(f"(ignorado) tecla '{repr(key)}'")

    sock.close()

if __name__ == "__main__":
    main()
