#ifndef DYHOTOMIA_CLASS_H
#define DYHOTOMIA_CLASS_H

#include <functional>

class Dyhotomia_class {
public:
    Dyhotomia_class(void);
    ~Dyhotomia_class(void);
    void setVolumes(double vol_a, double vol_b);
    void setTolerance(double vol_eps);
    
    double calcRoot(const std::function<double(double)>& f);
    double calcRootNewton(const std::function<double(double)>& f, const std::function<double(double)>& df);
    void run();

private:
    double a, b, eps;
    int iterBisection, iterNewton;
};

#endif