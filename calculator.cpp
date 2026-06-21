#include <iostream>
#include <iomanip>
#include <limits>
#include <cmath>
#include <cctype>
#include <algorithm>
#include <unordered_map>
#include <sstream>

using namespace std;

constexpr double EPS = 1e-12;

void show_menu() {
    cout << "------------------------------" << endl;
    cout << "    Simple Calculator v1.1" << endl;
    cout << "------------------------------" << endl;
    cout << "Options:" << endl;
    cout << "  +      Addition" << endl;
    cout << "  -      Subtraction" << endl;
    cout << "  *      Multiplication" << endl;
    cout << "  /      Division" << endl;
    cout << "  %      Remainder (modulus)" << endl;
    cout << "  ^      Power" << endl;
    cout << "  sqrt   Square root" << endl;
    cout << "  abs    Absolute value" << endl;
    cout << "  p      Percentage" << endl;
    cout << "  log    Log base 10" << endl;
    cout << "  ln     Natural log" << endl;
    cout << "  l      Length converter" << endl;
    cout << "  w      Weight converter" << endl;
    cout << "  c      Temperature converter" << endl;
    cout << "  t      Time converter" << endl;
    cout << "  a      Area converter" << endl;
    cout << "  v      Volume converter" << endl;
    cout << "  s      Speed converter" << endl;
    cout << "  m      Show this menu" << endl;
    cout << "  e      Exit" << endl;
    cout << endl;
}

void clear_input() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

string to_lower_str(string s) {
    transform(s.begin(), s.end(), s.begin(),
              [](unsigned char c) { return tolower(c); });
    return s;
}

string format_number(double value) {
    ostringstream oss;
    oss << fixed << setprecision(12) << value;
    string text = oss.str();
    if (text.find('.') != string::npos) {
        while (!text.empty() && text.back() == '0') {
            text.pop_back();
        }
        if (!text.empty() && text.back() == '.') {
            text.pop_back();
        }
    }
    if (text == "-0") {
        text = "0";
    }
    return text;
}

bool map_contains(const unordered_map<string, double> &units, const string &unit) {
    return units.find(unit) != units.end();
}

static const unordered_map<string, double> length_units = {
    {"m", 1.0}, {"km", 1000.0}, {"cm", 0.01}, {"mm", 0.001},
    {"in", 0.0254}, {"ft", 0.3048}, {"yd", 0.9144}, {"mi", 1609.344}
};

static const unordered_map<string, double> weight_units = {
    {"kg", 1.0}, {"g", 0.001}, {"mg", 1e-6}, {"lb", 0.45359237}, {"oz", 0.028349523125}
};

static const unordered_map<string, double> time_units = {
    {"s", 1.0}, {"min", 60.0}, {"hr", 3600.0}, {"day", 86400.0}
};

static const unordered_map<string, double> area_units = {
    {"m2", 1.0}, {"ft2", 0.09290304}, {"ac", 4046.8564224}
};

static const unordered_map<string, double> volume_units = {
    {"l", 0.001}, {"ml", 1e-6}, {"gal", 0.003785411784}
};

static const unordered_map<string, double> speed_units = {
    {"m/s", 1.0}, {"km/h", 1000.0 / 3600.0}, {"mph", 1609.344 / 3600.0}
};

void unit_converter(const string &title, const string &supported,
                    const unordered_map<string, double> &units,
                    const string &sampleFrom, const string &sampleTo) {
    cout << title << " - supported units: " << supported << endl;
    cout << "Enter value: ";
    double v;
    if (!(cin >> v)) { clear_input(); cout << "Invalid number." << endl; return; }
    cout << "From unit (e.g. " << sampleFrom << "): ";
    string from; cin >> from; from = to_lower_str(from);
    cout << "To unit (e.g. " << sampleTo << "): ";
    string to; cin >> to; to = to_lower_str(to);

    if (!map_contains(units, from)) {
        cout << "Unknown unit '" << from << "'." << endl;
        return;
    }
    if (!map_contains(units, to)) {
        cout << "Unknown unit '" << to << "'." << endl;
        return;
    }

    double out = v * units.at(from) / units.at(to);
    cout << format_number(v) << " " << from << " = " << format_number(out) << " " << to << endl;
}

void length_converter() {
    unit_converter("Length Converter", "m, km, cm, mm, in, ft, yd, mi",
                   length_units, "m", "km");
}

void weight_converter() {
    unit_converter("Weight Converter", "kg, g, mg, lb, oz",
                   weight_units, "kg", "lb");
}

void time_converter() {
    unit_converter("Time Converter", "s, min, hr, day",
                   time_units, "s", "hr");
}

void area_converter() {
    unit_converter("Area Converter", "m2, ft2, ac",
                   area_units, "m2", "ac");
}

void volume_converter() {
    unit_converter("Volume Converter", "L, mL, gal",
                   volume_units, "L", "gal");
}

void speed_converter() {
    unit_converter("Speed Converter", "km/h, mph, m/s",
                   speed_units, "km/h", "m/s");
}

bool read_number(const string &prompt, double &out) {
    cout << prompt;
    if (!(cin >> out)) {
        clear_input();
        return false;
    }
    return true;
}

void print_unary(const string &name, double value, double result) {
    cout << name << "(" << format_number(value) << ") = " << format_number(result) << endl;
}

bool is_zero(double x) {
    return fabs(x) < EPS;
}

