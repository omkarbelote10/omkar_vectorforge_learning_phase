#include<fstream>
#include<vector>

#ifndef OPERATIONLOGGER_H
#define OPERATIONLOGGER_H
using namespace std;


class OperationLogger{
    ofstream file;
    int sequenceNo;
    string filename;

public:
    OperationLogger(const string& filename);

    void logInsert(int id, const vector<double>& values);
    void logDelete(int id);
    vector<string> readAll() const;
};
#endif