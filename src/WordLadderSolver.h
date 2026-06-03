#ifndef WORDLADDERSOLVER_H
#define WORDLADDERSOLVER_H

#include "WordGraph.h"

#include <map>
#include <set>
#include <string>
#include <vector>

struct SearchResult {
    std::vector<std::string> path;
    int visitedNodes = 0;
};

class WordLadderSolver {
private:
    std::vector<std::string> dictionaryWords;
    WordGraph graph;

    static std::string normalizeWord(const std::string& word);
    static bool differByOneLetter(const std::string& firstWord, const std::string& secondWord);
    static int heuristicDifferentLetters(const std::string& currentWord, const std::string& targetWord);

public:
    void loadDictionary(const std::string& filename, int wordLength);
    void buildGraph();

    SearchResult bfsShortestPath(const std::string& startWord, const std::string& targetWord) const;
    SearchResult bidirectionalBfsShortestPath(const std::string& startWord, const std::string& targetWord) const;
    SearchResult aStarShortestPath(const std::string& startWord, const std::string& targetWord) const;

    int wordCount() const;
    int edgeCount() const;
    int dictionarySize() const;

    const WordGraph& getGraph() const;
};

#endif
