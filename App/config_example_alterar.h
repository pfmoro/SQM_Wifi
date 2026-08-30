#ifndef CONFIG_H
#define CONFIG_H


#define WIFI_SSID "Sua_Rede"
#define WIFI_PASS "Sua_Senha"

// Definições de IP estático
#define USE_STATIC_IP true // Mude para false se quiser usar DHCP dinâmico
#define LOCAL_IP     IPAddress(192, 168, 15, 50)
#define GATEWAY_IP   IPAddress(192, 168, 15, 1)
#define SUBNET_MASK  IPAddress(255, 255, 255, 0)
#define DNS_IP       IPAddress(8, 8, 8, 8) // Opcional

// ===== THINGSPEAK =====
#define TS_API_KEY "Sua_Chave do ThingSpeak"
#define TS_SERVER "api.thingspeak.com"

#endif