# OSC Resolume Controller - ESP32

Este projeto replica a funcionalidade do programa Python original, mas usando um ESP32 para enviar comandos OSC via WiFi para o Resolume Arena.

## Funcionalidades

- **Conexão/Desconexão de Clips**: Comandos `1` e `2` para conectar/desconectar
- **Controle de Opacidade**: Teclas `q` a `[` para controlar opacidade de 0.0 a 1.0
- **Comunicação Serial**: Todos os comandos são enviados via porta serial
- **Broadcast UDP**: Envia mensagens OSC via broadcast UDP para a rede

## Configuração

### 1. Configurar WiFi
Edite o arquivo `src/main.cpp` e altere as credenciais WiFi:

```cpp
const char* ssid = "SEU_WIFI_SSID";
const char* password = "SUA_SENHA_WIFI";
```

### 2. Configurar IP de Broadcast
Por padrão, o programa envia para `192.168.8.255:7000`. Altere se necessário:

```cpp
const char* BROADCAST_IP = "192.168.8.255";
const int PORT = 7000;
```

### 3. Compilar e Upload
```bash
pio run --target upload
```

## Uso

### Conexão Serial
Conecte-se à porta serial do ESP32 (115200 baud) e envie os seguintes comandos:

### Comandos Disponíveis

| Comando | Ação |
|---------|------|
| `1` | Conectar clip (enviar 1 para `/composition/layers/1/clips/4/connect`) |
| `2` | Desconectar clip (enviar 0 para `/composition/layers/1/clips/4/connect`) |
| `q` | Opacidade 0.0 |
| `w` | Opacidade 0.1 |
| `e` | Opacidade 0.2 |
| `r` | Opacidade 0.3 |
| `t` | Opacidade 0.4 |
| `y` | Opacidade 0.5 |
| `u` | Opacidade 0.6 |
| `i` | Opacidade 0.7 |
| `o` | Opacidade 0.8 |
| `p` | Opacidade 0.9 |
| `[` | Opacidade 1.0 |
| `help` | Mostrar ajuda |

### Exemplo de Uso
```
1          # Conectar clip
q          # Opacidade 0.0
w          # Opacidade 0.1
e          # Opacidade 0.2
...
[          # Opacidade 1.0
2          # Desconectar clip
```

## Endereços OSC

O programa envia mensagens para os seguintes endereços OSC:

- **Conexão**: `/composition/layers/1/clips/4/connect` (integer: 0 ou 1)
- **Opacidade**: `/composition/layers/1/clips/4/video/opacity` (float: 0.0 a 1.0)

## Estrutura do Projeto

```
osc_resolume/
├── src/
│   └── main.cpp          # Código principal
├── platformio.ini        # Configuração do PlatformIO
└── README.md             # Este arquivo
```

## Dependências

- ESP32 (NodeMCU-32S)
- WiFi
- ArduinoJson (não usado atualmente, mas configurado)

## Diferenças do Python Original

1. **Entrada**: Serial em vez de teclado
2. **Plataforma**: ESP32 em vez de PC Windows
3. **Rede**: WiFi em vez de socket nativo
4. **Interface**: Comandos de texto em vez de teclas diretas

## Troubleshooting

- **WiFi não conecta**: Verifique SSID e senha
- **OSC não chega**: Verifique se o Resolume está configurado para receber OSC na porta 7000
- **Comandos não funcionam**: Verifique se está enviando comandos via serial (115200 baud)

