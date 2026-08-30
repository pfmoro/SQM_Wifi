# 🌌 SQM WiFi - Fotômetro de Céu Noturno com ESP8266

Projeto de fotometria de baixo custo para monitoramento de brilho do céu noturno utilizando sensor digital de luminosidade **TSL2591** conectado a um microcontrolador **ESP8266**.

O sistema realiza:

* leitura fotométrica do ambiente;
* cálculo estimado de brilho superficial do céu em **MPSAS (Magnitudes per Square Arcsecond)**;
* ajuste automático de ganho e tempo de integração do sensor;
* disponibilização das leituras via servidor web em formato JSON;
* envio periódico dos dados para a plataforma ThingSpeak;
* sincronização temporal via NTP;
* diagnóstico do sistema via logging serial.
* Logging em cartão SD.

---

# 🌌 Motivação

A qualidade do céu noturno é diretamente afetada pela iluminação artificial urbana.

A poluição luminosa reduz:

* número de estrelas visíveis;
* contraste de objetos astronômicos;
* visibilidade da Via Láctea;
* capacidade de observação de objetos de céu profundo.

Medir o brilho do céu permite transformar uma percepção visual ("céu claro" ou "céu escuro") em uma grandeza quantitativa.

O projeto busca criar uma alternativa de baixo custo aos fotômetros comerciais, utilizando sensores disponíveis no mercado e uma arquitetura aberta.

---

# 🔭 Medição astronômica

O parâmetro principal utilizado é:

## MPSAS - Magnitudes per Square Arcsecond

O MPSAS representa o brilho aparente do céu por unidade angular.

Valores típicos:

| Ambiente                    | MPSAS aproximado |
| --------------------------- | ---------------: |
| Centro urbano               |          16 - 18 |
| Área suburbana              |          18 - 20 |
| Céu rural escuro            |          21 - 22 |
| Céu excepcionalmente escuro |              >22 |

Quanto maior o valor de MPSAS, mais escuro o céu.

A conversão realizada pelo projeto utiliza os valores brutos do sensor TSL2591 e uma calibração obtida experimentalmente com referência astronômica.

---

# ☀️ Controle de exposição

O TSL2591 possui:

* ganho configurável;
* tempo de integração configurável.

O projeto utiliza Três comportamentos distintos:

## Modo diurno

Durante períodos de alta luminosidade:

* o sensor opera de forma mais livre;
* reduz ganho e integração quando ocorre saturação;
* aumenta levemente a exposição quando necessário.

Objetivo:

* evitar estouro da leitura;
* manter resposta rápida.
---
## Modo crepúsculo(Twilight)

Durante os períodos de transição entre dia e noite (amanhecer e entardecer):

utiliza uma estratégia intermediária entre os modos diurno e noturno;
permite aumento moderado de:
tempo de integração;
ganho;
limita a exposição máxima para evitar integrações muito longas enquanto a luminosidade ainda varia rapidamente.

Caso ocorra saturação:

reduz ganho;
reduz integração.

Objetivos:

acompanhar as rápidas variações de luminosidade típicas do nascer e do pôr do sol;
evitar oscilações excessivas entre configurações de exposição;
reduzir a probabilidade de leituras inválidas durante a transição entre os modos diurno e noturno;
fornecer medições mais estáveis até que seja possível operar em modo noturno completo.

---

## Modo noturno

Durante o período astronômico:

* busca manter a leitura dentro de uma faixa ideal;
* aumenta progressivamente:

  * tempo de integração;
  * ganho;

quando o sinal está abaixo do esperado.

Caso ocorra saturação:

* reduz ganho;
* reduz integração.

Objetivo:

* maximizar sensibilidade;
* obter maior estabilidade para cálculo de MPSAS.

---


# 🧠 Arquitetura do sistema

O firmware foi desenvolvido com separação modular.

```
App.ino
 |
 +-- wifi
 |
 +-- time_utils
 |
 +-- photometer
 |
 +-- thingspeak_client
 |
 +-- web
 |
 +-- logger
 |
 +-- sd_logger
 |
 +-- light_sensor
```

Cada módulo possui uma responsabilidade específica.

