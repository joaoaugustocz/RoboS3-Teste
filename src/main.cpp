#include <Arduino.h>
#include <RoboS3.h>

RoboS3 robo;
uint32_t proximaLeituraMs = 0;

void setup()
{
    Serial.begin(115200);
    delay(300);

    const bool inicializado = robo.begin();
    Serial.println();
    Serial.println(F("=== RoboS3: projeto de bancada ==="));
    Serial.println(inicializado ? F("Nucleo iniciado") : F("Verifique o status abaixo"));
    robo.printStatus();
    Serial.println(F("Este projeto nao movimenta motores automaticamente."));
}

void loop()
{
    robo.atualizar();

    if (millis() < proximaLeituraMs)
    {
        return;
    }

    proximaLeituraMs = millis() + 500;

    if (robo.linhaDisponivel())
    {
        robo.lerLinha();
        robo.printLinha();
    }

    if (robo.imuDisponivel())
    {
        robo.atualizarIMU();
        robo.printIMU();
    }
}
