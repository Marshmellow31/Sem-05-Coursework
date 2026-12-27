// CS367 Lab 2: Rajasthan tour using Simulated Annealing.
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <vector>
using namespace std;

struct Place {
    string name;
    double latitude;
    double longitude;
};

// Straight-line distance between two latitude-longitude points in kilometres.
double distanceKm(const Place& a, const Place& b) {
    const double PI = 3.141592653589793;
    const double EARTH_RADIUS = 6371.0;
    double lat1 = a.latitude * PI / 180.0;
    double lat2 = b.latitude * PI / 180.0;
    double dLat = (b.latitude - a.latitude) * PI / 180.0;
    double dLon = (b.longitude - a.longitude) * PI / 180.0;

    double value = sin(dLat / 2) * sin(dLat / 2)
                 + cos(lat1) * cos(lat2) * sin(dLon / 2) * sin(dLon / 2);
    return 2 * EARTH_RADIUS * asin(sqrt(value));
}

// Add every journey leg, including the return to the first place.
double tourLength(const vector<int>& tour, const vector<Place>& places) {
    double total = 0.0;
    for (int i = 0; i < (int)tour.size(); i++) {
        int next = (i + 1) % tour.size();
        total += distanceKm(places[tour[i]], places[tour[next]]);
    }
    return total;
}

int main() {
    // Mount Abu stays at index 0 because the trip enters Rajasthan from Gujarat.
    vector<Place> places = {
        {"Mount Abu", 24.5926, 72.7156},
        {"Dungarpur", 23.8431, 73.7147},
        {"Udaipur", 24.5854, 73.7125},
        {"Nathdwara", 24.9380, 73.8239},
        {"Kumbhalgarh", 25.1471, 73.5831},
        {"Ranakpur", 25.1141, 73.4721},
        {"Pali", 25.7711, 73.3234},
        {"Jodhpur", 26.2389, 73.0243},
        {"Osian", 26.7271, 72.9079},
        {"Jaisalmer", 26.9157, 70.9083},
        {"Bikaner", 28.0229, 73.3119},
        {"Mandawa", 28.0554, 75.1487},
        {"Jaipur", 26.9124, 75.7873},
        {"Alwar", 27.5530, 76.6346},
        {"Bharatpur", 27.2152, 77.5030},
        {"Sawai Madhopur", 26.0173, 76.5026},
        {"Kota", 25.2138, 75.8648},
        {"Bundi", 25.4305, 75.6499},
        {"Chittorgarh", 24.8887, 74.6269},
        {"Ajmer", 26.4499, 74.6399},
        {"Pushkar", 26.4897, 74.5511}
    };

    mt19937 generator(42); // Fixed seed gives the same output every time.
    vector<int> current(places.size());
    for (int i = 0; i < (int)current.size(); i++) current[i] = i;
    shuffle(current.begin() + 1, current.end(), generator);

    double currentLength = tourLength(current, places);
    double initialLength = currentLength;
    vector<int> best = current;
    double bestLength = currentLength;

    double temperature = 500.0;
    const double coolingRate = 0.99995;
    uniform_real_distribution<double> random01(0.0, 1.0);
    uniform_int_distribution<int> randomPosition(1, places.size() - 1);
    int iterations = 0;

    while (temperature > 0.01) {
        int left = randomPosition(generator);
        int right = randomPosition(generator);
        if (left > right) swap(left, right);

        vector<int> neighbour = current;
        reverse(neighbour.begin() + left, neighbour.begin() + right + 1);
        double neighbourLength = tourLength(neighbour, places);
        double change = neighbourLength - currentLength;

        // Always accept a shorter tour. Sometimes accept a longer one when hot.
        if (change < 0 || random01(generator) < exp(-change / temperature)) {
            current = neighbour;
            currentLength = neighbourLength;
        }

        if (currentLength < bestLength) {
            best = current;
            bestLength = currentLength;
        }

        temperature *= coolingRate;
        iterations++;
    }

    cout << fixed << setprecision(2);
    cout << "RAJASTHAN TOUR USING SIMULATED ANNEALING\n";
    cout << "Tourist locations: " << places.size() << "\n";
    cout << "Start and end: " << places[0].name << "\n";
    cout << "Initial random tour: " << initialLength << " km\n";
    cout << "Best tour found:    " << bestLength << " km\n";
    cout << "Iterations:         " << iterations << "\n\n";
    cout << "VISIT ORDER\n";
    for (int i = 0; i < (int)best.size(); i++) {
        cout << setw(2) << i + 1 << ". " << places[best[i]].name << "\n";
    }
    cout << setw(2) << best.size() + 1 << ". " << places[best[0]].name
         << " (return)\n";
}
