#include <iostream>
#include "Vector.h"
#include "VectorStore.h"

using namespace std;

int main(){
    VectorStore store(5);

    store.insert(10, {23, 45, 67, 89, 90});
    store.insert(11, {243, 455, 667, 879, 980});

    cout << "Size: " << store.size() << endl;
    const Vector* result = store.find(10);

    if(result != nullptr){
        cout << "id: " << result->getId() << endl;

        for(double i : result->getValues()){
            cout << i << " ";
        }
    }


    result = store.find(10);
    
    store.insert(10, {0.0, 0.0, 0.0, 0.0, 0.0});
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