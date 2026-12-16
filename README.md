# MTG Life Counter

Contador de vidas de **Magic: The Gathering** para ESP32-S3, com tela touch circular de 1,28″ e interface em pixel art. Funciona com **1 a 4 jogadores**, sem celular, conta, conexão à internet ou serviço de IA.

![Telas do MTG Life Counter](docs/images/preview.png)

## Vídeo de demonstração

**Em breve.** O espaço para o vídeo está reservado aqui.

<!-- VIDEO_DEMO: substitua este comentário por [▶ Assistir à demonstração](URL_DO_SEU_VIDEO). -->

## O que faz

- Vida inicial configurável: sugere 20 para 1–2 jogadores e 40 para 3–4.
- Vida negativa e ajuste acelerado ao segurar −/+.
- Dano de comandante por jogador de origem, com comandantes A/B separados; o dano também desconta vida. Destaque a partir de 21 da mesma origem.
- Veneno em um único total por jogador, com destaque a partir de 10.
- Roleta do primeiro lugar: o sorteado vira J1 e a ordem segue no sentido horário.
- Relógios da partida, turno e jogador; a rodada só aumenta depois que todos jogaram. Menus pausam os relógios.
- Cores de Magic: azul, verde, preto, branco, vermelho e cinza/incolor. Sorteio **somente no início da partida**; depois é possível mudar pelo nome do jogador.
- Dados: moeda, d6, d20 e planar, com animação e resultado imediato ao escolher o tipo.
- Contador genérico e contador de poder/resistência (+1/+1), ambos com valores negativos.
- Partida salva na flash e opção de continuar.
- Porcentagem estimada de bateria em todas as telas; escurecimento leve após 60 segundos, configurável.

Este repositório contém **somente o contador e as ferramentas de Magic**. Não inclui Genius, Magic 8 Ball, sons, microfone ou funções de assistente de IA.

## Hardware: quatro partes principais

O primeiro protótipo usa um **SpotPear ESP32-S3 Touch LCD 1.28 BOX N16R8** já montado. Ele tem recursos de áudio/IA que este firmware não utiliza. Para um aparelho dedicado, a proposta é separar os componentes:

| Parte | Peça sugerida para montagem dedicada | Situação |
|---|---|---|
| Microcontrolador | **Seeed Studio XIAO ESP32-S3 Plus**, 16 MB flash / 8 MB PSRAM, com carregamento de bateria por USB-C | Perfil de firmware incluído; montagem física ainda não validada |
| Tela | **Waveshare 1.28inch Touch LCD**, 240×240, GC9A01 + CST816S, SPI + I²C | Modelo específico com touch; não confundir com a versão sem touch |
| Bateria | **Adafruit 1578**, LiPo protegida 3,7 V / 500 mAh, 29×36×4,75 mm, ou equivalente de fabricante confiável | Sugestão para a montagem dedicada; não é identificação da bateria original SpotPear |
| Carcaça | **Hammond 1591XXBSBK**, caixa ABS preta, como alternativa pronta para adaptar; ou carcaça circular impressa em 3D sob medida | Requer abertura para tela/USB e fixação interna; não é uma reposição direta da carcaça SpotPear |

Também são necessários fios, fixadores e dois resistores de 100 kΩ para medir a bateria na montagem XIAO. Um botão externo de voltar e uma chave física de energia são opcionais; o BOOT da placa pode ser usado para voltar.

**Lista completa, links e alternativas:** [hardware/BOM.md](hardware/BOM.md). **Ligações:** [hardware/WIRING.md](hardware/WIRING.md). **Carcaça:** [hardware/ENCLOSURE.md](hardware/ENCLOSURE.md).

A montagem dedicada é uma proposta documentada, com compilação verificada. Ainda precisa de montagem e teste de tela, touch, orientação, bateria e encaixe. O firmware foi extraído do contador desenvolvido para o SpotPear; esta edição sem som também precisa ser enviada ao aparelho para validação física.

## Instalar no Arduino IDE 2

1. Baixe o repositório em **Code → Download ZIP** e extraia.
2. Abra `firmware/MTGLifeCounter/MTGLifeCounter.ino`. Mantenha os outros arquivos da pasta juntos.
3. Em **Boards Manager**, instale `esp32 by Espressif Systems` **3.3.12**.
4. Em **Library Manager**, instale `Adafruit GFX Library` **1.11.11**, `Adafruit GC9A01A` **1.1.1** e `Adafruit BusIO` **1.17.0**.
5. Escolha o perfil em `BoardConfig.h`: `MTG_BOARD 0` para o SpotPear original, `MTG_BOARD 1` para a montagem XIAO descrita nas ligações. O padrão é **0**.
6. Em **Tools**, use **ESP32S3 Dev Module**, **USB CDC On Boot: Enabled**, **USB Mode: Hardware CDC and JTAG**, **Flash Size: 16MB (128Mb)**, **PSRAM: OPI PSRAM** e **Upload Speed: 115200**. O código usa GPIOs explícitos também na montagem XIAO; essas são as opções usadas nas compilações de referência.
7. Preserve o **Partition Scheme** anterior e deixe **Erase All Flash Before Sketch Upload: Disabled** para manter a partida. A compilação de referência usa a tabela padrão de 1,2 MB para o aplicativo, que é suficiente.
8. Selecione **Tools → Port** e clique **Upload**. Upload já inclui a compilação.

[Guia completo, CLI e solução de erros no Ubuntu](docs/INSTALL.md).

## Usar

Ao ligar, o aparelho entra diretamente no menu **MTG LIFE COUNTER**: continuar, nova partida, contador, dados e configurações.

- **1–2 jogadores:** as regiões laterais −/+ ajustam vida; perto do número abre os detalhes.
- **3–4 jogadores:** toque na vida para abrir os detalhes e ajustar.
- **Detalhes:** toque no nome para mudar a cor; comandante e veneno ficam abaixo da vida.
- **Relógio central:** toque para passar o turno; segure para estatísticas.
- **Voltar:** pressione brevemente o botão BOOT. Pressão de pelo menos 0,75 s usa a confirmação prevista para a tela, ou volta nas demais telas.
- **Contador +1/+1:** em cima aumenta ambos; embaixo diminui ambos; esquerda aumenta só poder e direita só resistência.
- **Contador genérico:** em cima aumenta, embaixo diminui. Voltar reinicia os contadores temporários.

O botão direito do **SpotPear** continua sendo energia física: não vira “avançar” e não existe comando conjunto dos dois botões. A placa XIAO não ganha esse botão por software; uma chave física opcional deve ser prevista na montagem.

## Desenvolvimento e testes

```bash
bash tests/run.sh
```

Os testes verificam regras de vida, comandante, veneno, rodadas, migração de partidas, orientação, navegação, contadores, dados e bateria. Há CI com testes nativos e compilação para os dois perfis.

O formato de partida `match-v4` e o namespace `magic-v2` foram mantidos, com importação V2/V3. Vida/dano são salvos ao terminar uma alteração e ao abrir menus; os relógios são salvos periodicamente a cada 30 s durante a partida. Um corte de energia pode perder esse último intervalo de tempo.

Veja [a estrutura do projeto](docs/ARCHITECTURE.md) e [a validação](docs/VALIDATION.md). A bateria usa uma estimativa por tensão, não um medidor dedicado de carga; a autonomia real ainda precisa ser medida.

## Licença

[GPL-3.0](LICENSE). Bibliotecas de terceiros mantêm suas licenças e são instaladas separadamente. Projeto independente de fã, sem vínculo com Wizards of the Coast, SpotPear, Seeed Studio ou Waveshare.
