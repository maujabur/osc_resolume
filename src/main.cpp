#include <Arduino.h>
#include <WiFi.h>
#include <WiFiUdp.h>
#include <string.h>

// =========================
// Configuração de rede/OSC
// =========================
const char* ssid = "Makerspace 2.4";
const char* password = "Maumaker1701";
const char* TARGET_IP = "192.168.8.167";  // IP específico do Resolume
const char* BROADCAST_IP = "192.168.8.255";  // IP de broadcast (backup)
int PORT = 7000;  // Porta OSC (alterável)

const char* ADDR_INT = "/composition/layers/1/clips/4/connect";
const char* ADDR_FLOAT = "/composition/layers/1/clips/4/video/opacity";

// Comandos de conexão
const char CONNECT_KEYS[] = {'1', '2'};

// Teclas de escala (q..[)
const char SCALE_KEYS[] = {'q','w','e','r','t','y','u','i','o','p','['};
const int SCALE_KEYS_COUNT = sizeof(SCALE_KEYS) / sizeof(SCALE_KEYS[0]);

WiFiUDP udp;
bool useBroadcast = true;  // false = IP específico, true = broadcast

int DEBUG_VERBOSITY = 3;

// 0: no debug
// 1: feedback on commands sent
// 2: debug on OSC messages
// 3: debug on all messages

// ==============
// Debug System
// ==============
void debugPrint(int level, const String& message) {
    if (level <= DEBUG_VERBOSITY) {
        Serial.print("[");
        Serial.print(level);
        Serial.print("] ");
        Serial.println(message);
    }
}

void debugPrint(int level, const String& prefix, const String& message) {
    if (level <= DEBUG_VERBOSITY) {
        Serial.print("[");
        Serial.print(level);
        Serial.print("] ");
        Serial.print(prefix);
        Serial.print(": ");
        Serial.println(message);
    }
}

void debugPrint(int level, const String& prefix, int value) {
    if (level <= DEBUG_VERBOSITY) {
        Serial.print("[");
        Serial.print(level);
        Serial.print("] ");
        Serial.print(prefix);
        Serial.print(": ");
        Serial.println(value);
    }
}

// ==============
// Funções OSC
// ==============
void padString(String& s) {
    s += '\0';
    int pad = (4 - (s.length() % 4)) % 4;
    for (int i = 0; i < pad; i++) {
        s += '\0';
    }
}

String buildOscMessage(const String& address, const String& typeTag, const String& args) {
    String message = "";
    
    // Address (padded to 4-byte boundary)
    message = address;
    padString(message);
    
    // Type tag (padded to 4-byte boundary)
    message += ",";
    message += typeTag;
    padString(message);
    
    // Arguments
    if (typeTag == "i") {
        // Integer argument
        int value = args.toInt();
        // Big-endian 32-bit integer
        message += (char)((value >> 24) & 0xFF);
        message += (char)((value >> 16) & 0xFF);
        message += (char)((value >> 8) & 0xFF);
        message += (char)(value & 0xFF);
    } else if (typeTag == "f") {
        // Float argument
        float value = args.toFloat();
        // Convert to IEEE 754 big-endian
        union {
            float f;
            uint32_t i;
        } converter;
        converter.f = value;
        
        message += (char)((converter.i >> 24) & 0xFF);
        message += (char)((converter.i >> 16) & 0xFF);
        message += (char)((converter.i >> 8) & 0xFF);
        message += (char)(converter.i & 0xFF);
    }
    
    return message;
}

void sendOsc(const String& address, const String& typeTag, const String& args) {
    String message = buildOscMessage(address, typeTag, args);
    const char* target = useBroadcast ? BROADCAST_IP : TARGET_IP;
    
    debugPrint(2, "Enviando OSC para " + String(target) + ":" + String(PORT));
    debugPrint(2, "Modo", useBroadcast ? "BROADCAST" : "IP_ESPECIFICO");
    debugPrint(2, "Endereço", address);
    debugPrint(2, "Tipo", typeTag);
    debugPrint(2, "Args", args);
    debugPrint(2, "Tamanho da mensagem", message.length());
    
    // Dump hexadecimal da mensagem (primeiros 32 bytes)
    if (DEBUG_VERBOSITY >= 2) {
        String hexDump = "Mensagem (hex): ";
        for (int i = 0; i < min(32, (int)message.length()); i++) {
            if (message[i] < 16) hexDump += "0";
            hexDump += String(message[i], HEX);
            hexDump += " ";
        }
        debugPrint(2, hexDump);
    }
    
    int result = udp.beginPacket(target, PORT);
    if (result) {
        int bytesWritten = udp.write((const uint8_t*)message.c_str(), message.length());
        int endResult = udp.endPacket();
        
        debugPrint(2, "beginPacket", result);
        debugPrint(2, "bytesWritten", bytesWritten);
        debugPrint(2, "endPacket", endResult);
        
        if (endResult) {
            debugPrint(1, "OSC", "✓ Enviado: " + address + " " + args);
        } else {
            debugPrint(1, "OSC", "✗ Falha ao enviar pacote!");
        }
    } else {
        debugPrint(1, "OSC", "✗ Falha ao iniciar pacote!");
    }
}

