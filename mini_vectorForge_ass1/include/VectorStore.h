#ifndef VECTORSTORE_H
#define VECTORSTORE_H

#include<unordered_map>
#include "Vector.h"

class VectorStore{
private:
    int dimensions;
    unordered_map<int, Vector> vectors;

public:
    VectorStore(int dimensions);

    void insert(int id, const vector<double>& values);
    bool erase(int id);
    const Vector* find(int id) const;

    int size()const;

    const unordered_map<int, Vector>& getAll() const;

    int getDimensions()const;

};


#endif