# OSC Resolume Controller

Um controlador OSC (Open Sound Control) para Resolume que funciona tanto em ESP32 quanto em Python, permitindo controle remoto de clips e opacidade via comandos de teclado.

## 🎯 Funcionalidades

- **Controle de Conexão**: Conectar/desconectar clips no Resolume
- **Controle de Opacidade**: Ajustar opacidade de vídeos com escala de 0.0 a 1.0
- **Múltiplas Plataformas**: Suporte para ESP32 (Arduino) e Python
- **Modo Broadcast**: Envio de comandos via broadcast UDP para descoberta automática
- **Sistema de Debug**: Níveis configuráveis de debug para troubleshooting
- **Interface Serial**: Controle via comandos de teclado simples

## 🚀 Instalação

### ESP32 (Arduino)

1. **Pré-requisitos**:
   - [PlatformIO](https://platformio.org/) instalado
   - ESP32 (NodeMCU-32S recomendado)
   - Conexão WiFi

2. **Configuração**:
   ```bash
   # Clone o repositório
   git clone <url-do-repositorio>
   cd osc_resolume
   
   # Compile e faça upload
   pio run --target upload
   ```

3. **Configuração de Rede**:
   Edite as configurações em `src/main.cpp`:
   ```cpp
   const char* ssid = "SUA_REDE_WIFI";
   const char* password = "SUA_SENHA";
   const char* TARGET_IP = "192.168.8.167";  // IP do Resolume
   ```

### Python

1. **Pré-requisitos**:
   - Python 3.6+
   - Windows (usa `msvcrt` para leitura de teclado)

2. **Instalação**:
   ```bash
   # Clone o repositório
   git clone <url-do-repositorio>
   cd osc_resolume
   
   # Execute o script Python
   python _code/osc_to_resolume.py
   ```

## 🎮 Controles

### Comandos Básicos
- `1` - Conectar clip
- `2` - Desconectar clip
- `q` a `[` - Ajustar opacidade (0.0 a 1.0)
- `ESC` - Sair (apenas Python)

### Comandos Avançados (ESP32)
- `help` - Mostrar ajuda
- `test` - Enviar teste OSC
- `testall` - Testar portas OSC comuns
- `mode` - Alternar entre IP específico e broadcast
- `portXXXX` - Alterar porta (ex: `port7000`)
- `debugX` - Alterar nível de debug (0-3)

## ⚙️ Configuração do Resolume

1. **Habilitar OSC**:
   - Vá em `Preferences` > `OSC`
   - Marque `Enable OSC`
   - Configure a porta (padrão: 7000)

2. **Endereços OSC**:
   - Conexão: `/composition/layers/1/clips/4/connect`
   - Opacidade: `/composition/layers/1/clips/4/video/opacity`

3. **Ajustar Endereços**:
   Edite os endereços no código conforme sua configuração do Resolume:
   ```cpp
   const char* ADDR_INT = "/composition/layers/1/clips/4/connect";
   const char* ADDR_FLOAT = "/composition/layers/1/clips/4/video/opacity";
   ```

## 🔧 Configurações Avançadas

### Modo de Envio
- **Broadcast**: Envia para `192.168.8.255` (descoberta automática)
- **IP Específico**: Envia para IP específico do Resolume

### Níveis de Debug (ESP32)
- `0`: Sem debug
- `1`: Feedback de comandos enviados
- `2`: Debug de mensagens OSC
- `3`: Debug completo

### Portas OSC Comuns
- 7000 (padrão Resolume)
- 8000, 9000 (alternativas)
- 5005, 5006 (TouchDesigner)

## 📁 Estrutura do Projeto

```
osc_resolume/
├── src/
│   └── main.cpp              # Código principal ESP32
├── _code/
│   └── osc_to_resolume.py    # Script Python
├── platformio.ini            # Configuração PlatformIO
└── README.md                 # Este arquivo
```

## 🐛 Troubleshooting

### ESP32 não conecta ao WiFi
- Verifique SSID e senha
- Confirme que a rede está no modo 2.4GHz
- Verifique se o ESP32 está próximo ao roteador

### Comandos não chegam ao Resolume
- Verifique se o OSC está habilitado no Resolume
- Confirme a porta OSC (padrão: 7000)
- Teste com `testall` para verificar portas
- Use modo broadcast se não souber o IP

### Debug
- Use `debug3` para debug completo
- Monitore o Serial Monitor (115200 baud)
- Verifique os logs de rede

## 🤝 Contribuição

1. Fork o projeto
2. Crie uma branch para sua feature (`git checkout -b feature/AmazingFeature`)
3. Commit suas mudanças (`git commit -m 'Add some AmazingFeature'`)
4. Push para a branch (`git push origin feature/AmazingFeature`)
5. Abra um Pull Request

## 📄 Licença

Este projeto está sob a licença MIT. Veja o arquivo `LICENSE` para mais detalhes.

## 🙏 Agradecimentos

- [Resolume](https://resolume.com/) - Software de VJ
- [PlatformIO](https://platformio.org/) - IDE para microcontroladores
- Comunidade OSC - Protocolo de comunicação

---

**Desenvolvido para makers e VJs que querem controlar o Resolume de forma criativa!** 🎨✨