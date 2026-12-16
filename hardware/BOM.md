# Peças e sugestões

## Montagem dedicada proposta

Estes são modelos específicos sugeridos, e não peças retiradas do aparelho original. Não há compromisso de encaixe com a carcaça SpotPear.

| Qtde. | Peça exata / especificação | Link de referência | Observação |
|---|---|---|---|
| 1 | Seeed Studio **XIAO ESP32-S3 Plus** | [Documentação oficial](https://wiki.seeedstudio.com/xiao_esp32s3_getting_started/) | Plus tem 16 MB flash e 8 MB PSRAM. Não comprar a versão Sense pensando que é o mesmo modelo. Carregamento LiPo integrado. |
| 1 | Waveshare **1.28inch Touch LCD** | [Produto oficial](https://www.waveshare.com/product/1.28inch-touch-lcd.htm) | 240×240; GC9A01; CST816S. A versão apenas “LCD Module” pode não ter toque. |
| 1 | Adafruit **1578**, LiPo 3,7 V / 500 mAh com proteção | [Produto e dimensões](https://www.adafruit.com/product/1578) | 29×36×4,75 mm; conector JST-PH de dois pinos. XIAO usa pads de bateria: será necessário cabo/conector compatível, respeitando a polaridade. |
| 1 | Hammond **1591XXBSBK**, caixa ABS preta | [Produto e desenho mecânico](https://www.hammfg.com/part/1591XXBSBK) | Alternativa retangular para prototipagem. Requer usinagem/recorte e fixação; conferir desenho mecânico atual antes de comprar. |
| 2 | Resistor **100 kΩ**, 1%, ≥1/8 W | Componente comum | Divisor externo de bateria 1:2 ligado ao GPIO10; não ligar BAT+ diretamente ao ADC. |
| Conforme montagem | Fios flexíveis, isolamento e fixadores | — | USB-C com dados para programar. A tela deve receber 3V3 na ligação proposta. |
| Opcional | Botão momentâneo normalmente aberto | — | Entre GPIO0 e GND, em paralelo ao BOOT; facilita acesso pela carcaça. |
| Opcional | Chave SPST para bateria | — | Entre bateria e alimentação da placa. Com USB ligado, a placa pode continuar alimentada. Prever acesso ao carregamento; não improvisar circuito de carga. |

Não é necessário alto-falante, microfone, ES8311, amplificador ou placa de IA. Não estimamos um custo total: preço, entrega e impostos dependem dos fornecedores.

## Alternativas

- **Bateria:** outra LiPo protegida de uma célula, 3,7 V nominal / 4,2 V máxima, cuja corrente de carga e dimensões sejam compatíveis com a placa e a caixa. Capacidade maior pode aumentar o volume necessário; não há estimativa de horas de autonomia validada.
- **Carcaça:** impressão 3D sob medida para os modelos escolhidos. Uma caixa circular mantém a aparência do primeiro protótipo, mas precisa de desenho e conferência mecânica próprios. Veja [ENCLOSURE.md](ENCLOSURE.md).
- **ESP32-S3 DevKit N16R8:** possível alternativa de bancada, mas não tem necessariamente carregador de bateria. Não usar a fiação do XIAO sem adaptar `BoardConfig.h` e a alimentação.
- **Tela de outro fabricante:** confirmar GC9A01, CST816, resolução, tensão, pinos e polaridade do backlight. Mesmo controlador não garante o mesmo flat cable ou encaixe.

## Aparelho de referência existente

**SpotPear ESP32-S3-Touch-LCD-1.28-BOX-THIN-Bat-Touch / N16R8**, vendido também como “DeepSeek AI Voice Chat Robot BOX ... For XiaoZhi”. O firmware não depende das funções de IA do produto.

O esquema do fabricante identifica ESP32-S3R8, flash W25Q128, LCD 1.28inch Touch, codec ES8311, amplificador NS4150B, carregador PL4054 e controle SAM8108. Os circuitos estão integrados à placa. A capacidade, modelo comercial e medidas da bateria instalada no aparelho do autor não foram confirmados; a Adafruit 1578 não está sendo indicada como reposição direta.

- [Produto SpotPear](https://spotpear.com/shop/ESP32-S3-N16R8-AI-DeepSeek-XiaoZhi-XiaGe-Qwen-DouBao-1.28-inch-Round-LCD-BOX-TouchScreen.html)
- [Guia e recursos do fabricante](https://spotpear.com/wiki/ESP32-S3-N16R8-AI-DeepSeek-XiaoZhi-XiaGe-Qwen-DouBao-1.28-inch-Round-LCD-BOX-TouchScreen.html)
- [Esquema elétrico](https://cdn-static.spotpear.com/uploads/picture/learn/ESP32/ESP32-S3-LCD-1.28-BOX-THIN/ESP32S3-1.28inch-BOX.pdf)
- [Firmware de referência da placa](https://github.com/78/xiaozhi-esp32/tree/main/main/boards/spotpear/sp-esp32-s3-1.28-box)

## Bateria no XIAO: detalhe importante

O pad D16/GPIO10 recebe a identificação ADC_BAT no pinout do XIAO Plus; isso não dispensa o divisor externo descrito neste projeto. Não copiar fatores de divisores de outras placas de display que usam o XIAO como módulo. O esquema do Plus e o da placa de display são coisas diferentes.

Ligue a bateria somente nos pads BAT+/BAT− previstos pelo fabricante, nunca no 3V3. Verifique a polaridade real do conector, mesmo que ele encaixe. O módulo de tela da proposta usa 3V3; o pino 5V do XIAO não fornece 5V quando alimentado apenas pela bateria, conforme o guia oficial.
