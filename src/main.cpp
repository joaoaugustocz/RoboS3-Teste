#include <Arduino.h>
#include <math.h>
#include <RoboS3.h>

RoboS3 robo;

constexpr int VELOCIDADE_BASE = 55;
constexpr int VELOCIDADE_GIRO = 40;
constexpr float DISTANCIA_OBSTACULO_CM = 20.0f;
constexpr float ANGULO_GIRO_90 = 85.0f;

// Na mascara da linha, 1 significa preto (P) e 0 significa branco (B).
// O sensor S1 e o bit mais a esquerda (bit 7); S8 e o bit mais a direita (bit 0).
// Exemplo: PBBPPBBB corresponde a 0b10011000.

enum EstadoCompeticao : uint8_t
{
    SEGUIR_LINHA,
    GIRAR_90_DIREITA,
    PARADO_POR_OBSTACULO
};

EstadoCompeticao estado = SEGUIR_LINHA;
uint32_t proximaLeituraMs = 0;
uint32_t ultimoMarcadorMs = 0;

void imprimirMascara(uint8_t mascara)
{
    for (int bit = 7; bit >= 0; bit--)
    {
        Serial.print((mascara & (1 << bit)) != 0 ? '1' : '0');
    }
}

void mostrarLinha(const LeituraLinha& linha)
{
    Serial.print("Linha: ");
    Serial.print(linha.padrao);
    Serial.print("  binario: ");
    imprimirMascara(linha.mascara);
    Serial.print("  posicao: ");
    Serial.println(linha.posicao);
}

const char* nomeCor(CorDetectada cor)
{
    switch (cor)
    {
        case COR_PRETA:
            return "preta";
        case COR_BRANCA:
            return "branca";
        case COR_VERMELHA:
            return "vermelha";
        case COR_VERDE:
            return "verde";
        case COR_AZUL:
            return "azul";
        case COR_AMARELA:
            return "amarela";
        case COR_LARANJA:
            return "laranja";
        case COR_ROXA:
            return "roxa";
        default:
            return "desconhecida";
    }
}

void iniciarGiro90Direita()
{
    if (!robo.imuDisponivel())
    {
        Serial.println("IMU indisponivel: giro de 90 graus ignorado.");
        return;
    }

    robo.zerarAnguloZ();
    robo.girarDireita(VELOCIDADE_GIRO);
    estado = GIRAR_90_DIREITA;
    Serial.println("Marcador verde: iniciando giro simples de 90 graus.");
}

void atualizarGiro90()
{
    const float angulo = robo.anguloZ();

    Serial.print("Angulo Z: ");
    Serial.println(angulo, 1);

    if (fabsf(angulo) >= ANGULO_GIRO_90)
    {
        robo.frear();
        robo.resetPID();
        estado = SEGUIR_LINHA;
        Serial.println("Giro concluido. Retomando o seguidor de linha.");
    }
}

void seguirLinhaBinaria(const LeituraLinha& linha)
{
    // "detectada" e falso quando nenhum sensor encontrou a linha preta.
    if (!linha.detectada)
    {
        robo.parar();
        Serial.println("Linha perdida. TODO: procurar a linha pelo ultimo lado visto.");
        return;
    }

    // BBBPPBBB: os dois sensores centrais veem preto, entao segue reto.
    if (linha.mascara == 0b00011000)
    {
        robo.frente(VELOCIDADE_BASE);
        return;
    }

    // BBPPBBBB: a linha esta deslocada para a esquerda; corrige para a esquerda.
    if (linha.mascara == 0b00110000)
    {
        robo.mover(35, VELOCIDADE_BASE);
        return;
    }

    // BBBBPPBB: a linha esta deslocada para a direita; corrige para a direita.
    if (linha.mascara == 0b00001100)
    {
        robo.mover(VELOCIDADE_BASE, 35);
        return;
    }

    // PBBPPBBB: exemplo de padrao pedido. Aqui apenas reduzimos a velocidade.
    if (linha.mascara == 0b10011000)
    {
        Serial.println("Padrao PBBPPBBB reconhecido.");
        robo.frente(40);
        return;
    }

    if (linha.todosPretos())
    {
        robo.parar();
        Serial.println("Todos os sensores pretos. TODO: confirmar cruzamento ou area especial.");
        return;
    }

    // Para os demais padroes, basta saber se ha preto no lado esquerdo.
    // Correcao binaria simples: o aluno pode trocar este trecho por PID.
    if (linha.temPretoEsquerda())
    {
        robo.mover(VELOCIDADE_BASE - 20, VELOCIDADE_BASE + 20);
    }
    else
    {
        robo.mover(VELOCIDADE_BASE + 20, VELOCIDADE_BASE - 20);
    }
}

