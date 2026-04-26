// Define a taxa de comunicação da Serial2
#define BAUD_RATE 9600

// Define os pinos de transmissão (TX) e recepção (RX)
#define PINO_TX 17
#define PINO_RX 16

// Define o pino onde o potenciômetro está conectado
#define PINO_POT 34

void setup() {
  // Inicializa a comunicação serial
  Serial.begin(115200);

  // Inicializa a Serial2 com os pinos RX e TX definidos
  Serial2.begin(BAUD_RATE, SERIAL_8N1, PINO_RX, PINO_TX);

  Serial.println("Transmissor pronto");
}

void loop() {
  // Lê o valor analógico do potenciômetro (0 a 4095)
  int leitura = analogRead(PINO_POT);

  // Converte o valor lido para String
  String mensagem = String(leitura);

  // Envia o valor pela Serial2
  Serial2.println(mensagem);

  // Mostra o valor enviado no monitor serial
  Serial.println("Enviado: " + mensagem);

  // Pequeno atraso para evitar envio excessivo de dados
  delay(10);
}