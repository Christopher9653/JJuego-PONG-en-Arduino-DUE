#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128 // Ancho de la pantalla OLED, en píxeles
#define SCREEN_HEIGHT 64 // Alto de la pantalla OLED, en píxeles
#define OLED_RESET -1    // Pin de reset (no usado para I2C)
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

#define UP_BUTTON_P1 2    // Botón "arriba" para Jugador 1 (derecha)
#define DOWN_BUTTON_P1 3  // Botón "abajo" para Jugador 1 (derecha)
#define UP_BUTTON_P2 4    // Botón "arriba" para Jugador 2 (izquierda)
#define DOWN_BUTTON_P2 5  // Botón "abajo" para Jugador 2 (izquierda)
#define BUZZER_PIN 6      // Pin para el buzzer
#define LED_P1 7          // Pin para el LED del Jugador 1
#define LED_P2 8          // Pin para el LED del Jugador 2

// Definiciones de color (SSD1306 es monocromática, solo se usan BLACK y WHITE)
#define BLACK 0
#define WHITE 1

// Definiciones del juego
const unsigned long PADDLE_RATE = 33;
const unsigned long BALL_RATE = 30;
const uint8_t PADDLE_HEIGHT = 24;
int MAX_SCORE = 8;

int PLAYER1_SCORE = 0; // Puntuación del Jugador 1 (derecha)
int PLAYER2_SCORE = 0; // Puntuación del Jugador 2 (izquierda)

uint8_t ball_x = 64, ball_y = 32;
uint8_t ball_dir_x = 1, ball_dir_y = 1;

boolean gameIsRunning = true;
boolean resetBall = false;

unsigned long ball_update;
unsigned long paddle_update;

const uint8_t PLAYER2_X = 12;  // Posición X de la paleta del Jugador 2 (izquierda)
uint8_t player2_y = 16;        // Posición Y de la paleta del Jugador 2
const uint8_t PLAYER1_X = 115; // Posición X de la paleta del Jugador 1 (derecha)
uint8_t player1_y = 16;        // Posición Y de la paleta del Jugador 1

// Bitmaps para el título
static const unsigned char pong [] PROGMEM = {
  0xFF,0xE0,0x00,0x3F,0x80,0x07,0xE0,0x07,0xC0,0x03,0xFC,0x00,
  0xFF,0xF8,0x01,0xFF,0xE0,0x07,0xF0,0x07,0xC0,0x1F,0xFF,0x00,
  0xFF,0xFC,0x03,0xFF,0xF0,0x07,0xF0,0x07,0xC0,0x3F,0xFF,0x00,
  0xFF,0xFE,0x07,0xFF,0xF8,0x07,0xF8,0x07,0xC0,0xFF,0xFF,0x00,
  0xF8,0x7F,0x0F,0xFF,0xFC,0x07,0xFC,0x07,0xC0,0xFF,0xFF,0x00,
  0xF8,0x3F,0x0F,0xE0,0xFE,0x07,0xFC,0x07,0xC1,0xFC,0x07,0x00,
  0xF8,0x1F,0x1F,0x80,0x7E,0x07,0xFE,0x07,0xC3,0xF8,0x01,0x00,
  0xF8,0x1F,0x1F,0x00,0x3E,0x07,0xFE,0x07,0xC3,0xF0,0x00,0x00,
  0xF8,0x1F,0x3F,0x00,0x3F,0x07,0xDF,0x07,0xC7,0xE0,0x00,0x00,
  0xF8,0x1F,0x3E,0x00,0x1F,0x07,0xDF,0x87,0xC7,0xC0,0x00,0x00,
  0xF8,0x3F,0x3E,0x00,0x1F,0x07,0xCF,0x87,0xC7,0xC1,0xFF,0x80,
  0xF8,0x7E,0x3E,0x00,0x1F,0x07,0xC7,0xC7,0xC7,0xC1,0xFF,0x80,
  0xFF,0xFE,0x3E,0x00,0x1F,0x07,0xC7,0xE7,0xC7,0xC1,0xFF,0x80,
  0xFF,0xFC,0x3E,0x00,0x1F,0x07,0xC3,0xE7,0xC7,0xC1,0xFF,0x80,
  0xFF,0xF8,0x3E,0x00,0x1F,0x07,0xC1,0xF7,0xC7,0xC0,0x0F,0x80,
  0xFF,0xE0,0x3F,0x00,0x3F,0x07,0xC1,0xF7,0xC7,0xE0,0x0F,0x80,
  0xF8,0x00,0x1F,0x00,0x3E,0x07,0xC0,0xFF,0xC3,0xE0,0x0F,0x80,
  0xF8,0x00,0x1F,0x80,0x7E,0x07,0xC0,0x7F,0xC3,0xF0,0x0F,0x80,
  0xF8,0x00,0x1F,0xC0,0xFC,0x07,0xC0,0x7F,0xC3,0xFC,0x0F,0x80,
  0xF8,0x00,0x0F,0xFF,0xFC,0x07,0xC0,0x3F,0xC1,0xFF,0xFF,0x80,
  0xF8,0x00,0x07,0xFF,0xF8,0x07,0xC0,0x3F,0xC0,0xFF,0xFF,0x80,
  0xF8,0x00,0x03,0xFF,0xF0,0x07,0xC0,0x1F,0xC0,0x7F,0xFF,0x80,
  0xF8,0x00,0x01,0xFF,0xE0,0x07,0xC0,0x0F,0xC0,0x3F,0xFF,0x80,
  0xF8,0x00,0x00,0x7F,0x80,0x07,0xC0,0x0F,0xC0,0x07,0xF8,0x00
};

