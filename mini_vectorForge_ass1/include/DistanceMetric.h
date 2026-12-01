#ifndef DISTANCEMETRIC_H
#define DISTANCEMETRIC_H
#include <vector>
using namespace std;

class DistanceMetric{
public:
    virtual double calculate(
        const vector<double>& a,
        const vector<double>& b
    ) const = 0;

    virtual ~DistanceMetric() = default;
};

class L2Distance : public DistanceMetric{
public:
    double calculate(
        const vector<double>& a,
        const vector<double>& b
    )const override;
};

class CosineDistance : public DistanceMetric{
public:
    double calculate(
        const vector<double>& a,
        const vector<double>& b
    ) const override;
};

class DotDistance : public DistanceMetric{
public:
    double calculate(const vector<double>& a, const vector<double>& b) const override;
};

#endif