void setup() {
    Serial.begin(115200);
    delay(1000);
    
    debugPrint(1, "\nOSC Broadcast para Resolume");
    debugPrint(1, "Controles via Serial:");
    debugPrint(1, "  1 -> conectar (1)");
    debugPrint(1, "  2 -> desconectar (0)");
    debugPrint(1, "  q..[ -> escala 0.0..1.0");
    debugPrint(1, "  help -> mostrar ajuda");
    debugPrint(1, "  test -> enviar teste OSC\n");
    
    // Conectar ao WiFi
    WiFi.begin(ssid, password);
    int attempts = 0;
    while (WiFi.status() != WL_CONNECTED && attempts < 20) {
        delay(1000);
        debugPrint(2, "Conectando ao WiFi... (" + String(attempts + 1) + "/20)");
        attempts++;
    }
    
    if (WiFi.status() == WL_CONNECTED) {
        debugPrint(1, "Conectado! IP: " + WiFi.localIP().toString());
        debugPrint(2, "Gateway", WiFi.gatewayIP().toString());
        debugPrint(2, "Máscara", WiFi.subnetMask().toString());
        debugPrint(2, "Target IP", useBroadcast ? BROADCAST_IP : TARGET_IP);
        debugPrint(2, "Modo", useBroadcast ? "BROADCAST" : "IP_ESPECIFICO");
    } else {
        debugPrint(1, "Falha ao conectar ao WiFi!");
        return;
    }
    
    udp.begin(0); // Porta local aleatória
    debugPrint(2, "UDP iniciado");
}

void loop() {
    if (Serial.available()) {
        String command = Serial.readStringUntil('\n');
        command.trim();
        command.toLowerCase();
        
        if (command == "help") {
            debugPrint(1, "\nComandos disponíveis:");
            debugPrint(1, "  1 -> conectar clip");
            debugPrint(1, "  2 -> desconectar clip");
            debugPrint(1, "  q..[ -> definir opacidade (0.0 a 1.0)");
            debugPrint(1, "  test -> enviar teste OSC");
            debugPrint(1, "  testall -> testar portas OSC comuns");
            debugPrint(1, "  mode -> alternar entre IP específico e broadcast");
            debugPrint(1, "  portXXXX -> alterar porta (ex: port7000)");
            debugPrint(1, "  debugX -> alterar nível debug (ex: debug2)");
            debugPrint(1, "  help -> mostrar esta ajuda");
            debugPrint(1, "");
        } else if (command.startsWith("port")) {
            int newPort = command.substring(4).toInt();
            if (newPort > 0 && newPort < 65536) {
                PORT = newPort;
                debugPrint(1, "Porta alterada para: " + String(PORT));
            } else {
                debugPrint(1, "Porta inválida! Use portXXXX (ex: port7000)");
            }
        } else if (command.startsWith("debug")) {
            int newLevel = command.substring(5).toInt();
            if (newLevel >= 0 && newLevel <= 3) {
                DEBUG_VERBOSITY = newLevel;
                debugPrint(1, "Nível de debug alterado para: " + String(DEBUG_VERBOSITY));
            } else {
                debugPrint(1, "Nível inválido! Use debug0, debug1, debug2 ou debug3");
            }
        } else if (command == "test") {
            debugPrint(1, "Enviando teste OSC...");
            sendOsc(ADDR_INT, "i", "1");
            delay(1000);
            sendOsc(ADDR_FLOAT, "f", "0.5");
        } else if (command == "testall") {
            debugPrint(1, "Testando portas OSC comuns...");
            int testPorts[] = {7000, 8000, 9000, 5005, 5006, 7001, 7002};
            for (int i = 0; i < 7; i++) {
                PORT = testPorts[i];
                debugPrint(2, "Testando porta " + String(PORT));
                sendOsc(ADDR_INT, "i", "1");
                delay(500);
            }
            PORT = 7000; // Volta para a porta padrão
        } else if (command == "mode") {
            useBroadcast = !useBroadcast;
            debugPrint(1, "Modo alterado para: " + String(useBroadcast ? "BROADCAST" : "IP_ESPECIFICO"));
            debugPrint(1, "Target: " + String(useBroadcast ? BROADCAST_IP : TARGET_IP));
        } else if (command == "1") {
            sendOsc(ADDR_INT, "i", "1");
        } else if (command == "2") {
            sendOsc(ADDR_INT, "i", "0");
        } else if (command.length() == 1) {
            char key = command[0];
            
            // Verificar se é uma tecla de escala
            for (int i = 0; i < SCALE_KEYS_COUNT; i++) {
                if (key == SCALE_KEYS[i]) {
                    float value = (float)i / (SCALE_KEYS_COUNT - 1);
                    sendOsc(ADDR_FLOAT, "f", String(value, 3));
                    break;
                }
            }
        } else {
            debugPrint(1, "(ignorado) comando '" + command + "' - digite 'help' para ver comandos disponíveis");
        }
    }
    
    delay(10);
}
