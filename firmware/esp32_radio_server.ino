#include <WiFi.h>
#include <WebServer.h>
#include <SPIFFS.h>
#include <FS.h>
#include <LittleFS.h>

// ===== KONFIGURACJA WiFi =====
const char* ssid = "TWOJA_NAZWA_SIECI";      // EDYTUJ TO!
const char* password = "TWOJE_HASLO";          // EDYTUJ TO!

// ===== KONFIGURACJA SERWERA =====
WebServer server(80);

// HTML strony (inline)
const char* htmlPage = R"====(
<!DOCTYPE html>
<html lang="pl">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>ESP32 Polish Radio 📻</title>
    <link rel="stylesheet" href="/styles.css">
</head>
<body>
    <div class="container">
        <header>
            <h1>📻 Polish Radio</h1>
            <p class="subtitle">Polskie Stacje Radiowe</p>
        </header>

        <div class="player-section">
            <div class="now-playing">
                <div class="station-logo" id="stationLogo">🎙️</div>
                <div class="station-info">
                    <h2 id="stationName">Wybierz stację</h2>
                    <p id="stationFreq">---</p>
                </div>
            </div>

            <audio id="radioPlayer" controls>
                Your browser does not support the audio element.
            </audio>
        </div>

        <div class="stations-section">
            <h3>Dostępne Stacje</h3>
            <div class="search-box">
                <input type="text" id="searchInput" placeholder="🔍 Szukaj stacji...">
            </div>
            <div class="stations-grid" id="stationsContainer">
                <!-- Stacje będą załadowane tutaj przez JavaScript -->
            </div>
        </div>

        <footer>
            <p>ESP32 Polish Radio Server • Developed with ❤️</p>
        </footer>
    </div>

    <script src="/script.js"></script>
</body>
</html>
)==";

const char* cssStyles = R"====(
* {
    margin: 0;
    padding: 0;
    box-sizing: border-box;
}

body {
    font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif;
    background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);
    color: #333;
    min-height: 100vh;
    padding: 20px;
}

.container {
    max-width: 1200px;
    margin: 0 auto;
    background: white;
    border-radius: 20px;
    box-shadow: 0 10px 40px rgba(0, 0, 0, 0.2);
    overflow: hidden;
}

header {
    background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);
    color: white;
    padding: 40px 20px;
    text-align: center;
}

header h1 {
    font-size: 2.5rem;
    margin-bottom: 10px;
}

.subtitle {
    font-size: 1.1rem;
    opacity: 0.9;
}

.player-section {
    padding: 30px 20px;
    background: #f8f9fa;
    border-bottom: 1px solid #e0e0e0;
}

.now-playing {
    display: flex;
    align-items: center;
    gap: 20px;
    margin-bottom: 20px;
    background: white;
    padding: 20px;
    border-radius: 15px;
    box-shadow: 0 2px 10px rgba(0, 0, 0, 0.05);
}

.station-logo {
    font-size: 3rem;
    min-width: 80px;
    text-align: center;
}

.station-info h2 {
    color: #667eea;
    margin-bottom: 5px;
}

.station-info p {
    color: #999;
    font-size: 0.9rem;
}

audio {
    width: 100%;
    height: 50px;
    margin-top: 15px;
}

.stations-section {
    padding: 30px 20px;
}

.stations-section h3 {
    color: #333;
    margin-bottom: 20px;
    font-size: 1.5rem;
}

.search-box {
    margin-bottom: 25px;
}

.search-box input {
    width: 100%;
    padding: 12px 15px;
    border: 2px solid #e0e0e0;
    border-radius: 25px;
    font-size: 1rem;
    transition: border-color 0.3s;
}

.search-box input:focus {
    outline: none;
    border-color: #667eea;
}

.stations-grid {
    display: grid;
    grid-template-columns: repeat(auto-fill, minmax(280px, 1fr));
    gap: 20px;
}

.station-card {
    background: white;
    border: 2px solid #f0f0f0;
    border-radius: 15px;
    padding: 20px;
    cursor: pointer;
    transition: all 0.3s ease;
    text-align: center;
}

.station-card:hover {
    border-color: #667eea;
    box-shadow: 0 5px 20px rgba(102, 126, 234, 0.2);
    transform: translateY(-5px);
}

.station-card .logo {
    font-size: 2.5rem;
    margin-bottom: 10px;
}

