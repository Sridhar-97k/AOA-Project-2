#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int neighborhoodCount, facilityCount, budget;
    if (!(std::cin >> neighborhoodCount >> facilityCount >> budget)) return 1;

    std::vector<std::vector<int>> coverage(facilityCount);
    for (int facility = 0; facility < facilityCount; ++facility) {
        int coveredCount;
        std::cin >> coveredCount;
        coverage[facility].resize(coveredCount);
        for (int& neighborhood : coverage[facility]) {
            std::cin >> neighborhood;
            --neighborhood; // Input neighborhood numbers are 1-based.
        }
    }

    std::vector<bool> covered(neighborhoodCount, false);
    std::vector<bool> selected(facilityCount, false);
    std::vector<int> selectedFacilities;

    while (static_cast<int>(selectedFacilities.size()) < budget) {
        int bestFacility = -1;
        int bestNewCoverage = 0;

        for (int facility = 0; facility < facilityCount; ++facility) {
            if (selected[facility]) continue;

            int newCoverage = 0;
            for (int neighborhood : coverage[facility]) {
                if (neighborhood >= 0 && neighborhood < neighborhoodCount && !covered[neighborhood]) {
                    ++newCoverage;
                }
            }
            if (newCoverage > bestNewCoverage) {
                bestNewCoverage = newCoverage;
                bestFacility = facility;
            }
        }

        if (bestFacility == -1) break;

        selected[bestFacility] = true;
        selectedFacilities.push_back(bestFacility);
        for (int neighborhood : coverage[bestFacility]) {
            if (neighborhood >= 0 && neighborhood < neighborhoodCount) {
                covered[neighborhood] = true;
            }
        }
    }

    int coveredCount = 0;
    for (bool isCovered : covered) {
        if (isCovered) ++coveredCount;
    }

    std::cout << "Selected facilities: ";
    for (int facility : selectedFacilities) std::cout << facility + 1 << ' ';
    std::cout << '\n';
    std::cout << "Covered neighborhoods: " << coveredCount << '/' << neighborhoodCount << '\n';
    std::cout << "All neighborhoods covered: " << (coveredCount == neighborhoodCount ? "yes" : "no") << '\n';
}
