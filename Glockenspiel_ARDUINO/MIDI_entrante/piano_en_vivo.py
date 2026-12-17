import time
import mido
import serial

# Evita el cierre de python-rtmidi en Python 3.13 usando el motor de pygame
mido.set_backend('mido.backends.pygame')

PUERTO_ARDUINO = 'COM9' 

MAPA_BLANCAS = {
    0: '0',   # DO
    2: '1',   # RE
    4: '2',   # MI
    5: '3',   # FA
    7: '4',   # SOL
    9: '5',   # LA
    11: '6'   # SI
}

#Listamos todos los puertos MIDI disponibles
entradas_midi = mido.get_input_names()
print("Puertos MIDI detectados:", entradas_midi)

if not entradas_midi:
    raise RuntimeError("No se detecta ningún piano MIDI conectado por USB.")

puertos_reales = [p for p in entradas_midi if 'microsoft' not in p.lower()]
nombre_piano = 'Minilab3 MIDI'
print(f"--> Conectando al piano: {nombre_piano}")

# 2. Conectar con Arduino y hacer un golpe de prueba
arduino = serial.Serial(PUERTO_ARDUINO, 115200)
time.sleep(2)

print("Listo. Toca teclas blancas en el piano (Ctrl+C para salir)...")

try:
    with mido.open_input(nombre_piano) as puerto_midi:
        for msg in puerto_midi:
            if msg.type == 'note_on' and msg.velocity > 0:
                nota_base = msg.note % 12

                if nota_base in MAPA_BLANCAS:
                    canal = '7' if (nota_base == 0 and msg.note >= 72) else MAPA_BLANCAS[nota_base]
                    arduino.write(canal.encode())
                    print(f"Tecla MIDI {msg.note} -> Servo {canal}")
                else:
                    print(f"Tecla negra ({msg.note}) ignorada")

except KeyboardInterrupt:
    print("\nCerrando conexión...")
finally:
    arduino.close()