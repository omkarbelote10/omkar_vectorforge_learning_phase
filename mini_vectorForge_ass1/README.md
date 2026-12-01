# Mini-VectorForge

A lightweight, in-memory vector search engine built using C++17. It supports vector insertion, updates, deletion, nearest-neighbor search using multiple distance metrics, append-only operation logging, and state recovery.

## Features

- Vector storage using unique integer IDs
- Insert and update vectors
- Delete vectors
- Euclidean (L2) distance
- Cosine distance
- Dot-product distance (negative dot product, so lower scores rank better)
- Runtime metric selection
- Generic Brute Force Top-K search
- Append-only operation log
- Recovery by replaying logged operations
- Command-line interface
- Test suite covering metrics, storage, search, edge cases, and recovery

## Architecture

- `Vector`: represents a vector and its ID.
- `VectorStore`: manages vectors using an unordered map.
- `DistanceMetric`: abstract interface for distance calculations.
- `L2Distance`, `CosineDistance`, `DotDistance`: metric implementations.
- `SearchAlgorithm`: abstract search interface.
- `BruteForceSearch`: scans all vectors, computes distances, sorts, and returns Top-K results.
- `OperationLogger`: appends operations to a file.
- `VectorForgeEngine`: integrates storage, metrics, search, and logging.

## Requirements

- C++17 compiler
- GCC / MinGW or another compatible C++ compiler

## Build

From the project root:

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude main.cpp src/VectorStore.cpp src/DistanceMetric.cpp src/SearchAlgorithm.cpp src/OperationLogger.cpp src/VectorForgeEngine.cpp -o vectorforge.exe
```

## Run

Default configuration:

```bash
vectorforge.exe
```

Custom configuration:

```bash
vectorforge.exe 3 l2 vectors.log
```

Arguments:

1. Vector dimension
2. Distance metric: `l2`, `cosine`, or `dot`
3. Operation log filename

## Commands

### Insert or update

```text
INSERT 10 1.0 2.0 3.0
```

### Delete

```text
DELETE 10
```

### Search

```text
SEARCH 3 1.0 2.0 3.0
```

Returns the three nearest vectors.

### Recover

```text
RECOVER
```

Reconstructs the in-memory database by replaying the operation log.

### Exit

```text
QUIT
```

## Operation Log

Operations are recorded in an append-only format:

```text
1 INSERT 10 1.0 2.0 3.0
2 INSERT 20 4.0 5.0 6.0
3 DELETE 10
```

Recovery starts from an empty store and replays each operation in sequence.

## Testing

Compile the test suite:

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude tests/test.cpp src/VectorStore.cpp src/DistanceMetric.cpp src/SearchAlgorithm.cpp src/OperationLogger.cpp src/VectorForgeEngine.cpp -o tests.exe
```

Run:

```bash
tests.exe
```

Tests cover:

- Distance metric correctness
- Vector insertion, update, and deletion
- Top-K search
- Top-3 and Top-5 ranking across 25 vectors
- K equal to zero
- K larger than the dataset
- Empty storage
- Invalid dimensions
- Cosine distance with zero vectors
- Recovery after five insertions and two deletions

## Search Complexity

Brute Force Search evaluates every stored vector.

For `N` stored vectors of dimension `D`, the distance calculations take approximately `O(N × D)`. Sorting all results takes `O(N log N)`.

This implementation prioritizes correctness and simplicity. More advanced indexes can be added later to improve search performance.
