# Organização do código

- `firmware/MTGLifeCounter/MTGLifeCounter.ino`: entrada Arduino.
- `MagicApp.h`: navegação, telas, gestos, relógios e persistência.
- `MagicCore.h`: regras e formato da partida; independente do Arduino.
- `Migration.h`, `LegacyV2.h`, `LegacyV3.h`: importação de partidas anteriores.
- `BoardConfig.h`: pinos e diferenças entre SpotPear e montagem XIAO.
- `Hardware.h`: LCD, framebuffer, touch e controle do backlight.
- `Battery.h`: leitura e conversão aproximada para porcentagem.
- `tests/`: regras e integração em computador, com substitutos das APIs de hardware.
- `hardware/`: peças, fiação, alimentação e opções de carcaça.

A interface usa Adafruit GFX e um framebuffer RGB565 de 240×240. Texto padrão bitmap, sem fontes remotas. A paleta usa o perfil de cores do GC9A01 do protótipo; revisão da tela e MADCTL podem exigir alinhamento físico na montagem dedicada.

Relógios avançam somente em `View::Main`. Dado usa uma animação não bloqueante de 560 ms. Valores temporários dos contadores não são salvos; a partida usa NVS com checksum FNV para detectar alterações acidentais (não é um mecanismo criptográfico).

Não há rede, contas, credenciais, coleta de dados, áudio, conteúdo de anime/jogos ou recursos de IA nesta edição.
