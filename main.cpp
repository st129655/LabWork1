#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>
using namespace std;


double sum(const vector<double>& data) {
    double s = 0;
    for (double v : data) s += v;
    return s;
}

double average(const vector<double>& data) {
    return sum(data) / data.size();
}


vector<double> deviations(const vector<double>& data, double mean) {
    vector<double> dev;
    for (double v : data) dev.push_back(v - mean);
    return dev;
}


vector<double> squares(const vector<double>& dev) {
    vector<double> sq;
    for (double d : dev) sq.push_back(d * d);
    return sq;
}

double sum_squares(const vector<double>& data, double mean) {
    double s = 0;
    for (double v : data) s += (v - mean) * (v - mean);
    return s;
}

double absolute_error(const vector<double>& data, double mean) {
    int n = data.size();
    double ss = sum_squares(data, mean);
    return sqrt(ss / (n * (n - 1)));
}

double relative_error(double device_error, double mean) {
    return (device_error / mean) * 100.0;
}

int main() {
    setlocale(LC_ALL, "ru");
  
    vector<double> f = {
        4.594, 4.591, 4.594, 4.596, 4.596, 4.596, 4.596, 4.596, 4.596, 4.594,
        4.596, 4.596, 4.598, 4.599, 4.600, 4.612, 4.618, 4.618, 4.618, 4.620,
        4.615, 4.616, 4.618, 4.622, 4.622, 4.624, 4.624, 4.626, 4.622, 4.620,
        4.622, 4.622, 4.620, 4.618, 4.620, 4.616, 4.616, 4.616, 4.618, 4.618,
        4.614, 4.614, 4.618, 4.618, 4.620, 4.620, 4.622, 4.622, 4.622, 4.636
    };

    int n = f.size();
    cout << "\n КОЛИЧЕСТВО ИЗМЕРЕНИЙ: " << n << "\n\n";


    double s = sum(f);
    cout << "1. Сумма измерений: sum_f = " << fixed << setprecision(4) << s << " кГц\n";


    double f_mean = average(f);
    cout << "2. Среднее арифметическое: f = " << setprecision(4) << f_mean << " кГц\n";

    vector<double> dev = deviations(f, f_mean);
    vector<double> sq = squares(dev);

    cout << "\n3. Таблица отклонений и квадратов:\n";
    cout << "--------------------------------------------------\n";
    cout << "  №  |   fi, кГц   |   di, кГц    |     di²\n";
    cout << "--------------------------------------------------\n";

    for (int i = 0; i < n; i++) {
        cout << setw(3) << i + 1 << "  |   "
            << setprecision(4) << f[i] << "     |   "
            << setprecision(4) << dev[i] << "      |   "
            << setprecision(4) << sq[i] << endl;
    }
    cout << "--------------------------------------------------\n";


    double abs_err = absolute_error(f, f_mean);
    cout << "3. Абсолютная погрешность: f = ±" << setprecision(6) << abs_err << " кГц\n";

    double device_err = 0.001;
    cout << "4. Приборная погрешность: f_приб = " << setprecision(4) << device_err << " кГц\n";

    double rel_err = relative_error(device_err, f_mean);
    cout << "5. Относительная погрешность: b = " << setprecision(4) << rel_err << "%\n";

    cout << "\n ОКОНЧАТЕЛЬНЫЙ РЕЗУЛЬТАТ:\n";
    cout << "f = " << f_mean << " ± " << device_err << " кГц\n";


    return 0;
}