static const unsigned char game [] PROGMEM = {
  0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x80,
  0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x01,0xFF,0x80,
  0x00,0x00,0x00,0x00,0x00,0x00,0x0F,0xC3,0xFF,0x80,
  0x00,0x00,0x00,0x00,0x00,0x00,0x0F,0xC3,0xFF,0x80,
  0x00,0x00,0x00,0x00,0x03,0xE0,0x0F,0xC3,0xE0,0x00,
  0x00,0x00,0x00,0x00,0x07,0xF0,0x1F,0xC1,0xE0,0x00,
  0x00,0x00,0x00,0xF8,0x07,0xF0,0x1F,0xC1,0xE0,0x00,
  0x00,0xFC,0x01,0xFC,0x07,0xF8,0x1F,0xC1,0xE0,0x00,
  0x07,0xFC,0x01,0xFC,0x03,0xF8,0x1F,0xE1,0xFF,0x80,
  0x1F,0xFC,0x01,0xDE,0x03,0xBC,0x3D,0xE1,0xFF,0x80,
  0x3F,0xFE,0x01,0xDE,0x03,0xBC,0x39,0xE1,0xFF,0x80,
  0x7E,0x00,0x03,0xDF,0x03,0xDE,0x39,0xE1,0xFC,0x00,
  0x7C,0x00,0x03,0xCF,0x03,0xDE,0x39,0xE1,0xE0,0x00,
  0xF8,0x00,0x03,0xCF,0x03,0xCF,0x39,0xE1,0xF0,0x00,
  0xF8,0x00,0x03,0x87,0x83,0xCF,0x79,0xE0,0xF0,0x00,
  0xF0,0x7F,0x07,0x87,0x83,0xC7,0xF1,0xE0,0xF0,0xE0,
  0xF0,0xFF,0x07,0x83,0xC3,0xC7,0xF1,0xE0,0xFF,0xE0,
  0xF0,0xFF,0x07,0xFF,0xC1,0xC3,0xF1,0xF0,0xFF,0xE0,
  0xF0,0xFF,0x07,0xFF,0xE1,0xC3,0xF0,0xF0,0xFF,0xE0,
  0xF8,0x0F,0x0F,0xFF,0xE1,0xC1,0xE0,0xF0,0xE0,0x00,
  0xF8,0x0F,0x8F,0x01,0xF1,0xE1,0xE0,0xF0,0x00,0x00,
  0x7C,0x0F,0x8F,0x00,0xF1,0xE1,0xE0,0x00,0x00,0x00,
  0x7F,0x1F,0x8F,0x00,0xF9,0xC0,0x00,0x00,0x00,0x00,
  0x3F,0xFF,0x1F,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
  0x1F,0xFF,0x1F,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
  0x07,0xFC,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00
};

