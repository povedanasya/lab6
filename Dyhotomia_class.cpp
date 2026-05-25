#include "Dyhotomia_class.h"
#include <cmath>
#include <iostream>

using namespace std;

Dyhotomia_class::Dyhotomia_class(void) {
    a = 1.0;
    b = 2.0;
    eps = 1e-6;
    iterBisection = 0;
    iterNewton = 0;
}

Dyhotomia_class::~Dyhotomia_class(void) {}

void Dyhotomia_class::setVolumes(double vol_a, double vol_b) {
    a = vol_a;
    b = vol_b;
}

void Dyhotomia_class::setTolerance(double vol_eps) {
    eps = vol_eps;
}

double Dyhotomia_class::calcRoot(const std::function<double(double)>& f) {
    double local_a = this->a;
    double local_b = this->b;

    if (f(local_a) * f(local_b) > 0)
        return NAN;

    iterBisection = 0;
    double c;
    do {
        c = (local_a + local_b) / 2.0;
        if (f(local_a) * f(c) > 0)
            local_a = c;
        else
            local_b = c;
        iterBisection++;
    } while ((local_b - local_a) > eps);

    return (local_a + local_b) / 2.0;
}

double Dyhotomia_class::calcRootNewton(const std::function<double(double)>& f, const std::function<double(double)>& df) {
    if (f(a) * f(b) > 0)
        return NAN;

    iterNewton = 0;
    double x = 2.0; 

    while (fabs(f(x)) > eps) {
        double d = df(x);
        if (fabs(d) < 1e-12) return NAN; 
        iterNewton++;
    }

    return x;
}

void Dyhotomia_class::run() {
    setVolumes(1.0, 2.0);
    setTolerance(1e-6);

    auto f = [](double x) -> double {
        if (x == 0) return NAN;
        return cos(2.0 / x) - 2.0 * sin(1.0 / x) + 1.0 / x;
    };

    auto df = [this, f](double x) -> double {
        return (f(x + eps) - f(x)) / eps;
    };

    cout << "Function: f(x) = cos(2/x) - 2*sin(1/x) + 1/x" << endl;
    cout << "Interval: [" << a << "; " << b << "]" << endl;
    cout << "Tolerance: " << eps << endl << endl;

    double rootBis    = calcRoot(f);
    double rootNewton = calcRootNewton(f, df);

    if (!isnan(rootBis))
        cout << "Bisection method: x = " << rootBis << "  (iterations: " << iterBisection << ")" << endl;
    else
        cout << "Bisection method: no root found on interval" << endl;

    if (!isnan(rootNewton))
        cout << "Newton's method:  x = " << rootNewton << "  (iterations: " << iterNewton << ")" << endl;
    else
        cout << "Newton's method: no root found on interval" << endl;
}