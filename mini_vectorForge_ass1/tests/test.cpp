#include <iostream>
#include <cassert>
#include <cmath>
#include <cstdio>
#include <stdexcept>
#include <vector>

#include "VectorStore.h"
#include "DistanceMetric.h"
#include "SearchAlgorithm.h"
#include "VectorForgeEngine.h"

bool approximatelyEqual(double a, double b, double epsilon = 1e-6) {
    return std::fabs(a - b) < epsilon;
}

int main() {



    // TEST 1: Distance Metrics

    L2Distance l2;
    CosineDistance cosine;
    DotDistance dot;

    std::vector<double> a = {1, 2};
    std::vector<double> b = {4, 6};

    assert(approximatelyEqual(l2.calculate(a, b), 5.0));
    assert(approximatelyEqual(dot.calculate(a, b), -16.0));

    std::vector<double> parallelA = {1, 2};
    std::vector<double> parallelB = {2, 4};

    assert(approximatelyEqual(
        cosine.calculate(parallelA, parallelB), 0.0
    ));

    std::vector<double> perpendicularA = {1, 0};
    std::vector<double> perpendicularB = {0, 1};

    assert(approximatelyEqual(
        cosine.calculate(perpendicularA, perpendicularB), 1.0
    ));

    std::cout << "[PASS] Distance metrics\n";




    // TEST 2: VectorStore

    VectorStore store(2);

    store.insert(1, {1, 2});
    store.insert(2, {3, 4});

    assert(store.size() == 2);
    assert(store.find(1) != nullptr);
    assert(store.find(99) == nullptr);

    store.insert(1, {9, 9});

    assert(store.size() == 2);
    assert(store.find(1)->getValues()[0] == 9);

    assert(store.erase(2));
    assert(!store.erase(99));
    assert(store.size() == 1);

    std::cout << "[PASS] VectorStore insert/update/delete\n";


    // TEST 3A: Top-K Search

    VectorStore searchStore(2);

    searchStore.insert(10, {1, 2});
    searchStore.insert(20, {3, 4});
    searchStore.insert(30, {8, 8});
    searchStore.insert(40, {1, 1});

    BruteForceSearch search;

    std::vector<SearchResult> results =
        search.search({1, 1}, searchStore, l2, 3);

    assert(results.size() == 3);
    assert(results[0].id == 40);
    assert(results[1].id == 10);
    assert(results[2].id == 20);

    // k = 0
    results = search.search({1, 1}, searchStore, l2, 0);
    assert(results.empty());

    // k larger than storage
    results = search.search({1, 1}, searchStore, l2, 100);
    assert(results.size() == 4);

    // Empty store
    VectorStore emptyStore(2);
    results = search.search({1, 1}, emptyStore, l2, 5);
    assert(results.empty());

    std::cout << "[PASS] Top-K search and edge cases\n";



    // TEST 3B: 25 vectors, Top-3 and Top-5

    VectorStore largeStore(2);

    for (int i = 1; i <= 25; i++) {
        largeStore.insert(i, {static_cast<double>(i), static_cast<double>(i)});
    }

    std::vector<SearchResult> top3 =
        search.search({0, 0}, largeStore, l2, 3);

    assert(top3.size() == 3);
    assert(top3[0].id == 1);
    assert(top3[1].id == 2);
    assert(top3[2].id == 3);

    std::vector<SearchResult> top5 =
        search.search({0, 0},largeStore, l2, 5);

    assert(top5.size() == 5);

    for (int i = 0; i < 5; i++) {
        assert(top5[i].id == i + 1);
    }

    std::cout << "[PASS] Top-3 and Top-5 across 25 vectors\n";




    // TEST 4: Invalid Inputs

    bool caught = false;

    try {
        store.insert(50, {1, 2, 3});
    }
    catch (const std::invalid_argument&) {
        caught = true;
    }

    assert(caught);

    caught = false;

    try {
        search.search({1, 2, 3}, searchStore, l2, 2);
    }
    catch (const std::invalid_argument&) {
        caught = true;
    }

    assert(caught);

    caught = false;

    try {
        cosine.calculate({0, 0}, {1, 2});
    }
    catch (const std::invalid_argument&) {
        caught = true;
    }

    assert(caught);

    std::cout << "[PASS] Invalid input handling\n";




    // TEST 5: Recovery
    
    const char* testLog = "recovery_test.log";
    std::remove(testLog);

    {
        VectorForgeEngine engine(2, "L2", testLog);

        engine.insert(101, {1, 1});
        engine.insert(102, {2, 2});
        engine.insert(103, {3, 3});
        engine.insert(104, {4, 4});
        engine.insert(105, {5, 5});

        engine.erase(102);
        engine.erase(104);

        assert(engine.size() == 3);

        engine.recover();

        assert(engine.size() == 3);

        std::vector<SearchResult> recovered =
            engine.search({1, 1}, 10);

        assert(recovered.size() == 3);

        bool found101 = false;
        bool found103 = false;
        bool found105 = false;

        for (const SearchResult& r : recovered) {
            if (r.id == 101) found101 = true;
            if (r.id == 103) found103 = true;
            if (r.id == 105) found105 = true;

            assert(r.id != 102);
            assert(r.id != 104);
        }

        assert(found101 && found103 && found105);
    }

    std::remove(testLog);

    std::cout << "[PASS] Recovery after 5 inserts and 2 deletes\n";

    std::cout << "\nAll tests passed!\n";

    return 0;
}