.station-card h4 {
    color: #333;
    margin-bottom: 5px;
    font-size: 1.1rem;
}

.station-card p {
    color: #999;
    font-size: 0.9rem;
    margin-bottom: 10px;
}

.station-card .freq {
    background: #667eea;
    color: white;
    padding: 5px 10px;
    border-radius: 20px;
    font-size: 0.85rem;
    display: inline-block;
}

.station-card.playing {
    border-color: #667eea;
    background: linear-gradient(135deg, rgba(102, 126, 234, 0.1) 0%, rgba(118, 75, 162, 0.1) 100%);
}

footer {
    background: #f8f9fa;
    padding: 20px;
    text-align: center;
    color: #999;
    border-top: 1px solid #e0e0e0;
}

@media (max-width: 768px) {
    header h1 {
        font-size: 1.8rem;
    }

    .now-playing {
        flex-direction: column;
        text-align: center;
    }

    .stations-grid {
        grid-template-columns: 1fr;
    }
}
)==";

const char* jsScript = R"====(
let stations = [];
let currentStation = null;
const player = document.getElementById('radioPlayer');
const stationName = document.getElementById('stationName');
const stationFreq = document.getElementById('stationFreq');
const stationLogo = document.getElementById('stationLogo');
const stationsContainer = document.getElementById('stationsContainer');
const searchInput = document.getElementById('searchInput');

// Załadowanie stacji z serwera
async function loadStations() {
    try {
        const response = await fetch('/stations.json');
        stations = await response.json();
        displayStations(stations);
    } catch (error) {
        console.error('Błąd przy ładowaniu stacji:', error);
        stationsContainer.innerHTML = '<p>Błąd przy ładowaniu stacji</p>';
    }
}

// Wyświetlenie stacji
function displayStations(stationsToDisplay) {
    stationsContainer.innerHTML = '';
    stationsToDisplay.forEach(station => {
        const card = document.createElement('div');
        card.className = 'station-card';
        if (currentStation && currentStation.name === station.name) {
            card.classList.add('playing');
        }
        card.innerHTML = `
            <div class="logo">${station.logo}</div>
            <h4>${station.name}</h4>
            <p>${station.category}</p>
            <div class="freq">${station.frequency}</div>
        `;
        card.addEventListener('click', () => playStation(station, card));
        stationsContainer.appendChild(card);
    });
}

// Odtwarzanie stacji
function playStation(station, cardElement) {
    currentStation = station;
    
    // Zaktualizuj UI
    stationName.textContent = station.name;
    stationFreq.textContent = station.frequency;
    stationLogo.textContent = station.logo;
    
    // Ustaw adres strumienia
    player.src = station.url;
    player.play();
    
    // Podświetl kartę
    document.querySelectorAll('.station-card').forEach(card => {
        card.classList.remove('playing');
    });
    cardElement.classList.add('playing');
}

// Wyszukiwanie
searchInput.addEventListener('input', (e) => {
    const searchTerm = e.target.value.toLowerCase();
    const filtered = stations.filter(station => 
        station.name.toLowerCase().includes(searchTerm) ||
        station.category.toLowerCase().includes(searchTerm)
    );
    displayStations(filtered);
});

// Załaduj stacje przy starcie
loadStations();
)==";

