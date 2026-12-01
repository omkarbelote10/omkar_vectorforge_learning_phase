#include <iostream>
#include "Vector.h"
#include "VectorStore.h"
#include "DistanceMetric.h"
#include "SearchAlgorithm.h"

using namespace std;

int main(){
    VectorStore store(2);

    store.insert(10, {1, 2});
    store.insert(20, {3, 4});
    store.insert(30, {8, 8});
    store.insert(40, {1, 1});

    vector<double> query = {1, 1};

    L2Distance metric;
    BruteForceSearch SearchAlgo;

    vector<SearchResult> results =  SearchAlgo.search(query, store, metric, 2);

    for(const SearchResult result : results){
        cout << "id: " << result.id << '\n' <<  "Dist: " << result.dist << endl;
    }
    return 0;
}