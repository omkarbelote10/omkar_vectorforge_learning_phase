#include "OperationLogger.h"
using namespace std;

#include<stdexcept>
#include<sstream>

OperationLogger::OperationLogger(const string& filename): file(filename), filename(filename), sequenceNo(0){
    if(!file){
        throw runtime_error("could not open log file");
    }
    ifstream input(this->filename);
    string line;
    int seq;
    while(getline(input, line)){
        istringstream parser(line);
        parser >> seq;
        if(seq > this->sequenceNo){
            this->sequenceNo = seq;
        }
    }
}

void OperationLogger::logInsert(int id, const vector<double>& values){
    file << id << " INSERT ";

    for(size_t i = 0; i < values.size(); i++){
        file << values[i] << " ";
    }

    file << endl;

    if(!file){
        throw runtime_error("Failed to write insert log");
    }
}

void OperationLogger::logDelete(int id){
    file << id << " DELETE " << endl;

    if(!file){
        throw runtime_error("Failed to to write delete log");
    }
}

vector<string> OperationLogger::readAll()const{
    ifstream input(filename);
    vector<string> allLogs;
    string line;
    while(getline(input, line)){
        allLogs.push_back(line);
    }

    return allLogs;
}