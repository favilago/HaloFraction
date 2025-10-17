//+	Aumenta intensidad del anillo blanco
//-	Disminuye intensidad del anillo blanco
//p	Registra intensidad al anular velo
//r	Registra intensidad al recuperar velo
//f	Muestra intensidades registradas
//c	Cambia color central (verde → rojo → azul → ...)
//c+	Aumenta brillo central (pasos de 25)
//c-	Disminuye brillo central (pasos de 25)


#include <Adafruit_NeoPixel.h>
#define PIN 6
#define NUMPIXELS 12

Adafruit_NeoPixel pixels(NUMPIXELS, PIN, NEO_GRB + NEO_KHZ800);

// Pines RGB central
int redPin = 10;
int greenPin = 9;
int bluePin = 11;

// Variables de intensidad
int ringBrightness = 0;       // el anillo empieza apagado
int centerBrightness = 150;   // intensidad inicial de luz central
int stepRing = 5;             // incremento del anillo
int stepCenter = 25;          // incremento del LED central

// Estados
int colorState = 0; // 0=verde, 1=rojo, 2=azul
int intensidad_p = -1;
int intensidad_r = -1;

void setup() {
  Serial.begin(9600);
  pixels.begin();

  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);

  Serial.println("=== Control de iluminacion iniciado ===");
  Serial.println("Usa '+' y '-' para modificar intensidad del anillo.");
  Serial.println("Pulsa 'p' (velo anulado), 'r' (velo recuperado), 'f' (finalizar).");
  Serial.println("Pulsa 'c' para cambiar color central y 'c+'/'c-' para intensidad central.");
  
  actualizarAnillo();
  actualizarCentro();
}

void loop() {
  if (Serial.available() > 0) {
    String input = Serial.readStringUntil('\n');
    input.trim();

    if (input == "+") {
      ringBrightness += stepRing;
      if (ringBrightness > 255) ringBrightness = 255;
      actualizarAnillo();
      Serial.print("Intensidad anillo: ");
      Serial.println(ringBrightness);
    }

    else if (input == "-") {
      ringBrightness -= stepRing;
      if (ringBrightness < 0) ringBrightness = 0;
      actualizarAnillo();
      Serial.print("Intensidad anillo: ");
      Serial.println(ringBrightness);
    }

    else if (input == "p") {
      intensidad_p = ringBrightness;
      Serial.print("Intensidad en 'p' (velo anulado): ");
      Serial.println(intensidad_p);
    }

    else if (input == "r") {
      intensidad_r = ringBrightness;
      Serial.print("Intensidad en 'r' (velo recuperado): ");
      Serial.println(intensidad_r);
    }

    else if (input == "f") {
      Serial.println("=== RESULTADOS DE LA PRUEBA ===");
      Serial.print("Intensidad en 'p': ");
      if (intensidad_p >= 0) Serial.println(intensidad_p); else Serial.println("No registrada");
      Serial.print("Intensidad en 'r': ");
      if (intensidad_r >= 0) Serial.println(intensidad_r); else Serial.println("No registrada");
      Serial.println("===============================");
    }

    else if (input == "c") {
      colorState = (colorState + 1) % 3; // cambia color
      actualizarCentro();
      mostrarColorActual();
    }

    else if (input == "c+") {
      centerBrightness += stepCenter;
      if (centerBrightness > 255) centerBrightness = 255;
      actualizarCentro();
      Serial.print("Intensidad luz central: ");
      Serial.println(centerBrightness);
    }

    else if (input == "c-") {
      centerBrightness -= stepCenter;
      if (centerBrightness < 0) centerBrightness = 0;
      actualizarCentro();
      Serial.print("Intensidad luz central: ");
      Serial.println(centerBrightness);
    }
  }
}

// ---------------- FUNCIONES ----------------

void actualizarAnillo() {
  for (int i = 0; i < NUMPIXELS; i++) {
    pixels.setPixelColor(i, pixels.Color(ringBrightness, ringBrightness, ringBrightness)); // blanco
  }
  pixels.show();
}

void actualizarCentro() {
  int r = 0, g = 0, b = 0;
  if (colorState == 0) g = centerBrightness;  // verde
  else if (colorState == 1) r = centerBrightness; // rojo
  else if (colorState == 2) b = centerBrightness; // azul

  analogWrite(redPin, r);
  analogWrite(greenPin, g);
  analogWrite(bluePin, b);
}

void mostrarColorActual() {
  Serial.print("Color central: ");
  if (colorState == 0) Serial.println("VERDE");
  else if (colorState == 1) Serial.println("ROJO");
  else if (colorState == 2) Serial.println("AZUL");
}
