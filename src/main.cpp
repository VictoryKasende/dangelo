#include <Arduino.h>
#include <WiFi.h>
#include <ArduinoJson.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>

// Configuration WiFi - MODIFIEZ AVEC VOS IDENTIFIANTS
const char* ssid = "Mk";
const char* password = "12341234";

// Pins des pompes (GPIO)
const int POMPE1_PIN = 2;
const int POMPE2_PIN = 4;
const int POMPE3_PIN = 5;
const int POMPE4_PIN = 18;

// État des pompes (false = éteinte, true = allumée)
bool etatPompes[4] = {false, false, false, false};

// Configuration du client HTTPS
WiFiClientSecure client;
HTTPClient https;
const char* serverURL = "https://ut-msiri.org/dangelo/pompes.php";
unsigned long derniereMiseAJour = 0;
const unsigned long intervalleMAJ = 2000; // Vérification toutes les 2 secondes

// Fonction pour appliquer l'état d'une pompe
void appliquerEtatPompe(int numero, bool etat) {
  if (numero >= 1 && numero <= 4) {
    etatPompes[numero - 1] = etat;
    
    switch (numero) {
      case 1:
        digitalWrite(POMPE1_PIN, etat ? HIGH : LOW);
        break;
      case 2:
        digitalWrite(POMPE2_PIN, etat ? HIGH : LOW);
        break;
      case 3:
        digitalWrite(POMPE3_PIN, etat ? HIGH : LOW);
        break;
      case 4:
        digitalWrite(POMPE4_PIN, etat ? HIGH : LOW);
        break;
    }
    
    Serial.printf("Pompe %d %s (commande serveur)\n", numero, etat ? "allumée" : "éteinte");
  }
}

// Fonction pour vérifier les commandes du serveur
void verifierCommandesServeur() {
  if (WiFi.status() == WL_CONNECTED) {
    client.setInsecure(); // Pour HTTPS sans vérification de certificat
    https.begin(client, serverURL);
    https.addHeader("Content-Type", "application/json");
    
    int httpCode = https.GET();
    
    if (httpCode == HTTP_CODE_OK) {
      String payload = https.getString();
      Serial.println("Réponse serveur: " + payload);
      
      DynamicJsonDocument doc(1024);
      DeserializationError error = deserializeJson(doc, payload);
      
      if (!error) {
        // Vérifier s'il y a des commandes pour chaque pompe
        if (doc.containsKey("pompe1")) {
          String etatStr = doc["pompe1"];
          bool etat = (etatStr == "ON");
          if (etat != etatPompes[0]) {
            appliquerEtatPompe(1, etat);
          }
        }
        
        if (doc.containsKey("pompe2")) {
          String etatStr = doc["pompe2"];
          bool etat = (etatStr == "ON");
          if (etat != etatPompes[1]) {
            appliquerEtatPompe(2, etat);
          }
        }
        
        if (doc.containsKey("pompe3")) {
          String etatStr = doc["pompe3"];
          bool etat = (etatStr == "ON");
          if (etat != etatPompes[2]) {
            appliquerEtatPompe(3, etat);
          }
        }
        
        if (doc.containsKey("pompe4")) {
          String etatStr = doc["pompe4"];
          bool etat = (etatStr == "ON");
          if (etat != etatPompes[3]) {
            appliquerEtatPompe(4, etat);
          }
        }
        
        // Commande globale pour toutes les pompes
        if (doc.containsKey("toutes")) {
          String etatStr = doc["toutes"];
          bool etat = (etatStr == "ON");
          for (int i = 1; i <= 4; i++) {
            if (etat != etatPompes[i-1]) {
              appliquerEtatPompe(i, etat);
            }
          }
        }
      } else {
        Serial.println("Erreur parsing JSON: " + String(error.c_str()));
      }
    } else {
      Serial.printf("Erreur HTTP: %d\n", httpCode);
    }
    
    https.end();
  }
}

void setup() {
  Serial.begin(115200);
  Serial.println("Démarrage du système de contrôle des pompes...");
  
  // Configuration des pins en sortie
  pinMode(POMPE1_PIN, OUTPUT);
  pinMode(POMPE2_PIN, OUTPUT);
  pinMode(POMPE3_PIN, OUTPUT);
  pinMode(POMPE4_PIN, OUTPUT);
  
  // Initialisation : toutes les pompes éteintes
  digitalWrite(POMPE1_PIN, LOW);
  digitalWrite(POMPE2_PIN, LOW);
  digitalWrite(POMPE3_PIN, LOW);
  digitalWrite(POMPE4_PIN, LOW);
  
  // Connexion WiFi
  WiFi.begin(ssid, password);
  Serial.print("Connexion au WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("Connecté ! Adresse IP: ");
  Serial.println(WiFi.localIP());
  
  Serial.println("Client HTTPS configuré pour: " + String(serverURL));
  Serial.println("Vérification des commandes serveur toutes les " + String(intervalleMAJ/1000) + " secondes");
  Serial.println("Système de contrôle des pompes en mode client prêt !");
}

void loop() {
  // Vérifier les commandes du serveur toutes les X secondes
  unsigned long maintenant = millis();
  if (maintenant - derniereMiseAJour >= intervalleMAJ) {
    verifierCommandesServeur();
    derniereMiseAJour = maintenant;
  }
  
  // Petit délai pour éviter de surcharger le processeur
  delay(100);
}

