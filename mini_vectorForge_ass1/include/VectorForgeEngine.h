#ifndef VECTORFORGEENGINE_H
#define VECTORFORGEENGINE_H
#include "VectorStore.h"
#include "OperationLogger.h"
#include "SearchAlgorithm.h"
#include "DistanceMetric.h"
#include "memory"

class VectorForgeEngine{
    VectorStore store;
    OperationLogger logger;
    unique_ptr<DistanceMetric> metric;
    BruteForceSearch searchAlgo;


    void setMetric(const string& metricName);

public:
    VectorForgeEngine(int dimensions,  const string& metricName, const string& filename);

    void insert(int id, const vector<double>& values);
    bool erase(int id);
    vector<SearchResult> search(const vector<double>& query, int k)const;

    void recover();
    int size()const;
    int getDimensions()const; 

};
#endif