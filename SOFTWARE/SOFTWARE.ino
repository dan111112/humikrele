
#include <WiFi.h>
#include <PubSubClient.h>

// ==================================
// CONFIGURACION DE LA PLACA
// ==================================

#define RELE1 32
#define RELE2 33

#define ENCENDIDO HIGH
#define APAGADO LOW

// ==================================
// CONFIGURACION WIFI
// ==================================

const char* ssid = "NOMBRE_WIFI";
const char* password = "CONTRASENA_WIFI";

// ==================================
// CONFIGURACION MQTT
// ==================================

const char* mqtt_server = "IP_O_DOMINIO_DEL_SERVIDOR";
const int mqtt_port = 1883;

const char* mqtt_user = "";
const char* mqtt_password = "";

const char* topic_rele1 = "placa/rele1";
const char* topic_rele2 = "placa/rele2";

// ==================================

WiFiClient espClient;
PubSubClient client(espClient);

bool modoMQTT = false;

// ==================================
// CONTROL DE RELES
// ==================================

void controlarRele(int pin, String mensaje) {

  mensaje.trim();
  mensaje.toUpperCase();

  if (mensaje == "ON") {
    digitalWrite(pin, ENCENDIDO);
    Serial.println("Rele encendido");
  }
  else if (mensaje == "OFF") {
    digitalWrite(pin, APAGADO);
    Serial.println("Rele apagado");
  }
}

// ==================================
// RECEPCION MQTT
// ==================================

void callback(char* topic, byte* payload, unsigned int length) {

  String mensaje = "";

  for (int i = 0; i < length; i++) {
    mensaje += (char)payload[i];
  }

  Serial.print("MQTT recibido: ");
  Serial.println(mensaje);

  if (String(topic) == topic_rele1) {
    controlarRele(RELE1, mensaje);
  }

  else if (String(topic) == topic_rele2) {
    controlarRele(RELE2, mensaje);
  }
}

// ==================================
// WIFI
// ==================================

void conectarWiFi() {

  Serial.print("Conectando a WiFi");

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi conectado");
  Serial.println(WiFi.localIP());
}

// ==================================
// MQTT
// ==================================

void conectarMQTT() {

  while (!client.connected()) {

    Serial.println("Conectando a Mosquitto...");

   String clientId = "ESP32-RELES";

    bool conectado;

    if (strlen(mqtt_user) > 0) {
      conectado = client.connect(
        clientId.c_str(),
        mqtt_user,
        mqtt_password
      );
    } else {
      conectado = client.connect(clientId.c_str());
    }

    if (conectado) {

      Serial.println("Conectado a Mosquitto");

      client.subscribe(topic_rele1);
      client.subscribe(topic_rele2);

    } else {

      Serial.print("Error MQTT: ");
      Serial.println(client.state());

      delay(3000);
    }
  }
}

// ==================================
// PRUEBA MANUAL POR SERIAL
// ==================================

void pruebaManual(char comando) {

  switch (comando) {

    case '1':
      digitalWrite(RELE1, ENCENDIDO);
      Serial.println("Rele 1 encendido");
      break;

    case '2':
      digitalWrite(RELE1, APAGADO);
      Serial.println("Rele 1 apagado");
      break;

    case '3':
      digitalWrite(RELE2, ENCENDIDO);
      Serial.println("Rele 2 encendido");
      break;

    case '4':
      digitalWrite(RELE2, APAGADO);
      Serial.println("Rele 2 apagado");
      break;

    case '5':
      digitalWrite(RELE1, ENCENDIDO);
      digitalWrite(RELE2, ENCENDIDO);
      Serial.println("Ambos reles encendidos");
      break;

    case '6':
      digitalWrite(RELE1, APAGADO);
      digitalWrite(RELE2, APAGADO);
      Serial.println("Ambos reles apagados");
      break;

    case '7':
      modoMQTT = true;
      Serial.println("Modo MQTT seleccionado");
      break;

    case '8':
      modoMQTT = false;
      Serial.println("Modo prueba manual seleccionado");
      break;

    default:
      Serial.println("Comando incorrecto");
      break;
  }
}

// ==================================
// SETUP
// ==================================

void setup() {

  Serial.begin(115200);

  pinMode(RELE1, OUTPUT);
  pinMode(RELE2, OUTPUT);

  digitalWrite(RELE1, APAGADO);
  digitalWrite(RELE2, APAGADO);

  Serial.println("\nPLACA DE DOS RELES - ESP32");
  Serial.println("--------------------------");
  Serial.println("1 - Encender rele 1");
  Serial.println("2 - Apagar rele 1");
  Serial.println("3 - Encender rele 2");
  Serial.println("4 - Apagar rele 2");
  Serial.println("5 - Encender ambos");
  Serial.println("6 - Apagar ambos");
  Serial.println("7 - Activar modo MQTT");
  Serial.println("8 - Activar modo prueba manual");

}

// ==================================
// LOOP
// ==================================

void loop() {

  if (Serial.available() > 0) {

    char comando = Serial.read();

    if (comando != '\n' && comando != '\r') {
      pruebaManual(comando);
    }
  }

  if (modoMQTT) {

    if (WiFi.status() != WL_CONNECTED) {
      conectarWiFi();
    }

    if (!client.connected()) {
      conectarMQTT();
    }

    client.loop();
  }
}
