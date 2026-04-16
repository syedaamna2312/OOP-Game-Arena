#include "Utils.h"

// ================= INPUT VALIDATION =================
template <typename T>
T getValidInput(string prompt, T minVal, T maxVal) {
    T value;

    while (true) {
        cout << prompt;
        cin >> value;

        if (cin.fail() || value < minVal || value > maxVal) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Enter between "
                 << minVal << " and " << maxVal << ".\n";
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
    }
}

// IMPORTANT: force template instantiation (fix linker issue)
template int getValidInput<int>(string, int, int);

// ================= SLEEP FUNCTION =================
void sleep_ms(int ms) {
    this_thread::sleep_for(chrono::milliseconds(ms));
}