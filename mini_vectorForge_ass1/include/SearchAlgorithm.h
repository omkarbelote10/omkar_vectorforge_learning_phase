#ifndef SEARCHALGORITHM_H
#define SEARCHALGORITHM_H
#include <vector> 
#include "DistanceMetric.h"
#include "VectorStore.h"
using namespace std;

struct SearchResult
{
    int id;
    double dist;
};


class SearchAlgorithm{
    public:
    virtual vector<SearchResult> search(
        const vector<double>& query,
        const VectorStore& store,
        const DistanceMetric& metric,
        int k
        ) const ; 
};


class BruteForceSearch: public SearchAlgorithm{
    public:
    vector<SearchResult> search(
        const vector<double>& query,
        const VectorStore& store,
        const DistanceMetric& metric,
        int k
    ) const override;
};

#endif