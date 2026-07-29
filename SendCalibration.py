import serial
import json
import time

# Configurações da porta (Ajuste a porta COM ou /dev/ttyUSB conforme o seu SO)
PORTA_SERIAL = 'COM4'  # No Linux/Mac use ex: '/dev/ttyUSB0'
BAUDRATE = 115200

def enviar_calibracao(a_val: float, b_val: float):
    try:
        # Abre a conexão serial
        ser = serial.Serial(PORTA_SERIAL, BAUDRATE, timeout=2)
        print(f"Conectado à porta {PORTA_SERIAL}. Aguardando reinício do ESP8266...")
        
        # Abertura da porta serial no ESP8266 pode provocar um reset.
        # Aguarda 2 segundos para estabilização.
        time.sleep(2) 

        # Monta o payload JSON
        payload = {
            "A": a_val,
            "B": b_val
        }
        
        # Converte para string e adiciona a quebra de linha ('\n')
        mensagem = json.dumps(payload) + "\n"
        
        print(f"Enviando dados: {payload}")
        ser.write(mensagem.encode('utf-8'))
        
        # Aguarda a resposta do NodeMCU
        time.sleep(0.5)
        if ser.in_waiting > 0:
            resposta = ser.readline().decode('utf-8').strip()
            print(f"Resposta do NodeMCU: {resposta}")
            
        ser.close()

    except serial.SerialException as e:
        print(f"Erro na comunicação Serial: {e}")

if __name__ == "__main__":
    # Defina aqui os novos parâmetros A e B para o cálculo MPSAS
    parametro_A = 21.85
    parametro_B = 0.98

    enviar_calibracao(parametro_A, parametro_B)