#ifndef VECTOR_H
#define VECTOR_H

#include <vector>
#include <stdexcept>
using namespace std;

class Vector{

private:
    int id;
    vector<double> values;

public:
    Vector(int id, const vector<double>& values): id(id), values(values){
        if(values.empty()){
            throw invalid_argument("Vector cannot be empty");
        }
    }

    int getId() const {
        return id;
    }

    const vector<double>& getValues() const{
        return values;
    }
};


#endif