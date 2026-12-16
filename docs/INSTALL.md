# Instalação

## Arduino IDE 2

O sketch está em `firmware/MTGLifeCounter/MTGLifeCounter.ino`. Abra o arquivo e mantenha os headers da pasta juntos.

Instale em **Boards Manager**: `esp32 by Espressif Systems` **3.3.12**. Se necessário, adicione em **File → Preferences → Additional boards manager URLs**:

```text
https://espressif.github.io/arduino-esp32/package_esp32_index.json
```

Em **Library Manager**, instale:

| Biblioteca | Versão da compilação de referência |
|---|---|
| Adafruit GFX Library | 1.11.11 |
| Adafruit GC9A01A | 1.1.1 |
| Adafruit BusIO | 1.17.0 |

Em `BoardConfig.h`, o valor padrão de `MTG_BOARD` é `0` para SpotPear. Troque para `1` somente na montagem XIAO com as [ligações documentadas](../hardware/WIRING.md).

| Opção em Tools | Valor |
|---|---|
| Board | ESP32S3 Dev Module |
| USB CDC On Boot | Enabled |
| USB Mode | Hardware CDC and JTAG |
| Flash Size | 16MB (128Mb) |
| PSRAM | OPI PSRAM |
| Upload Speed | 115200 |
| Erase All Flash Before Sketch Upload | Disabled |
| Partition Scheme | Manter a tabela usada antes; a padrão com aplicativo de 1,2 MB é suficiente |

Selecione **Tools → Port** e clique **Upload**. O código configura explicitamente os GPIOs, por isso esta seleção genérica é usada para compilar os dois perfis. Ela não substitui a escolha correta do perfil no código.

## Arduino CLI

```bash
arduino-cli core update-index --additional-urls https://espressif.github.io/arduino-esp32/package_esp32_index.json
arduino-cli core install esp32:esp32@3.3.12 --additional-urls https://espressif.github.io/arduino-esp32/package_esp32_index.json
arduino-cli lib install 'Adafruit GFX Library@1.11.11' 'Adafruit GC9A01A@1.1.1' 'Adafruit BusIO@1.17.0'

# SpotPear original
arduino-cli compile --fqbn esp32:esp32:esp32s3:CDCOnBoot=cdc,FlashSize=16M,PSRAM=opi,UploadSpeed=115200 firmware/MTGLifeCounter

# XIAO Plus com a fiação proposta
arduino-cli compile --fqbn esp32:esp32:esp32s3:CDCOnBoot=cdc,FlashSize=16M,PSRAM=opi,UploadSpeed=115200 --build-property 'compiler.cpp.extra_flags=-DMTG_BOARD=1' firmware/MTGLifeCounter
```

Para enviar, use a mesma FQBN e porta encontrada por `arduino-cli board list`. Não há arquivo de som, cartão SD ou segredo de API para configurar.

## Ubuntu: porta serial

- **Permission denied:** `sudo usermod -aG dialout "$USER"`; encerre e inicie a sessão para aplicar.
- **No such file or directory:** reconecte e confira **Tools → Port**; `/dev/ttyACM0` pode mudar.
- **Port busy:** feche outro monitor serial ou programa usando a porta.
- Falha de entrada no bootloader: use o procedimento BOOT/RESET indicado pelo fabricante da sua placa.

## Preservar a partida

O firmware mantém `magic-v2` / `match-v4`. Não apague a flash nem altere a tabela de partições sem um motivo. Importações V2/V3 continuam disponíveis. Cores antigas são normalizadas para seis cores; não se sorteiam cores ao continuar uma partida.

## Calibração e primeira verificação

Confira tela, orientação, toque, leitura de bateria e comportamento físico do BOOT. No XIAO, valide também a polaridade do backlight. A compilação não detecta fios trocados ou diferenças entre revisões do painel.