void setup() {
  pinMode(UP_BUTTON_P1, INPUT_PULLUP);
  pinMode(DOWN_BUTTON_P1, INPUT_PULLUP);
  pinMode(UP_BUTTON_P2, INPUT_PULLUP);
  pinMode(DOWN_BUTTON_P2, INPUT_PULLUP);
  pinMode(BUZZER_PIN, OUTPUT); // Configurar el pin del buzzer como salida
  pinMode(LED_P1, OUTPUT);     // Configurar el pin del LED del Jugador 1 como salida
  pinMode(LED_P2, OUTPUT);     // Configurar el pin del LED del Jugador 2 como salida
  digitalWrite(BUZZER_PIN, LOW); // Asegurar que el buzzer esté apagado al inicio
  digitalWrite(LED_P1, LOW);   // Asegurar que el LED del Jugador 1 esté apagado al inicio
  digitalWrite(LED_P2, LOW);   // Asegurar que el LED del Jugador 2 esté apagado al inicio
  
  // Inicializar pantalla OLED I2C
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { // 0x3C es la dirección I2C típica
    for (;;); // Bucle infinito si la inicialización falla
  }
  
  display.clearDisplay();
  display.drawBitmap(3, 0, pong, 89, 24, WHITE); // Título "PONG"
  display.drawBitmap(10, 30, game, 75, 26, WHITE); // Título "GAME"
  display.display();
  
  // Esperar a que uno de los jugadores presione un botón para empezar
  while (digitalRead(UP_BUTTON_P1) == HIGH && digitalRead(DOWN_BUTTON_P1) == HIGH &&
         digitalRead(UP_BUTTON_P2) == HIGH && digitalRead(DOWN_BUTTON_P2) == HIGH) {
    delay(100);
  }
  
  unsigned long start = millis();
  display.clearDisplay();
  drawCourt();
  display.display();
  
  while (millis() - start < 2000);
  ball_update = millis();
  paddle_update = ball_update;
  ball_x = random(25, 100); // Ajustado para resolución 128x64
  ball_y = random(3, 60);
}

void drawCourt() {
  display.drawRect(0, 0, 128, 64, WHITE); // Ajustado para resolución 128x64
  display.display();
}