void temperature_converter() {
    cout << "Temperature Converter - supported units: C, F, K" << endl;
    cout << "Enter value: ";
    double v;
    if (!(cin >> v)) { clear_input(); cout << "Invalid number." << endl; return; }
    cout << "From unit (C, F, K): ";
    string from; cin >> from; from = to_lower_str(from);
    cout << "To unit (C, F, K): ";
    string to; cin >> to; to = to_lower_str(to);

    auto to_kelvin = [&](const string &unit, double value) -> double {
        if (unit == "c") return value + 273.15;
        if (unit == "f") return (value - 32.0) * 5.0 / 9.0 + 273.15;
        if (unit == "k") return value;
        return NAN;
    };

    auto from_kelvin = [&](const string &unit, double value) -> double {
        if (unit == "c") return value - 273.15;
        if (unit == "f") return (value - 273.15) * 9.0 / 5.0 + 32.0;
        if (unit == "k") return value;
        return NAN;
    };

    double kelvin = to_kelvin(from, v);
    if (isnan(kelvin)) {
        cout << "Unknown unit '" << from << "'." << endl;
        return;
    }
    if (isnan(from_kelvin(to, 0.0))) {
        cout << "Unknown unit '" << to << "'." << endl;
        return;
    }

    double out = from_kelvin(to, kelvin);
    cout << format_number(v) << " " << from << " = " << format_number(out) << " " << to << endl;
}

int main() {
    string choice;
    show_menu();

    while (true) {
        cout << "Enter your choice (+ - * / % ^ sqrt abs p log ln l w c t a v s m e): ";
        if (!(cin >> choice)) {
            clear_input();
            cout << "Invalid input. Please enter an operator." << endl;
            continue;
        }

        choice = to_lower_str(choice);

        if (choice == "e") {
            cout << "Exiting the calculator. Goodbye!" << endl;
            break;
        }

        if (choice == "m") {
            show_menu();
            continue;
        }

        if (choice == "l") {
            length_converter();
            cout << endl;
            continue;
        }

        if (choice == "w") {
            weight_converter();
            cout << endl;
            continue;
        }

        if (choice == "c") {
            temperature_converter();
            cout << endl;
            continue;
        }

        if (choice == "t") {
            time_converter();
            cout << endl;
            continue;
        }

        if (choice == "a") {
            area_converter();
            cout << endl;
            continue;
        }

        if (choice == "v") {
            volume_converter();
            cout << endl;
            continue;
        }

        if (choice == "s") {
            speed_converter();
            cout << endl;
            continue;
        }

        if (choice == "sqrt") {
            double value;
            if (!read_number("Enter value: ", value)) {
                cout << "Invalid number. Start over." << endl;
            } else if (value < 0.0) {
                cout << "Error: Square root of negative number is undefined." << endl;
            } else {
                print_unary("sqrt", value, sqrt(value));
            }
            cout << endl;
            continue;
        }

        if (choice == "abs") {
            double value;
            if (!read_number("Enter value: ", value)) {
                cout << "Invalid number. Start over." << endl;
            } else {
                print_unary("abs", value, fabs(value));
            }
            cout << endl;
            continue;
        }

        if (choice == "log") {
            double value;
            if (!read_number("Enter value: ", value)) {
                cout << "Invalid number. Start over." << endl;
            } else if (value <= 0.0) {
                cout << "Error: Logarithm defined only for positive values." << endl;
            } else {
                print_unary("log10", value, log10(value));
            }
            cout << endl;
            continue;
        }

        if (choice == "ln") {
            double value;
            if (!read_number("Enter value: ", value)) {
                cout << "Invalid number. Start over." << endl;
            } else if (value <= 0.0) {
                cout << "Error: Natural log defined only for positive values." << endl;
            } else {
                print_unary("ln", value, log(value));
            }
            cout << endl;
            continue;
        }

        if (choice == "p") {
            double percent;
            double value;
            if (!read_number("Enter percentage: ", percent) || !read_number("Enter value: ", value)) {
                cout << "Invalid number. Start over." << endl;
            } else {
                double result = value * percent / 100.0;
                cout << format_number(percent) << "% of " << format_number(value) << " = " << format_number(result) << endl;
            }
            cout << endl;
            continue;
        }

        if (choice == "+" || choice == "-" || choice == "*" || choice == "/" || choice == "%" || choice == "^") {
            double a;
            double b;
            if (!read_number("Enter first number: ", a) || !read_number("Enter second number: ", b)) {
                cout << "Invalid number. Start over." << endl;
                cout << endl;
                continue;
            }

            if (choice == "+") {
                cout << format_number(a) << " + " << format_number(b) << " = " << format_number(a + b) << endl;
            } else if (choice == "-") {
                cout << format_number(a) << " - " << format_number(b) << " = " << format_number(a - b) << endl;
            } else if (choice == "*") {
                cout << format_number(a) << " * " << format_number(b) << " = " << format_number(a * b) << endl;
            } else if (choice == "/") {
                if (is_zero(b)) {
                    cout << "Error: Division by zero is undefined." << endl;
                } else {
                    cout << format_number(a) << " / " << format_number(b) << " = " << format_number(a / b) << endl;
                }
            } else if (choice == "%") {
                if (is_zero(b)) {
                    cout << "Error: Modulus by zero is undefined." << endl;
                } else {
                    cout << "remainder of " << format_number(a) << " % " << format_number(b) << " = " << format_number(fmod(a, b)) << endl;
                }
            } else if (choice == "^") {
                cout << format_number(a) << " ^ " << format_number(b) << " = " << format_number(pow(a, b)) << endl;
            }

            cout << endl;
            continue;
        }

        cout << "Unknown option '" << choice << "'. Try again." << endl;
        cout << endl;
    }

    return 0;
}