---

# 🔌 Hardware

## Controlador

### ESP8266 NodeMCU

Responsável por:

* aquisição do sensor;
* processamento;
* conexão WiFi;
* disponibilização dos dados.

---

# 📡 Sensor fotométrico

## TSL2591

Sensor digital de luminosidade de alta sensibilidade.

Características utilizadas:

* dois canais:

  * Full Spectrum
  * Infravermelho (IR)

* ajuste de:

  * ganho;
  * tempo de integração.

Comunicação:

* I2C

---

# 🔌 Pinagem

## I2C

| Função | ESP8266 |
| ------ | ------- |
| SDA    | D2      |
| SCL    | D1      |
| VCC    | 3.3V    |
| GND    | GND     |

Endereço padrão:

```
TSL2591: 0x29
```
## SPI
Utilizado para um cartão SD para logging.

---

## 🔌 Pinos

| Sinal | ESP8266 |
|------|--------|
| MOSI | D7 |
| MISO | D6 |
| SCK  | D5 |
| CS   | D0 |

---

---

# 📁 Estrutura do firmware

```
App
|
├── App.ino
|
├── photometer.cpp
├── photometer.h
|
├── light_sensor.cpp
├── light_sensor.h
|
├── thingspeak_client.cpp
├── thingspeak_client.h
|
├── web.cpp
├── web.h
|
├── wifi.cpp
├── wifi.h
|
├── time_utils.cpp
├── time_utils.h
|
├── logger.cpp
├── logger.h
|
├── sd_logger.cpp
├── sd_logger.h
|
├── config.h
└── parameters.h
```

---

# 📄 Descrição dos arquivos

## App.ino

Responsável pela orquestração geral.

Executa:

* inicialização dos módulos;
* controle dos ciclos de leitura;
* atualização web;
* envio ThingSpeak.

Não contém lógica específica de sensores.

---

# 🔭 photometer.cpp / photometer.h

Módulo principal do sensor TSL2591.

Responsável por:

* inicialização do sensor;
* aquisição das leituras;
* controle automático de exposição;
* gerenciamento dos modos:

```
Day
Night
```

Também fornece:

* lux;
* MPSAS;
* valores RAW;
* ganho utilizado;
* integração utilizada.

---

# 📐 light_sensor.cpp / light_sensor.h

Responsável pelos cálculos fotométricos.

Inclui:

* calibração;
* conversão RAW → MPSAS;
* parâmetros matemáticos do sensor.

---

# 🌐 web.cpp / web.h

Servidor HTTP embarcado.

Disponibiliza:

```
/
```

Página simples de status.

```
/data
```

API JSON contendo a leitura atual.

Exemplo:

```json
{
 "timestamp":"2026-07-11 22:00:00",
 "lux":0.0021,
 "mpsas":20.8,
 "full":4210,
 "ir":230,
 "gain":"MAX",
 "integration":"600ms"
}
```

---

# ☁️ thingspeak_client.cpp / thingspeak_client.h

Responsável pelo envio remoto.

Dados enviados:

* lux;
* MPSAS.

O horário da medição é controlado pela própria plataforma ThingSpeak.

---

# 📡 wifi.cpp / wifi.h

Gerencia a conexão WiFi.

Responsável por:

* conexão inicial;
* consulta do estado;
* obtenção do IP.

---

# ⏱️ time_utils.cpp / time_utils.h

Gerencia sincronização temporal.

Utiliza:

* NTP;
* fuso horário local.

Fornece:

* timestamp das leituras;
* datas formatadas.

---

# 📝 logger.cpp / logger.h

Sistema de diagnóstico.

Apresenta:

* leituras fotométricas;
* estado WiFi;
* IP;
* RSSI;
* memória livre;
* parâmetros atuais do sensor.

Exemplo:

```
Timestamp : 2026-07-11 22:15:00

Lux       : 0.0020
MPSAS     : 20.82

Gain      : MAX
Integration : 600ms

IP        : 192.168.1.20
RSSI      : -55 dBm

Heap      : 42120 bytes
```
---

# 📝 sd_logger.cpp / sd_logger.h

Efetua log das mesmas informações em cartão SD

