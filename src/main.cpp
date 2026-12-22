#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;

const int HOURS = 168;  // 7 суток по 24 часа

struct Result {
    int co2[HOURS + 1];  // Концентрация в моменты 0...168
    int over;            // Часы с CO2 > 1000 ppm
    int maximum;         // Максимальная концентрация
    int onHours;         // Часы работы вентиляции
};

// Моделирование одного сочетания параметров.
Result simulate(int threshold, int people) {
    Result r = {};
    r.co2[0] = 500;
    r.maximum = 500;
    for (int h = 0; h < HOURS; h++) {
        int hour = h % 24;           // Час суток
        int present = 0;             // Число людей в этот час
        if (hour >= 8 && hour < 20)
            present = people;
        bool on = r.co2[h] >= threshold;
        int loss = on ? 400 : 25;    // Снижение CO2 за час
        if (on)
            r.onHours++;
        r.co2[h + 1] = r.co2[h] + 60 * present - loss;
        if (r.co2[h + 1] < 450)
            r.co2[h + 1] = 450;
        if (r.co2[h + 1] > 1000)
            r.over++;
        if (r.co2[h + 1] > r.maximum)
            r.maximum = r.co2[h + 1];
    }
    return r;
}

int main() {
    int thresholds[] = {800, 1000, 1200};
    int people[] = {1, 3, 5};
    ofstream summary("results/summary.csv");
    ofstream hourly("results/hourly.csv");
    if (!summary || !hourly) {
        cerr << "Cannot open results files. Run from project root.\n";
        return 1;
    }
    summary << "threshold,people,over1000,max_co2,on_hours,energy_kwh\n";
    hourly << "threshold,people,time,co2\n";
    cout << "Threshold  People  Over1000  MaxCO2  OnHours  Energy(kWh)\n";
    cout << fixed << setprecision(2);
    summary << fixed << setprecision(2);
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            Result r = simulate(thresholds[i], people[j]);
            double energy = r.onHours * 0.25;
            cout << setw(9) << thresholds[i] << setw(8) << people[j]
                 << setw(10) << r.over << setw(8) << r.maximum
                 << setw(9) << r.onHours << setw(13) << energy << '\n';
            summary << thresholds[i] << ',' << people[j] << ','
                    << r.over << ',' << r.maximum << ',' << r.onHours
                    << ',' << energy << '\n';
            for (int t = 0; t <= HOURS; t++)
                hourly << thresholds[i] << ',' << people[j] << ','
                       << t << ',' << r.co2[t] << '\n';
        }
    }
    if (!summary || !hourly) {
        cerr << "Output error.\n";
        return 1;
    }
    return 0;
}
