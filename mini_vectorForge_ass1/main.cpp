#include <iostream>
#include "SearchAlgorithm.h"
#include "VectorForgeEngine.h"
#include "sstream"

using namespace std;

int main(int argc, char* argv[]){

    int dimensions = 3;
    string metricName = "L2";
    string filename = "vectors.log";

    if(argc >= 2){
        dimensions = stoi(argv[1]);
    }
    if(argc >= 3){
        metricName = argv[2];
    }
    if(argc >= 4){
        filename = argv[3];
    }

    VectorForgeEngine engine(dimensions, metricName, filename);

    string line;
    while(true){
        cout << "Enter command: ";
        getline(cin, line);

        istringstream parser(line);

        string command;
        parser >> command;
        if(command == "INSERT"){
            int id;
            vector<double> values;
            double value;

            parser >> id;
            while(parser >> value){
                values.push_back(value);
            }

            engine.insert(id, values);
            cout << "Inserted Successfully" << endl;

        }else if(command == "DELETE"){
            int id;
            parser >> id;
            bool isDeleted = engine.erase(id);
            cout << "Is Deleted: " << isDeleted << endl;
        }else if(command == "SEARCH"){
            int k;
            vector<double> query;
            double value;

            parser >> k;

            while(parser >> value){
                query.push_back(value);
            }

            vector<SearchResult> results = engine.search(query, k);

            if(results.empty()){
                cout << "No results found" << endl;
                continue;
            }

            cout << "Search Results: " << endl;
            for(const auto& result : results){
                cout << "Id: " << result.id << "  " << "Distance: " << result.dist << endl;
            }

        }else if(command == "RECOVER"){
            engine.recover();
            cout << "Recovery Successful" << endl;
            cout << "stored vectors: " << engine.size() << endl;
        }else if(command == "QUIT"){
            break;
        }else{
            cout << "Invalid cmd";
            cout << "Available Commands: INSERT DELETE SEARCH RECOVER QUIT" << endl;
            continue;
        }
    }

    return 0;
}