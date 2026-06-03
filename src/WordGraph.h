#ifndef WORDGRAPH_H
#define WORDGRAPH_H

#include <map>
#include <set>
#include <string>
#include <vector>

class WordGraph {
private:
    std::map<std::string, std::set<std::string>> adjacencyList;

public:
    void clear();
    void addWord(const std::string& word);
    void addEdge(const std::string& firstWord, const std::string& secondWord);

    bool containsWord(const std::string& word) const;
    std::set<std::string> getNeighbors(const std::string& word) const;

    int numberOfWords() const;
    int numberOfEdges() const;

    const std::map<std::string, std::set<std::string>>& getAdjacencyList() const;
};

#endif