void loop() {
  unsigned long time = millis();    
  static bool up_state_p1 = false;
  static bool down_state_p1 = false;
  static bool up_state_p2 = false;
  static bool down_state_p2 = false;
  
  up_state_p1 |= (digitalRead(UP_BUTTON_P1) == LOW);
  down_state_p1 |= (digitalRead(DOWN_BUTTON_P1) == LOW);
  up_state_p2 |= (digitalRead(UP_BUTTON_P2) == LOW);
  down_state_p2 |= (digitalRead(DOWN_BUTTON_P2) == LOW);

  if (resetBall) {
    ball_x = random(25, 100); 
    ball_y = random(3, 60);
    do {
      ball_dir_x = random(-1, 2);
    } while (ball_dir_x == 0);

    do {
      ball_dir_y = random(-1, 2);
    } while (ball_dir_y == 0);
    
    resetBall = false;
  }

  if (time > ball_update && gameIsRunning) {
    uint8_t new_x = ball_x + ball_dir_x;
    uint8_t new_y = ball_y + ball_dir_y;

    // Verificar colisión con paredes verticales
    if (new_x == 0) { // Jugador 1 anota
      PLAYER1_SCORE++;
      digitalWrite(LED_P1, HIGH); // Encender LED del Jugador 1
      digitalWrite(BUZZER_PIN, HIGH); // Activar buzzer
      delay(200); // Sonido por 200ms
      digitalWrite(BUZZER_PIN, LOW); // Apagar buzzer
      digitalWrite(LED_P1, LOW); // Apagar LED del Jugador 1
      if (PLAYER1_SCORE == MAX_SCORE) {
        gameOver();
      } else {
        showScore();
      }
    }

    if (new_x == 127) { // Jugador 2 anota
      PLAYER2_SCORE++;
      digitalWrite(LED_P2, HIGH); // Encender LED del Jugador 2
      digitalWrite(BUZZER_PIN, HIGH); // Activar buzzer
      delay(200); // Sonido por 200ms
      digitalWrite(BUZZER_PIN, LOW); // Apagar buzzer
      digitalWrite(LED_P2, LOW); // Apagar LED del Jugador 2
      if (PLAYER2_SCORE == MAX_SCORE) {
        gameOver();
      } else {
        showScore();
      }
    }

    // Verificar colisión con paredes horizontales
    if (new_y == 0 || new_y == 63) {
      ball_dir_y = -ball_dir_y;
      new_y += ball_dir_y + ball_dir_y;
    }

    // Verificar colisión con paleta del Jugador 2
    if (new_x == PLAYER2_X && new_y >= player2_y && new_y <= player2_y + PADDLE_HEIGHT) {
      ball_dir_x = -ball_dir_x;
      new_x += ball_dir_x + ball_dir_x;
    }

    // Verificar colisión con paleta del Jugador 1
    if (new_x == PLAYER1_X && new_y >= player1_y && new_y <= player1_y + PADDLE_HEIGHT) {
      ball_dir_x = -ball_dir_x;
      new_x += ball_dir_x + ball_dir_x;
    }

    display.drawPixel(ball_x, ball_y, BLACK);
    display.drawPixel(new_x, new_y, WHITE);
    ball_x = new_x;
    ball_y = new_y;

    ball_update += BALL_RATE;
  }

  if (time > paddle_update && gameIsRunning) {
    paddle_update += PADDLE_RATE;

    // Paleta del Jugador 2 (izquierda)
    display.drawFastVLine(PLAYER2_X, player2_y, PADDLE_HEIGHT, BLACK);
    if (up_state_p2) {
      player2_y -= 1;
    }
    if (down_state_p2) {
      player2_y += 1;
    }
    if (player2_y < 1) player2_y = 1;
    if (player2_y + PADDLE_HEIGHT > 63) player2_y = 63 - PADDLE_HEIGHT;
    display.drawFastVLine(PLAYER2_X, player2_y, PADDLE_HEIGHT, WHITE);

    // Paleta del Jugador 1 (derecha)
    display.drawFastVLine(PLAYER1_X, player1_y, PADDLE_HEIGHT, BLACK);
    if (up_state_p1) {
      player1_y -= 1;
    }
    if (down_state_p1) {
      player1_y += 1;
    }
    up_state_p1 = down_state_p1 = false;
    up_state_p2 = down_state_p2 = false;
    if (player1_y < 1) player1_y = 1;
    if (player1_y + PADDLE_HEIGHT > 63) player1_y = 63 - PADDLE_HEIGHT;
    display.drawFastVLine(PLAYER1_X, player1_y, PADDLE_HEIGHT, WHITE);

    display.display();
  }
}

