#include <iostream>
#include <fstream>
#include <map>
#include <vector>
#include <string>
#include <cmath>
#include "json.hpp"
using namespace std;
using json = nlohmann::json;

int convertToBase10(const string& val, int base) {
    int result = 0;
    for (char c : val) {
        result = result * base + (c - '0');
    }
    return result;
}

double lagrangeInterpolation(const vector<pair<int, int>>& points) {
    double c = 0;
    int n = points.size();
    for (int i = 0; i < n; i++) {
        double xi = points[i].first;
        double yi = points[i].second;
        double term = yi;
        for (int j = 0; j < n; j++) {
            if (i != j) {
                double xj = points[j].first;
                term *= (0 - xj) / (xi - xj);
            }
        }
        c += term;
    }
    return round(c);
}

int main() {
    ifstream file("input.json");
    if (!file.is_open()) {
        cerr << "Could not open input.json" << endl;
        return 1;
    }

    json j;
    file >> j;

    int k = j["keys"]["k"];
    map<int, pair<int, string>> rawPoints;

    for (auto& element : j.items()) {
        if (element.key() == "keys") continue;
        int x = stoi(element.key());
        int base = stoi(element.value()["base"].get<string>());
        string val = element.value()["value"];
        rawPoints[x] = {base, val};
    }

    vector<pair<int, int>> points;
    int count = 0;

    for (auto it = rawPoints.begin(); it != rawPoints.end(); ++it) {
        int x = it->first;
        int base = it->second.first;
        string val = it->second.second;
        int y = convertToBase10(val, base);
        points.push_back({x, y});
        count++;
        if (count >= k) break;
    }

    double c = lagrangeInterpolation(points);
    cout << c << endl;
    return 0;
}
