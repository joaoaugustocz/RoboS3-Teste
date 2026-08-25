# RoboS3-Teste

Projeto PlatformIO local para testar a biblioteca antes de publicar uma nova versao.
Ele usa `lib_extra_dirs = lib`. A pasta `lib/RoboS3` e um junction local para
`../bibliotecas`, sem copiar arquivos. Assim, o teste sempre compila a versao em
desenvolvimento e nao uma copia publicada. O junction e local e nao deve ser
versionado em um repositorio separado.

O firmware nao comanda os motores automaticamente. Ele mostra o status, a leitura do
QTR e os dados do MPU6050 disponiveis no Monitor Serial a 115200 baud.

```powershell
pio run
pio run -t upload
pio device monitor -b 115200
```

Depois que RoboS3 estiver publicada no Registry do PlatformIO ou no Arduino Library
Manager, o `lib_deps` pode ser trocado por uma dependencia versionada para testar a
instalacao publica.