---

# ⚙️ Configuração

## config.h
 Este arquivo não é fornecido no projeto, por conter informação sensível, deve ser criado pelo próprio usuário no modelo, um arquivo, config_example_alterar.h é fornecido contendo o modelo:
USE_STATIC_IP deve ser alterado para false, caso queira usar DCHP Dinâmico, recomendamos deixar "true" e configurar de acordo com sua própria rede se desejar que o sensor seja encontrado na rede
por outro dispositivo (para obter os dados por exemplo) e false caso não seja necessário
```
#ifndef CONFIG_H
#define CONFIG_H


#define WIFI_SSID "Sua_Rede"
#define WIFI_PASS "Sua_Senha"

#define USE_STATIC_IP true // Mude para false se quiser usar DHCP dinâmico
#define LOCAL_IP     IPAddress(192, 168, 15, 50)
#define GATEWAY_IP   IPAddress(192, 168, 15, 1)
#define SUBNET_MASK  IPAddress(255, 255, 255, 0)
#define DNS_IP       IPAddress(8, 8, 8, 8) // Opcional

// ===== THINGSPEAK =====
#define TS_API_KEY "Sua_Chave do ThingSpeak"
#define TS_SERVER "api.thingspeak.com"

#endif
```

Contém:

* SSID;
* senha WiFi;
* chave ThingSpeak.

## parameters.h

Contém:

* intervalos de leitura;
* parâmetros operacionais.

### Calibração de Parâmetros via Comunicação Serial (JSON)

Para ajustar os coeficientes da equação de calibração do MPSAS ($A$ e $B$) sem a necessidade de recompilar e regravar o firmware na NodeMCU, o sistema disponibiliza um endpoint de escuta na interface Serial.

#### Protocolo de Comunicação
A comunicação é realizada via Serial assíncrona (115200 baud) utilizando mensagens codificadas em formato **JSON**, delimitadas por uma quebra de linha (`\n`).

* **Formato do Envio (Python → NodeMCU):**
  ```json
  {"A": 21.85, "B": 0.98}

* **Resposta de Sucesso (NodeMCU → Python):**
    ```json 
    {"status": "success", "A": 21.8500, "B": 0.9800}


* **Resposta de Erro (NodeMCU → Python):**
  ```json 
  {"status": "error", "message": "JSON invalido"}


Funcionamento do Script Python (tools/calibrate_sensor.py)
Conexão: Abre a porta Serial configurada (ex: COM4 ou /dev/ttyUSB0) a 115200 baud.

Estabilização: Aguarda 2 segundos após a abertura da porta para acomodar o reset automático do ESP8266 acionado pelas linhas DTR/RTS.

Serialização e Envio: Converte o dicionário Python contendo os parâmetros A e B em uma string JSON e a envia com o caractere de terminação \n.

Validação: Aguarda a confirmação de recebimento processada pelo parser ArduinoJson na NodeMCU e exibe o retorno no terminal.

---

# 🚀 Próximos passos

* calibração utilizando SQM comercial;
* comparação com bases astronômicas públicas;
* estudo de deriva térmica do sensor.

---

# 🧭 Filosofia do projeto

* baixo custo;
* hardware aberto;
* software modular;
* aplicação científica e educacional;
* possibilidade de expansão.

---

# 📌 Status

✔ Sensor TSL2591 integrado
✔ Controle automático de exposição
✔ Cálculo MPSAS inicial
✔ API JSON
✔ ThingSpeak
✔ NTP
✔ Logging serial
✔ Arquitetura modular

---

# 🧭 Versão

v0.1 - integração inicial TSL2591

v0.2 - arquitetura modular

v0.3 - controle automático Day/Night

v0.4 - integração Web + ThingSpeak + NTP

v0.5 - calibração fotométrica e operação contínua

v0.6 - comandos via Serial

---

# Referências:

Os seguintes projetos serviram como referência para a criação deste sensor:

https://github.com/gshau/SQM_TSL2591/tree/master

https://gitlab.citic.udc.es/lia2-publico/g4s/-/wikis/home

https://stargazerslounge.com/topic/366438-diy-sky-quality-meter/
