#include "SearchAlgorithm.h"
#include<algorithm>


vector<SearchResult> BruteForceSearch::search(
        const vector<double>& query,
        const VectorStore& store,
        const DistanceMetric& metric,
        int k
) const{
    vector<SearchResult> results;
    if(k <= 0){
        return results;
    }
    if(query.empty()){
        throw invalid_argument("query cant be empty");
    }

    if(static_cast<int>(query.size()) != store.getDimensions()){
        throw invalid_argument("Query dimensions mismatch");
    }

    for(const auto& entry : store.getAll()){
        const Vector& storedVec = entry.second;
        double dist = metric.calculate(query, storedVec.getValues());
        results.push_back({entry.first, dist});
    }

    sort(results.begin(), results.end(), [](const SearchResult& a, const SearchResult& b){
        if(a.dist == b.dist){
            return a.id < b.id;
        }
        return a.dist < b.dist;
    });

    if(static_cast<int>(results.size()) > k){
        results.resize(k);
    }

    return results;

}