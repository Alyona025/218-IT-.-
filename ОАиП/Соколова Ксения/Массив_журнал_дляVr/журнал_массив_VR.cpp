#include <iostream>
#include <iomanip>

using namespace std;

int main() {
    int age;
    int price;
    int choice;
    int action;
    int groupSize;
    int groupTotal;

    const int CAPACITY = 10;
    int ages[CAPACITY]{};
    int tariffs[CAPACITY]{};
    int prices[CAPACITY]{};
    int tickets = 0;

    while (true) {
        if (!(cin >> action)) {
            cout << "INPUT_ERROR\n";
            return 0;
        }

        if (action == 0 || action == 3) {
            if (tickets == 0) {
                cout << "TICKETS=0\n";
                cout << "JUNIOR=0\n";
                cout << "STANDARD=0\n";
                cout << "REVENUE=0\n";
                cout << "AVG=0.00\n";
                cout << "MIN=EMPTY\n";
                cout << "MAX=EMPTY\n";
            } else {
                int revenue = 0;
                int junior = 0;
                int standard = 0;
                int minPrice = prices[0];
                int maxPrice = prices[0];

                for (int i = 0; i < tickets; i++) {
                    revenue += prices[i];
                    if (ages[i] <= 12) {
                        junior++;
                    } else {
                        standard++;
                    }
                    if (prices[i] < minPrice) {
                        minPrice = prices[i];
                    }
                    if (prices[i] > maxPrice) {
                        maxPrice = prices[i];
                    }
                }

                double avg = static_cast<double>(revenue) / tickets;
                cout << "TICKETS=" << tickets << "\n";
                cout << "JUNIOR=" << junior << "\n";
                cout << "STANDARD=" << standard << "\n";
                cout << "REVENUE=" << revenue << "\n";
                cout << "AVG=" << fixed << setprecision(2) << avg << "\n";
                cout << "MIN=" << minPrice << "\n";
                cout << "MAX=" << maxPrice << "\n";
            }

            if (action == 0) {
                break;
            }
            continue;
        }

        if (action == 4) {
            if (tickets == 0) {
                cout << "HISTORY_EMPTY\n";
            } else {
                for (int i = 0; i < tickets; i++) {
                    cout << (i + 1) << " AGE=" << ages[i]
                         << " TARIFF=" << tariffs[i]
                         << " PRICE=" << prices[i] << "\n";
                }
            }
            continue;
        }

        if (action == 5) {
            int targetTariff;
            do {
                if (!(cin >> targetTariff)) {
                    cout << "INPUT_ERROR\n";
                    return 0;
                }
                if (targetTariff < 1 || targetTariff > 3) {
                    cout << "MENU_ERROR\n";
                }
            } while (targetTariff < 1 || targetTariff > 3);

            int found = 0;
            int tariffRevenue = 0;
            for (int i = 0; i < tickets; i++) {
                if (tariffs[i] == targetTariff) {
                    cout << (i + 1) << " AGE=" << ages[i]
                         << " TARIFF=" << tariffs[i]
                         << " PRICE=" << prices[i] << "\n";
                    found++;
                    tariffRevenue += prices[i];
                }
            }

            cout << "FOUND=" << found << "\n";
            cout << "TARIFF_REVENUE=" << tariffRevenue << "\n";
            continue;
        }

        if (action != 1 && action != 2) {
            cout << "MENU_ERROR\n";
            continue;
        }

        groupSize = 1;
        if (action == 2) {
            do {
                cout << "Group size: ";
                if (!(cin >> groupSize)) {
                    cout << "INPUT_ERROR\n";
                    return 0;
                }
                if (groupSize < 1 || groupSize > 10) {
                    cout << "GROUP_ERROR\n";
                }
            } while (groupSize < 1 || groupSize > 10);
        }

        if (groupSize > CAPACITY - tickets) {
            cout << "CAPACITY_ERROR\n";
            continue;
        }

        groupTotal = 0;
        for (int i = 1; i <= groupSize; i++) {
            cout << "Guest " << i << "\n";
            do {
                cout << "Age: ";
                if (!(cin >> age)) {
                    cout << "INPUT_ERROR\n";
                    return 0;
                }
                if (age < 7 || age > 120) {
                    cout << "AGE_ERROR\n";
                }
            } while (age < 7 || age > 120);

            do {
                if (!(cin >> choice)) {
                    cout << "INPUT_ERROR\n";
                    return 0;
                }

                switch (choice) {
                    case 1:
                        price = 500;
                        break;
                    case 2:
                        price = 700;
                        break;
                    case 3:
                        price = 900;
                        break;
                    default:
                        cout << "MENU_ERROR\n";
                        price = 0;
                        break;
                }
            } while (choice < 1 || choice > 3);

            if (age <= 12) {
                price -= 100;
            }

            cout << "TOTAL=" << price << "\n";

            ages[tickets] = age;
            tariffs[tickets] = choice;
            prices[tickets] = price;
            tickets++;

            groupTotal += price;
        }

        cout << "GROUP_TOTAL=" << groupTotal << "\n";
    }

    return 0;
}
