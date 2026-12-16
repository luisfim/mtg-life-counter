# Ligações

## Perfil 0: SpotPear original

Padrão de `BoardConfig.h`; não requer alterações na placa montada.

| Sinal | GPIO ESP32-S3 |
|---|---:|
| LCD SCK / MOSI / CS | 4 / 2 / 5 |
| LCD DC / RESET / backlight | 47 / 38 / 42 |
| Touch SDA / SCL | 11 / 7 |
| Touch IRQ / RESET | 12 / 6 |
| Voltar / BOOT | 0 |
| Medição de bateria | 1 |
| Latch de alimentação | 3 |

Backlight ativo em LOW. GPIO3 mantém a energia conforme o firmware de referência. O botão físico de energia é controlado pelo circuito SAM8108.

## Perfil 1: XIAO ESP32-S3 Plus + Waveshare 1.28inch Touch LCD

**Proposta com compilação verificada; ainda não montada/testada fisicamente.** Os números abaixo são GPIOs do ESP32, não a numeração D da placa. Altere o padrão de `MTG_BOARD` para `1` ou compile com `-DMTG_BOARD=1`.

| Pino da tela / função | Pino XIAO | GPIO |
|---|---|---:|
| VCC | 3V3 | — |
| GND | GND | — |
| LCD CLK / SCK | D8 | 7 |
| LCD DIN / MOSI | D10 | 9 |
| LCD CS | D1 | 2 |
| LCD DC | D2 | 3 |
| LCD RST | D3 | 4 |
| LCD BL | D0 | 1 |
| TP SDA | D4 | 5 |
| TP SCL | D5 | 6 |
| TP INT | D6 | 43 |
| TP RST | D7 | 44 |
| Botão voltar | BOOT, ou botão externo entre GPIO0 e GND | 0 |
| Ponto médio do divisor de bateria | D16 / ADC_BAT | 10 |

### Divisor de bateria

| Conexão | Destino |
|---|---|
| BAT+ | resistor R1 de 100 kΩ |
| Outra ponta de R1 | ponto de medição no GPIO10 e ponta de R2 |
| Outra ponta de R2 de 100 kΩ | GND / BAT− |

Com 4,2 V na célula, o ponto de medição fica em aproximadamente 2,1 V. `DIY_BATTERY_DIVIDER=2.0` corresponde a essa ligação. O ADC usa `analogReadMilliVolts`; a curva percentual é aproximada e pode ser calibrada em `Battery.h`.

### Sequência de montagem

1. Confira a revisão e o pinout das placas recebidas. Mantenha a bateria desconectada enquanto monta as ligações.
2. Ligue tela/touch à placa conforme a tabela; use os sinais rotulados da tela, não uma ordem de cores de fios presumida.
3. Teste inicialmente por USB com `MTG_BOARD=1`.
4. Confira toque, vermelho/azul/verde, orientação e backlight. Os parâmetros `SCREEN_MADCTL`, `DISPLAY_INVERT`, `TOUCH_FLIP_X/Y`, `TOUCH_SWAP` e a polaridade do BL estão em `BoardConfig.h` para alinhar ao módulo real.
5. Adicione o divisor e confira a leitura; depois conecte uma bateria protegida compatível nos pads indicados pelo fabricante. Verifique polaridade antes de energizar.
6. Só defina furos e fixação da carcaça depois dos testes de bancada.

Não há Wi-Fi, Bluetooth ou áudio iniciados pelo programa. A alimentação e os limites elétricos continuam dependendo das placas escolhidas. A função do botão BOOT não é um circuito de corte de bateria; uma chave física é uma peça independente.
