# 🚰 Système de Contrôle de Pompes ESP32

## 📋 Description

Ce projet implémente un système de contrôle automatique de 4 pompes utilisant un ESP32 comme client HTTPS. L'ESP32 écoute en temps réel les commandes d'un serveur distant pour allumer ou éteindre les pompes de manière automatique.

## ✨ Fonctionnalités

- 🌐 **Client HTTPS** : Connexion sécurisée au serveur de contrôle
- 🔄 **Temps réel** : Vérification automatique des commandes toutes les 2 secondes
- 🎮 **4 Pompes indépendantes** : Contrôle individuel ou global
- 📊 **Logs détaillés** : Monitoring complet via Serial Monitor
- 🔧 **Configuration simple** : Paramètres WiFi et serveur facilement modifiables

## 🛠️ Matériel requis

- **ESP32 Dev Board**
- **4 Relais** (pour contrôler les pompes)
- **4 Pompes** (ou tout autre équipement à contrôler)
- **Connexion WiFi**

## 🔌 Schéma de câblage

| Pompe | GPIO ESP32 | Relais |
|-------|------------|--------|
| Pompe 1 | GPIO 2 | Relais 1 |
| Pompe 2 | GPIO 4 | Relais 2 |
| Pompe 3 | GPIO 5 | Relais 3 |
| Pompe 4 | GPIO 18 | Relais 4 |

## ⚙️ Configuration

### 1. Paramètres WiFi
Modifiez dans `src/main.cpp` :
```cpp
const char* ssid = "VotreSSID";
const char* password = "VotreMotDePasse";
```

### 2. URL du serveur
```cpp
const char* serverURL = "https://ut-msiri.org/dangelo/pompes.php";
```

### 3. Pins GPIO (optionnel)
```cpp
const int POMPE1_PIN = 2;
const int POMPE2_PIN = 4;
const int POMPE3_PIN = 5;
const int POMPE4_PIN = 18;
```

## 📡 Format des données du serveur

Le serveur doit retourner un JSON avec le format suivant :

### Contrôle individuel :
```json
{
  "pompe1": "ON",
  "pompe2": "OFF",
  "pompe3": "ON",
  "pompe4": "OFF"
}
```

### Contrôle global :
```json
{
  "toutes": "ON"
}
```

**Valeurs acceptées :** `"ON"` (allumé) ou `"OFF"` (éteint)

## 🚀 Installation et utilisation

### 1. Prérequis
- [PlatformIO IDE](https://platformio.org/platformio-ide)
- [Visual Studio Code](https://code.visualstudio.com/)

### 2. Installation
```bash
git clone <votre-repo>
cd dangelo
```

### 3. Compilation et upload
```bash
pio run -t upload
```

### 4. Monitoring
```bash
pio device monitor
```

## 📦 Dépendances

Les bibliothèques suivantes sont automatiquement installées via `platformio.ini` :

- `bblanchon/ArduinoJson@^6.21.3` - Parsing JSON
- `esphome/AsyncTCP-esphome@^2.1.4` - Connexions TCP asynchrones
- `esphome/ESPAsyncWebServer-esphome@^3.2.2` - Serveur web (non utilisé en mode client)

## 🔧 Fonctionnement

1. **Démarrage** : L'ESP32 se connecte au WiFi
2. **Boucle principale** : 
   - Requête HTTPS vers le serveur toutes les 2 secondes
   - Parsing de la réponse JSON
   - Comparaison avec l'état actuel des pompes
   - Application des changements nécessaires
3. **Logs** : Toutes les actions sont loggées dans le Serial Monitor

## 📊 Exemple de logs

```
Démarrage du système de contrôle des pompes...
Connexion au WiFi.....
Connecté ! Adresse IP: 192.168.1.100
Client HTTPS configuré pour: https://ut-msiri.org/dangelo/pompes.php
Vérification des commandes serveur toutes les 2 secondes
Système de contrôle des pompes en mode client prêt !

Réponse serveur: {"pompe1":"ON","pompe2":"OFF","pompe3":"ON","pompe4":"OFF"}
Pompe 1 allumée (commande serveur)
Pompe 3 allumée (commande serveur)
```

## 🐛 Dépannage

### Problème de connexion WiFi
- Vérifiez le SSID et mot de passe
- Assurez-vous que l'ESP32 est à portée du WiFi

### Erreurs HTTPS
- Vérifiez l'URL du serveur
- Contrôlez la connexion internet

### Relais qui ne s'activent pas
- Vérifiez le câblage des GPIO
- Testez avec un multimètre
- Vérifiez que le serveur retourne le bon format JSON

### Parsing JSON échoue
- Vérifiez le format de réponse du serveur
- Augmentez la taille du buffer JSON si nécessaire

## 📈 Optimisations possibles

- **Intervalle configurable** : Modifier `intervalleMAJ` pour ajuster la fréquence
- **Retry automatique** : Ajouter une logique de réessai en cas d'échec
- **OTA Updates** : Mise à jour du firmware à distance
- **Capteurs** : Ajouter des capteurs de feedback des pompes

## 📄 Licence

Ce projet est sous licence MIT. Voir le fichier `LICENSE` pour plus de détails.

## 👥 Contribution

Les contributions sont les bienvenues ! N'hésitez pas à :
- Signaler des bugs
- Proposer des améliorations
- Soumettre des pull requests

## 📞 Support

Pour toute question ou problème, ouvrez une issue sur le repository GitHub.

---

**Développé avec ❤️ pour l'automatisation de pompes**
