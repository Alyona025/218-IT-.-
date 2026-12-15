#include <iostream>
#include <iomanip>
using namespace std;

int main() {
    int revenue = 0;
    int tickets = 0;
    int junior = 0;
    int standard = 0;

    int action = -1;

    while (action != 0) {
        cout << "1 - Sell one ticket\n";
        cout << "2 - Sell group tickets\n";
        cout << "3 - Show statistics\n";
        cout << "0 - Close shift\n";

        if (!(cin >> action)) {
            cout << "INPUT_ERROR\n";
            return 0;
        }

        if (action == 0 || action == 3) {
            double avg = 0.0;
            if (tickets > 0) {
                double rev = revenue;
                avg = rev / tickets;
            }
            cout << "TICKETS=" << tickets << "\n";
            cout << "JUNIOR=" << junior << "\n";
            cout << "STANDARD=" << standard << "\n";
            cout << "REVENUE=" << revenue << "\n";
            cout << "AVG=" << fixed << setprecision(2) << avg << "\n";
        } else if (action == 1 || action == 2) {
            int groupSize = 1;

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

            int groupTotal = 0;
            for (int i = 1; i <= groupSize; i++) {
                cout << "Guest " << i << "\n";

                int age;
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

                int choice;
                do {
                    cout << "Chose tariff:\n";
                    cout << "1 - Quest (500)\n";
                    cout << "2 - Arena (700)\n";
                    cout << "3 - Horror (900)\n";
                    if (!(cin >> choice)) {
                        cout << "INPUT_ERROR\n";
                        return 0;
                    }
                    if (choice < 1 || choice > 3) {
                        cout << "MENU_ERROR\n";
                    }
                } while (choice < 1 || choice > 3);

                int price = 0;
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
                }

                if (age >= 7 && age <= 12) {
                    price = price - 100;
                    junior = junior + 1;
                } else {
                    standard = standard + 1;
                }

                tickets = tickets + 1;
                revenue = revenue + price;
                groupTotal = groupTotal + price;

                cout << "TOTAL=" << price << "\n";
            }

            cout << "GROUP_TOTAL=" << groupTotal << "\n";
        } else {
            cout << "MENU_ERROR\n";
        }
    }

    return 0;
}
