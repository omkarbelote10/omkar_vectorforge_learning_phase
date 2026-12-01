#include <iostream>
#include "VectorForgeEngine.h"

int main() {
    VectorForgeEngine engine(2, "L2", "vectors.log");

    engine.insert(10, {1, 2});
    engine.insert(20, {3, 4});
    engine.insert(30, {8, 8});
    engine.insert(40, {1, 1});

    std::cout << "Stored: " << engine.size() << '\n';

    std::vector<SearchResult> results =
        engine.search({1, 1}, 2);

    std::cout << "\nTop 2:\n";

    for (const auto& result : results) {
        std::cout << result.id << " -> "
                  << result.dist << '\n';
    }

    engine.erase(20);

    std::cout << "\nAfter deletion: "
              << engine.size() << '\n';

    engine.recover();

    std::cout << "After recovery: "
              << engine.size() << '\n';

    return 0;
}