bool obstaculoDetectado()
{
    if (!robo.ultrassomDisponivel())
    {
        return false;
    }

    // A leitura retorna centimetros. Na ausencia de eco, pode retornar NaN.
    const float distancia = robo.distanciaCM();

    if (isnan(distancia))
    {
        Serial.println("Ultrassonico sem leitura valida.");
        return false;
    }

    Serial.print("Ultrassonico: ");
    Serial.print(distancia, 1);
    Serial.println(" cm");

    return distancia <= DISTANCIA_OBSTACULO_CM;
}

void lerMarcadorDeCor()
{
    if (!robo.corDisponivel(COR_ESQUERDA))
    {
        return;
    }

    // A placa possui dois conectores de cor. Neste exemplo usamos o da esquerda.
    const LeituraCor cor = robo.lerDadosCor(COR_ESQUERDA);

    Serial.print("Cor RGB: ");
    Serial.print(cor.rgb.r);
    Serial.print(", ");
    Serial.print(cor.rgb.g);
    Serial.print(", ");
    Serial.print(cor.rgb.b);
    Serial.print("  identificada: ");
    Serial.println(nomeCor(cor.cor));

    // A faixa de verde deve ser calibrada para a iluminacao da pista.
    // O intervalo evita disparar varios giros sobre o mesmo marcador.
    if (cor.cor == COR_VERDE && millis() - ultimoMarcadorMs > 2000)
    {
        ultimoMarcadorMs = millis();
        iniciarGiro90Direita();
    }
}

void setup()
{
    Serial.begin(115200);
    delay(500);

    Serial.println();
    Serial.println("=== RoboS3 - esqueleto de competicao ===");

    if (!robo.begin())
    {
        Serial.println("Falha ao iniciar a RoboS3.");
        while (true)
        {
            delay(1000);
        }
    }

    Serial.println("Use primeiro com o robo suspenso.");
    Serial.println("P = preto, B = branco; exemplo: PBBPPBBB = 0b10011000.");
    Serial.println("Verde inicia um giro simples; obstaculo a 20 cm para o robo.");
}

void loop()
{
    // Mantem a IMU atualizada mesmo enquanto o codigo aguarda a proxima leitura.
    robo.atualizar();

    if (estado == GIRAR_90_DIREITA)
    {
        atualizarGiro90();
        return;
    }

    if (millis() < proximaLeituraMs)
    {
        return;
    }

    proximaLeituraMs = millis() + 200;

    // A seguranca vem antes do seguidor de linha: se houver obstaculo, freia.
    if (obstaculoDetectado())
    {
        robo.frear();
        estado = PARADO_POR_OBSTACULO;
        Serial.println("Obstaculo detectado. TODO: escolher desvio ou aguardar liberacao.");
        return;
    }

    if (estado == PARADO_POR_OBSTACULO)
    {
        estado = SEGUIR_LINHA;
        Serial.println("Caminho livre. Retomando leitura da linha.");
    }

    lerMarcadorDeCor();

    if (estado == GIRAR_90_DIREITA)
    {
        return;
    }

    if (robo.linhaDisponivel())
    {
        const LeituraLinha linha = robo.lerLinha();
        mostrarLinha(linha);
        seguirLinhaBinaria(linha);
    }
}