// ===== STACJE RADIOWE (JSON) =====
const char* stationsJson = R"====(
[
  {"name": "RMF FM", "frequency": "101.2 FM", "url": "http://195.150.20.242:8000/rmf_fm", "logo": "📻", "category": "Muzyka Pop"},
  {"name": "RMF MAXXX", "frequency": "107.6 FM", "url": "http://195.150.20.242:8000/rmf_maxxx", "logo": "🎸", "category": "Rock"},
  {"name": "RMF 24", "frequency": "100.0 FM", "url": "http://195.150.20.242:8000/rmf24", "logo": "📰", "category": "Wiadomości"},
  {"name": "ZET", "frequency": "96.8 FM", "url": "http://zet.relayfeed.com:8000/zet.aac", "logo": "📡", "category": "Muzyka Pop"},
  {"name": "ZET GOLD", "frequency": "99.4 FM", "url": "http://zet.relayfeed.com:8000/zetgold.aac", "logo": "✨", "category": "Klasyka"},
  {"name": "Rock FM", "frequency": "104.9 FM", "url": "http://rockfm128.radiosip.net:8000/", "logo": "🎸", "category": "Rock"},
  {"name": "Tok FM", "frequency": "101.6 FM", "url": "http://stream.tokfm.pl:8000/stream", "logo": "💬", "category": "Rozmowy"},
  {"name": "Polskie Radio 1", "frequency": "93.0 FM", "url": "http://stream3.polskieradio.pl:8000/", "logo": "🎙️", "category": "Informacja"},
  {"name": "Polskie Radio 2", "frequency": "89.1 FM", "url": "http://stream2.polskieradio.pl:8000/", "logo": "🎙️", "category": "Muzyka"},
  {"name": "Polskie Radio 3", "frequency": "96.8 FM", "url": "http://stream3.polskieradio.pl:8000/", "logo": "🎙️", "category": "Kultura"},
  {"name": "Polskie Radio 24", "frequency": "105.0 FM", "url": "http://stream6.polskieradio.pl:8000/", "logo": "📻", "category": "Wiadomości"},
  {"name": "Eska", "frequency": "103.2 FM", "url": "http://stream1.eska.pl:8000/", "logo": "🎵", "category": "Muzyka Pop"},
  {"name": "Antyradio", "frequency": "104.6 FM", "url": "http://stream.antyradio.pl:8000/", "logo": "🔥", "category": "Metal"},
  {"name": "Maryja", "frequency": "103.9 FM", "url": "http://stream.maryja.pl:8000/", "logo": "✝️", "category": "Religijna"},
  {"name": "Planeta FM", "frequency": "96.4 FM", "url": "http://stream.planetafm.pl:8000/", "logo": "🌍", "category": "Muzyka Pop"},
  {"name": "Vox FM", "frequency": "106.2 FM", "url": "http://stream.voxfm.pl:8000/", "logo": "📢", "category": "Muzyka Pop"},
  {"name": "Wawa FM", "frequency": "101.0 FM", "url": "http://stream.wawafm.pl:8000/", "logo": "🏙️", "category": "Lokalna"},
  {"name": "Radio Plus", "frequency": "105.5 FM", "url": "http://stream.radioplus.pl:8000/", "logo": "➕", "category": "Muzyka"},
  {"name": "Radio Złota", "frequency": "98.7 FM", "url": "http://stream.radiozlota.pl:8000/", "logo": "💛", "category": "Klasyka"},
  {"name": "Radio Kolor", "frequency": "102.5 FM", "url": "http://stream.radiokolor.pl:8000/", "logo": "🎨", "category": "Dla Dzieci"}
]
)==";

void setup() {
    Serial.begin(115200);
    delay(2000);
    
    Serial.println("\n\nESP32 Polish Radio Server");
    Serial.println("========================\n");
    
    // Inicjalizacja WiFi
    WiFi.mode(WIFI_STA);
    WiFi.begin(ssid, password);
    
    Serial.print("Łączenie z WiFi: ");
    Serial.println(ssid);
    
    int attempts = 0;
    while (WiFi.status() != WL_CONNECTED && attempts < 20) {
        delay(500);
        Serial.print(".");
        attempts++;
    }
    
    if (WiFi.status() == WL_CONNECTED) {
        Serial.println("\n✓ Połączono z WiFi!");
        Serial.print("IP Address: ");
        Serial.println(WiFi.localIP());
        Serial.print("Otwórz w przeglądarce: http://");
        Serial.print(WiFi.localIP());
        Serial.println("/");
    } else {
        Serial.println("\n✗ Nie udało się połączyć z WiFi");
        Serial.println("Sprawdź SSID i hasło w kodzie!");
    }
    
    // Konfiguracja routes serwera
    server.on("/", handleRoot);
    server.on("/styles.css", handleCSS);
    server.on("/script.js", handleJS);
    server.on("/stations.json", handleStations);
    server.onNotFound(handleNotFound);
    
    server.begin();
    Serial.println("\nSerwer HTTP uruchomiony!");
}

void loop() {
    server.handleClient();
    delay(1);
}

void handleRoot() {
    server.send(200, "text/html", htmlPage);
}

void handleCSS() {
    server.send(200, "text/css", cssStyles);
}

void handleJS() {
    server.send(200, "application/javascript", jsScript);
}

void handleStations() {
    server.send(200, "application/json", stationsJson);
}

void handleNotFound() {
    server.send(404, "text/plain", "404 - Not Found");
}
