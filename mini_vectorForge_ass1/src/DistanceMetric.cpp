#include "DistanceMetric.h"
#include<stdexcept>
#include<math.h>

double L2Distance::calculate(const vector<double>& a, const vector<double>& b) const{
    if(a.size() != b.size()){
        throw invalid_argument("vector dimensions didnt match");
    }
    double sum = 0.0;

    for(size_t i = 0 ; i < a.size(); i++){
        sum += (a[i] - b[i]) * (a[i] - b[i]);
    }
    return sqrt(sum);
}

double CosineDistance::calculate(const vector<double>& a, const vector<double>& b) const {
    if(a.size() != b.size()){
        throw invalid_argument("vector dimenstions didnt match");
    }

    double dot_product = 0.0;

    for(size_t i = 0; i < a.size(); i++){
        dot_product += a[i] * b[i];
    }

    double abs_a = 0.0; 
    double abs_b = 0.0;

    for(size_t i = 0; i < a.size(); i++){
        abs_a += a[i] * a[i];
        abs_b += b[i] * b[i];
    }

    abs_a = sqrt(abs_a);
    abs_b = sqrt(abs_b);

    if(abs_a == 0 || abs_b == 0){
        throw invalid_argument("Consine distnce cant be calculated for zero vector");
    }

    double cosine_similarity = dot_product / (abs_a * abs_b);

    return 1.0 - cosine_similarity;
}

double DotDistance::calculate(const vector<double>& a, const vector<double>& b) const{
    if(a.size() != b.size()){
        throw invalid_argument("Dimensions didnt match");
    }
    double dot_product = 0.0;
    for(size_t i = 0; i < a.size(); i++){
        dot_product += a[i] * b[i];
    }

    return - dot_product;
}