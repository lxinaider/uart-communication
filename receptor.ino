// Define a taxa de comunicação serial para o Serial2 (UART2)
#define BAUD_RATE 9600

// Define os pinos 
#define PINO_TX 17
#define PINO_RX 16

// Pino onde o LED está conectado
#define LED_PIN 2

// Configurações de PWM 
#define FREQ_PWM 1000
#define RESOLUCAO 8 

void setup() {
  // Inicializa a comunicação serial
  Serial.begin(115200);

  // Inicializa a Serial2 com os pinos definidos (RX e TX)
  Serial2.begin(BAUD_RATE, SERIAL_8N1, PINO_RX, PINO_TX);
  
  // Define o pino do LED como saída
  pinMode(LED_PIN, OUTPUT);
  
  // Configura o PWM no pino do LED
  // Frequência: 1000 Hz, Resolução: 8 bits (0 a 255)
  ledcAttach(LED_PIN, FREQ_PWM, RESOLUCAO);
  
  Serial.println("Receptor pronto");
}

void loop() {
  // Se o Serial2 não estiver disponível, sai da função
  if (!Serial2.available()) return;
  
  // Lê a string recebida até encontrar uma quebra de linha
  String recebido = Serial2.readStringUntil('\n');

  // Exibe o valor recebido no monitor serial
  Serial.println("Recebido: " + recebido);
    
  // Converte a string recebida para inteiro
  int leitura = recebido.toInt();

  // Mapeia o valor de entrada (0 a 4095) para PWM (0 a 255)
  int pwm = map(leitura, 0, 4095, 0, 255);
    
  // Aplica o valor PWM ao LED
  ledcWrite(LED_PIN, pwm);
}
