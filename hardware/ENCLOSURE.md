# Carcaça

## Opção pronta para adaptar

Referência concreta: **Hammond 1591XXBSBK**, caixa ABS preta. Consulte o [desenho mecânico oficial](https://www.hammfg.com/part/1591XXBSBK) para a versão atual e medidas internas. Ela é uma alternativa retangular de prototipagem, não uma carcaça circular pronta para esse conjunto.

Serão necessários: abertura para a área visível e touch da tela; passagem USB-C; acesso ao BOOT ou botão externo; fixação das placas e isolamento da bateria. O formato dos suportes internos pode exigir adaptadores. O projeto não afirma que a tela encaixa nos suportes de fábrica.

## Opção circular impressa em 3D

Para repetir o visual do primeiro aparelho, desenhar uma carcaça específica para **XIAO ESP32-S3 Plus + Waveshare 1.28inch Touch LCD + bateria escolhida**. Use os desenhos mecânicos oficiais e as peças recebidas como referência.

Itens para conferir no desenho:

- Área visível do LCD: diâmetro de aproximadamente 32,4 mm; o vidro, o touch e a placa são maiores. Não dimensionar a caixa apenas pelas 1,28 polegadas.
- Placa/flat da tela: conferir contorno, fixação e espaço para o cabo. Há dimensões diferentes em revisões/páginas do fabricante; medir a unidade real.
- Bateria de referência Adafruit 1578: 29×36×4,75 mm, mais proteção, fios e conector. Reservar espaço sem comprimir ou prender a célula com parafusos.
- Espaço da XIAO, conector USB, soldas e fios; acesso ao BOOT.
- Tampa removível para manutenção e superfícies isolantes entre placas e bateria.

**Ainda não há STL validado neste repositório.** Não usamos um arquivo genérico como se tivesse encaixe garantido. Os arquivos STEP/DWG do [SpotPear](https://spotpear.com/wiki/ESP32-S3-N16R8-AI-DeepSeek-XiaoZhi-XiaGe-Qwen-DouBao-1.28-inch-Round-LCD-BOX-TouchScreen.html) são referências do produto original, não uma carcaça confirmada para a montagem XIAO.
