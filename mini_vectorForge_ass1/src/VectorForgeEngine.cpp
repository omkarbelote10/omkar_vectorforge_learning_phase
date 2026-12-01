#include "VectorForgeEngine.h"
#include "SearchAlgorithm.h"
#include<sstream>
using namespace std;

VectorForgeEngine::VectorForgeEngine(int dimensions, const string& metricName , const string& filename): store(dimensions), logger(filename){
    setMetric(metricName);
}

void VectorForgeEngine::setMetric(const string& metricName){
    if(metricName == "L2"){
        metric.reset(new L2Distance());
    }else if(metricName == "cosine"){
        metric.reset(new CosineDistance());
    }else if(metricName == "dot"){
        metric.reset(new DotDistance());
    }else{
        throw invalid_argument("Invalid metric name:" + metricName);
    }
}

void VectorForgeEngine::insert(int id, const vector<double>& values){
    if(values.empty()){
        throw invalid_argument("values cant be empty");
    }
    if(store.getDimensions() != static_cast<int>(values.size())){
        throw invalid_argument("Vector dimesnions mismatch");
    }

    // insert log first
    logger.logInsert(id, values);
    //update store
    store.insert(id, values);
}

bool VectorForgeEngine::erase(int id){
    logger.logDelete(id);
    return store.erase(id);
}

vector<SearchResult> VectorForgeEngine::search(const vector<double>& query, int k)const{
    return searchAlgo.search(query, store, *metric, k);
}

void VectorForgeEngine::recover(){
    vector<string> allLogs = logger.readAll();
    for(size_t i = 0; i < allLogs.size(); i++){
        string line = allLogs[i];
        istringstream parser(line);
        int seq;
        string operation;
        int id;

        parser >> seq >> operation >> id;

        if(operation == "INSERT"){
            vector<double> values;
            double value;
            while(parser >> value){
                values.push_back(value);
            }
            store.insert(id, values);
        }else if(operation == "DELETE"){
            store.erase(id);
        }
    }

}

int VectorForgeEngine::size()const{
    return store.size();
}

int VectorForgeEngine::getDimensions()const{
    return store.getDimensions();
} 