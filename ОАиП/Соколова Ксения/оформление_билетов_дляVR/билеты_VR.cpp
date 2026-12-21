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
    int revenue = 0;
    int tickets = 0;
    int junior = 0;
    int standard = 0;

    while (true) {
        /*cout << "1- Sell one ticket\n";
        cout << "2- Sell group tickets\n";
        cout << "3- Show statistics\n";
        cout << "0- Close shift\n";*/

        if (!(cin >> action)) {
            cout << "INPUT_ERROR\n";
            return 0;
        }

        if (action == 0 || action == 3) {
            double avg = (tickets == 0) ? 0.0 : static_cast<double>(revenue) / tickets;
            cout << "TICKETS=" << tickets << "\n";
            cout << "JUNIOR=" << junior << "\n";
            cout << "STANDARD=" << standard << "\n";
            cout << "REVENUE=" << revenue << "\n";
            cout << "AVG=" << fixed << setprecision(2) << avg << "\n";

            if (action == 0) {
                break;
            }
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
                /*cout << "Choose tariff:\n";
                cout << "1 - Quest (500 rub)\n";
                cout << "2 - Arena (700 rub)\n";
                cout << "3 - Horror (900 rub)\n";*/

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
                junior++;
            } else {
                standard++;
            }

            cout << "TOTAL=" << price << "\n";
            tickets++;
            groupTotal += price;
        }

        revenue += groupTotal;
        cout << "GROUP_TOTAL=" << groupTotal << "\n";
    }

    return 0;
}
