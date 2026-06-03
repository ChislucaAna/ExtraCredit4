# Word Ladder Graph Solver with Qt Interface

This project implements a Lewis Carroll word ladder puzzle using a graph. The user chooses a start word and a target word. The program builds a graph from a dictionary and searches for a sequence of valid words where each step changes exactly one letter.

Example:

```text
SAME
CAME
CASE
CAST
COST
```

The project includes both the algorithmic backend and a Qt Widgets graphical interface.

---

## Main Features

- Loads words from a text dictionary file.
- Filters the dictionary by word length.
- Builds an undirected graph where each node is a word.
- Connects two words with an edge if they differ by exactly one letter.
- Solves the puzzle using three algorithms:
  - BFS shortest path
  - Bidirectional BFS
  - A* heuristic search
- Displays graph statistics:
  - number of words/nodes
  - number of edges
  - number of visited nodes during search
- Displays the graph visually in Qt.
- Highlights the solution path in the graph view.
- Uses several STL containers required by the assignment:
  - `vector`
  - `map`
  - `set`
  - `queue`
  - `priority_queue`

---

## Why I Did Not Make `WordGraph` a Template Here

The assignment says to work with templates and STL containers, but the actual problem is specifically about words. Since every graph node in this project is a `std::string`, a non-template `WordGraph` class is simpler and easier to explain.

A template graph like `Graph<T>` is useful when we want the same graph implementation to work with different data types, for example:

- `Graph<std::string>` for words
- `Graph<int>` for numbered cities
- `Graph<char>` for simple character graphs
- `Graph<Student>` if a custom comparison is defined

So the reason to make the graph generic is code reuse. However, for this assignment, we are only working with words. Therefore, I used a clearer class:

```cpp
class WordGraph
```

instead of:

```cpp
template <typename T>
class Graph
```

This makes the code easier to defend during presentation because every part of the class directly relates to the word ladder problem.

The project still demonstrates template usage through STL containers such as `std::vector<std::string>`, `std::map<std::string, std::set<std::string>>`, `std::queue<std::string>`, and `std::priority_queue<...>`. These are all template classes from the C++ standard library.

---

## Project Structure

```text
WordLadderQt/
│
├── CMakeLists.txt
├── README.md
├── data/
│   └── dictionary.txt
│
└── src/
    ├── main.cpp
    ├── MainWindow.h
    ├── MainWindow.cpp
    ├── WordGraph.h
    ├── WordGraph.cpp
    ├── WordLadderSolver.h
    └── WordLadderSolver.cpp
```

---

## Implementation Choices

### 1. `WordGraph`

The `WordGraph` class stores the graph.

```cpp
std::map<std::string, std::set<std::string>> adjacencyList;
```

This means each word maps to a set of neighboring words.

Example:

```text
SAME -> CAME, SANE, SOME
```

Why `map`?

- It connects each word to its neighbors.
- It makes it easy to find the neighbor list of a specific word.

Why `set`?

- It avoids duplicate neighbors automatically.
- It keeps the neighbors sorted, which makes output predictable.

---

### 2. `WordLadderSolver`

The `WordLadderSolver` class contains the main logic:

- loading the dictionary
- normalizing words to uppercase
- filtering words by length
- building the graph
- running BFS, bidirectional BFS, and A*

This keeps the algorithm separate from the Qt interface. That is a good design choice because the solver could be reused in a console program or another GUI.

---

### 3. Graph Construction

The graph is built by comparing every pair of words.

Two words are connected if they differ by exactly one letter.

Example:

```text
SAME and CAME differ only in the first letter, so they are connected.
SAME and COST differ in four letters, so they are not connected directly.
```

The complexity is:

```text
O(n² * m)
```

where:

- `n` is the number of words with the chosen length
- `m` is the word length

This is simple and good enough for small or medium dictionaries. A faster version could generate wildcard patterns like `S_ME`, `_AME`, etc., but the pairwise method is easier to understand and present.

---

### 4. BFS Shortest Path

BFS stands for Breadth-First Search.

BFS is appropriate because every edge has the same cost: changing one letter costs one move.

Therefore, the first time BFS reaches the target word, it has found the shortest path.

STL containers used:

- `std::queue` for BFS traversal
- `std::set` for visited words
- `std::map` for parent reconstruction
- `std::vector` for the final path

---

### 5. Bidirectional BFS

Bidirectional BFS is an extra feature.

Instead of searching only from the start word, it searches from both the start and target words at the same time.

It can be faster because each side explores a smaller part of the graph.

Example idea:

```text
SAME -> ...
COST -> ...
```

When the two searches meet, the program reconstructs the full path.

---

### 6. A* Search

A* is another extra feature.

The heuristic used is the number of different letters between the current word and the target word.

Example:

```text
SAME vs COST
S != C
A != O
M != S
E != T
heuristic = 4
```

A* uses this heuristic to prioritize words that look closer to the target.

This does not always visit the fewest possible nodes in every dictionary layout, but it is a good extra algorithm to demonstrate.

---

### 7. Qt Interface

The GUI was implemented using Qt Widgets.

Main interface elements:

- `QLineEdit` for dictionary path, start word, and target word
- `QPushButton` for building the graph and solving the puzzle
- `QRadioButton` for choosing the search algorithm
- `QTextEdit` for output
- `QGraphicsView` and `QGraphicsScene` for graph visualization

The graph is drawn in a circular layout. Nodes are displayed as circles, and edges are displayed as lines. When a solution path is found, the path nodes and edges are highlighted.

---

## How to Build in Qt Creator

1. Open Qt Creator.
2. Choose **File > Open File or Project**.
3. Select `CMakeLists.txt` from this project folder.
4. Configure the project with a Qt kit.
5. Click **Build**.
6. Click **Run**.

---

## How to Build from Terminal

From the project folder:

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

Then run the generated executable.

---

## Example Test

Use the provided dictionary and enter:

```text
Start word: SAME
Target word: COST
```

Expected possible result:

```text
SAME
CAME
CASE
CAST
COST
```

The exact path may differ if multiple shortest paths exist.

---

## Limitations

- The graph visualization uses a simple circular layout, so large dictionaries can look crowded.
- Graph construction uses pairwise comparison, which is easy to understand but not the fastest method for huge dictionaries.
- The sample dictionary is small. For better results, replace `data/dictionary.txt` with a larger English word list.

---

## Possible Future Improvements

- Add animated traversal of BFS.
- Add a better graph layout algorithm.
- Add support for exporting the result path.
- Add charts comparing visited nodes for BFS, bidirectional BFS, and A*.
- Optimize graph construction using wildcard buckets.
