#!/usr/bin/env python
"""
Lee la trama binaria enviada por el STM32F4 desde TIMER_PROCEDIMIENTOS.

Formato de trama (10 bytes):
  [0] = 0xAA                # cabecera alta
  [1] = 0x55                # cabecera baja
  [2:4] = adc1_codigo[0]    # uint16 little-endian
  [4:8] = frecuencia        # float32 little-endian (IEEE 754)
  [8]   = checksum          # suma de bytes [0..7] modulo 256
  [9]   = 0x0D              # byte final

Uso:
  python leer_serial.py COM3 921600
"""

import sys
import struct
import serial
import serial.tools.list_ports


def encontrar_puerto():
    """Lista puertos serie disponibles."""
    puertos = serial.tools.list_ports.comports()
    if not puertos:
        return None
    print("Puertos serie disponibles:")
    for p in puertos:
        print(f"  {p.device} - {p.description}")
    return puertos[0].device


def leer_trama(ser):
    """Sincroniza con la cabecera 0xAA 0x55 y lee una trama completa."""
    # Sincronizacion: buscar cabecera
    while True:
        b = ser.read(1)
        if b == b'\xAA':
            b2 = ser.read(1)
            if b2 == b'\x55':
                break

    # Leer el resto de la trama: 2 (ADC) + 4 (float) + 1 (checksum) + 1 (final)
    datos = ser.read(8)
    if len(datos) != 8:
        raise TimeoutError("No llegaron suficientes bytes despues de la cabecera")

    return b'\xAA\x55' + datos


def decodificar_trama(trama):
    """Decodifica y verifica la trama; retorna (adc, frecuencia) o None si falla."""
    if len(trama) != 10:
        return None

    cabecera = trama[0:2]
    adc_raw = trama[2:4]
    frec_raw = trama[4:8]
    checksum_rx = trama[8]
    final = trama[9]

    if cabecera != b'\xAA\x55':
        return None
    if final != 0x0D:
        return None

    # Verificar checksum
    checksum_calc = sum(trama[0:8]) & 0xFF
    if checksum_calc != checksum_rx:
        print(f"[WARN] Checksum erroneo: calc={checksum_calc:02X} rx={checksum_rx:02X}")
        return None

    adc = struct.unpack('<H', adc_raw)[0]
    frecuencia = struct.unpack('<f', frec_raw)[0]
    return adc, frecuencia


def main():
    if len(sys.argv) >= 2:
        puerto = sys.argv[1]
    else:
        puerto = encontrar_puerto()
        if puerto is None:
            print("No se encontro ningun puerto serie. Especifica uno manualmente.")
            print("Ejemplo: python leer_serial.py COM3 115200")
            sys.exit(1)

    baudrate = int(sys.argv[2]) if len(sys.argv) >= 3 else 115200

    print(f"Abriendo {puerto} a {baudrate} baudios...")
    with serial.Serial(puerto, baudrate, timeout=1.0) as ser:
        print("Esperando tramas... Ctrl+C para salir.\n")
        while True:
            try:
                trama = leer_trama(ser)
                resultado = decodificar_trama(trama)
                if resultado:
                    adc, frec = resultado
                    print(f"ADC={adc:5d}  Frec={frec:10.3f} Hz  | bytes={trama.hex()}")
            except KeyboardInterrupt:
                print("\nSaliendo...")
                break
            except Exception as e:
                print(f"[ERROR] {e}")


if __name__ == "__main__":
    main()
