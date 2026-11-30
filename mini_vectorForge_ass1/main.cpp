#include <iostream>
#include "Vector.h"
#include "VectorStore.h"
#include "DistanceMetric.h"

using namespace std;

int main(){
    VectorStore store(3);

    store.insert(10, {1, 2, 3});
    store.insert(11, {4, 6, 3});

    L2Distance metric1;
    double metric1_sim = metric1.calculate(store.find(10)->getValues(), store.find(11)->getValues());

    CosineDistance metric2;
    double metric2_sim = metric2.calculate(store.find(10)->getValues(), store.find(11)->getValues());
    DotProduct metric3;
    double metric3_sim = metric3.calculate(store.find(10)->getValues(), store.find(11)->getValues());

    cout << "L2Distance: " << metric1_sim << endl;
    cout << "CosineDistance: " << metric2_sim << endl;
    cout << "DotDistance: " << metric3_sim << endl;

    cout << "Size: " << store.size() << endl;
    const Vector* result = store.find(10);

    if(result != nullptr){
        cout << "id: " << result->getId() << endl;

        for(double i : result->getValues()){
            cout << i << " ";
        }
    }


    result = store.find(10);
    
    store.insert(10, {0.0, 0.0, 0.0});
    if(result != nullptr){
        cout << "After Update: " << endl;

        for(double i : result->getValues()){
            cout << i << " ";
        }
    }


    if(store.erase(10)){
        cout << "deleted: " << endl;
    }else{
        cout << "didnt found:" << endl;
    }

    cout << "size: " << store.size() << endl;
    return 0;
}