void gameOver() {
  gameIsRunning = false;
  
  // Animación de parpadeo para el mensaje de victoria
  for (int i = 0; i < 4; i++) { // Parpadea 4 veces
    display.clearDisplay();
    drawCourt(); // Dibuja el borde de la cancha
    
    // Borde decorativo (rectángulo doble)
    display.drawRect(2, 2, 124, 60, WHITE); // Borde exterior
    display.drawRect(4, 4, 120, 56, WHITE); // Borde interior
    
    // Mensaje principal
    display.setTextColor(WHITE);
    display.setTextSize(2); // Tamaño grande para el mensaje
    if (PLAYER1_SCORE > PLAYER2_SCORE) {
      display.setCursor(20, 10); // Centrado aproximadamente
      display.print("P1 Wins!");
          digitalWrite(LED_P1, HIGH); // Apagar LED del Jugador 1
    delay(200);
    digitalWrite(LED_P1, LOW); // Apagar LED del Jugador 1
    } else {
      display.setCursor(20, 10);
      display.print("P2 Wins!");
          digitalWrite(LED_P2, HIGH); // Apagar LED del Jugador 2
    delay(200);
    digitalWrite(LED_P2, LOW); // Apagar LED del Jugador 2
    }
    
    // Puntajes
    display.setTextSize(1); // Tamaño menor para el texto "Score"
    display.setCursor(50, 30);
    display.print("Score");
    
    display.setTextSize(3); // Tamaño grande para los puntajes
    display.setCursor(30, 40); // Puntuación del Jugador 2
    display.print(String(PLAYER2_SCORE));
    display.setCursor(80, 40); // Puntuación del Jugador 1
    display.print(String(PLAYER1_SCORE));
    
    display.display();
    digitalWrite(BUZZER_PIN, HIGH); // Activar buzzer
    delay(200); // Sonido por 200ms
    digitalWrite(BUZZER_PIN, LOW); // Apagar buzzer
    delay(300); // Mostrar por 0.5 segundos (200ms buzzer + 300ms silencio)
    
    // Ocultar el mensaje para el efecto de parpadeo
    display.clearDisplay();
    drawCourt();
    display.drawRect(2, 2, 124, 60, WHITE);
    display.drawRect(4, 4, 120, 56, WHITE);
    display.setTextSize(1);
    display.setCursor(50, 30);
    display.print("Score");
    display.setTextSize(3);
    display.setCursor(30, 40);
    display.print(String(PLAYER2_SCORE));
    display.setCursor(80, 40);
    display.print(String(PLAYER1_SCORE));
    display.display();
    delay(200); // Oculto por 0.2 segundos
  }
  
  // Mostrar la pantalla final sin parpadeo
  display.clearDisplay();
  drawCourt();
  display.drawRect(2, 2, 124, 60, WHITE);
  display.drawRect(4, 4, 120, 56, WHITE);
  display.setTextSize(2);
  if (PLAYER1_SCORE > PLAYER2_SCORE) {
    display.setCursor(20, 10);
    display.print("P1 Wins!");
    digitalWrite(LED_P1, HIGH); // Apagar LED del Jugador 1
  } else {
    display.setCursor(20, 10);
    display.print("P2 Wins!");
        digitalWrite(LED_P2, HIGH); // Apagar LED del Jugador 2
  }
  display.setTextSize(1);
  display.setCursor(50, 30);
  display.print("Score");
  display.setTextSize(3);
  display.setCursor(30, 40);
  display.print(String(PLAYER2_SCORE));
  display.setCursor(80, 40);
  display.print(String(PLAYER1_SCORE));
  display.display();
  
  // Esperar input del usuario para reiniciar
  while (digitalRead(UP_BUTTON_P1) == HIGH && digitalRead(DOWN_BUTTON_P1) == HIGH &&
         digitalRead(UP_BUTTON_P2) == HIGH && digitalRead(DOWN_BUTTON_P2) == HIGH) {
    delay(100);
  }
  
  // Reiniciar el juego
  gameIsRunning = true;
  PLAYER1_SCORE = PLAYER2_SCORE = 0;
  digitalWrite(LED_P1, LOW); // Apagar LED del Jugador 1 al reiniciar
  digitalWrite(LED_P2, LOW); // Apagar LED del Jugador 2 al reiniciar
  
  unsigned long start = millis();
  display.clearDisplay();
  drawCourt();
  display.display();
  while (millis() - start < 2000);
  ball_update = millis();    
  paddle_update = ball_update;
  gameIsRunning = true;
  resetBall = true;
}

void showScore() {
  gameIsRunning = false;
  display.clearDisplay();
  drawCourt();
  
  display.setTextColor(WHITE);
  display.setTextSize(2);
  display.setCursor(15, 4);
  display.print("Score");

  display.setTextSize(3);
  display.setCursor(30, 30);
  display.print(String(PLAYER2_SCORE)); // Puntuación del Jugador 2
  display.setCursor(80, 30);
  display.print(String(PLAYER1_SCORE)); // Puntuación del Jugador 1

  display.display();
  delay(2000);
  unsigned long start = millis();

  display.clearDisplay();
  drawCourt();
  display.display();
  digitalWrite(LED_P1, LOW); // Apagar LED del Jugador 1 después de mostrar puntaje
  digitalWrite(LED_P2, LOW); // Apagar LED del Jugador 2 después de mostrar puntaje
  while (millis() - start < 2000);
  ball_update = millis();    
  paddle_update = ball_update;
  gameIsRunning = true;
  resetBall = true;
}