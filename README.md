# RoboS3-Teste

Projeto PlatformIO local para testar a biblioteca antes de publicar uma nova versao.
Ele usa `lib_extra_dirs = lib`. A pasta `lib/RoboS3` e um junction local para
`../bibliotecas`, sem copiar arquivos. Assim, o teste sempre compila a versao em
desenvolvimento e nao uma copia publicada. O junction e local e nao deve ser
versionado em um repositorio separado.

O firmware em `src/main.cpp` e um esqueleto simples, propositalmente incompleto, de
uma prova de robo seguidor de linha. Ele demonstra, no Monitor Serial a 115200 baud:

- leitura binaria do QTR e do padrao textual; por exemplo, `PBBPPBBB` corresponde a
  `0b10011000` (P = preto e B = branco);
- correcoes binarias basicas para linha central, esquerda e direita;
- distancia pelo ultrassonico e parada quando ha obstaculo a 20 cm ou menos;
- leitura RGB e identificacao de cor; o verde dispara um giro simples de 90 graus;
- giro pela IMU, usando o angulo Z relativo, e comandos de motor da biblioteca.

O exemplo comanda os motores. Teste-o inicialmente com o robo suspenso e ajuste
velocidade, limiar de obstaculo, cor e angulo conforme a pista. Os pontos marcados
como `TODO` ficam de proposito: desvio de obstaculo, confirmacao de cruzamento e
busca da linha devem refletir as regras da competicao.

```powershell
pio run
pio run -t upload
pio device monitor -b 115200
```

Depois que RoboS3 estiver publicada no Registry do PlatformIO ou no Arduino Library
Manager, o `lib_deps` pode ser trocado por uma dependencia versionada para testar a
instalacao publica.
