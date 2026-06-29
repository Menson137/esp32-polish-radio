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