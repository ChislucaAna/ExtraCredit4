#include "WordGraph.h"

void WordGraph::clear() {
    adjacencyList.clear();
}

void WordGraph::addWord(const std::string& word) {
    adjacencyList[word];
}

void WordGraph::addEdge(const std::string& firstWord, const std::string& secondWord) {
    adjacencyList[firstWord].insert(secondWord);
    adjacencyList[secondWord].insert(firstWord);
}

bool WordGraph::containsWord(const std::string& word) const {
    return adjacencyList.find(word) != adjacencyList.end();
}

std::set<std::string> WordGraph::getNeighbors(const std::string& word) const {
    auto iterator = adjacencyList.find(word);

    if (iterator == adjacencyList.end()) {
        return {};
    }

    return iterator->second;
}

int WordGraph::numberOfWords() const {
    return static_cast<int>(adjacencyList.size());
}

int WordGraph::numberOfEdges() const {
    int count = 0;

    for (const auto& pair : adjacencyList) {
        count += static_cast<int>(pair.second.size());
    }

    return count / 2;
}

const std::map<std::string, std::set<std::string>>& WordGraph::getAdjacencyList() const {
    return adjacencyList;
}
