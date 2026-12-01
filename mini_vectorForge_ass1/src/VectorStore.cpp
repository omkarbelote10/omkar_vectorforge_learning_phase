
#include "VectorStore.h"
#include "Vector.h"

#include<stdexcept>

VectorStore::VectorStore(int dimensions): dimensions(dimensions){
    if(dimensions <= 0){
        throw invalid_argument("Vector dimensions cant be 0 or -ve");
    }
}
void VectorStore::insert(int id, const vector<double>& values){
    if(values.empty()){
        throw invalid_argument("Values cant be empty");
    } 
    
    if(static_cast<int>(values.size()) != dimensions){
        throw invalid_argument("Dimensions mismatch ");
    }

    Vector newVector(id, values);

    vectors.insert_or_assign(id, newVector);
}

bool VectorStore::erase(int id){
    return vectors.erase(id) > 0;
}

const Vector* VectorStore::find(int id) const{
    auto it = vectors.find(id);
    if(it == vectors.end()){
        return nullptr;
    }
    return &it->second;
}

int VectorStore::size()const{
    return static_cast<int>(vectors.size());
}

const unordered_map<int, Vector>& VectorStore::getAll() const {
    return vectors;
}

int VectorStore::getDimensions()const{
    return dimensions;
}