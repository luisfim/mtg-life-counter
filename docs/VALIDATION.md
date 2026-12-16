# Validação da edição Magic-only

## Compilação de referência

Arduino ESP32 core 3.3.12, Adafruit GFX 1.11.11, GC9A01A 1.1.1 e BusIO 1.17.0. Placa lógica ESP32S3 Dev Module, flash 16 MB, PSRAM OPI, CDC habilitado, tabela padrão de aplicativo de 1,2 MB.

| Perfil | Programa | Globais estáticas | Resultado local |
|---|---:|---:|---|
| 0 — SpotPear original | 396.043 bytes (30%) | 26.404 bytes (8%) | Compilação e link concluídos |
| 1 — XIAO Plus proposto | 396.035 bytes (30%) | 26.404 bytes (8%) | Compilação e link concluídos |

O framebuffer é alocado dinamicamente; os totais de globais não são o uso total da RAM em execução.

## Testes em computador

`bash tests/run.sh` passou para os dois perfis. Cobertura: rodadas completas; ordem e orientação; vida negativa; comandante por origem/parceiro e desconto de vida; veneno acumulado; migração V2/V3 e checksum de saves; navegação de Magic sem jogos; cores preservadas ao longo de 56 turnos; pausa em menus; contadores temporários e reset ao voltar; animação do dado; configurações; limites das leituras de bateria.

As imagens do README são renderizações por software da mesma interface C++, com valores ilustrativos. Não são fotos de uma montagem dedicada.

## Verificação física pendente

O contador original foi desenvolvido e usado num SpotPear. Esta edição separada, sem sons e sem os demais jogos, foi compilada e testada logicamente, mas ainda precisa de upload e verificação no aparelho. A montagem XIAO é uma proposta: precisa ser ligada e testada em bancada antes de ser apresentada como hardware validado.

Pendências concretas: correspondência das cores/orientação com a revisão do LCD; toque e backlight; leitura/calibração da bateria; carregamento e consumo; acesso aos botões; encaixe da carcaça. Não há promessa de autonomia em horas ou STL validado.
