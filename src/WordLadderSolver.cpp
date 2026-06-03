#include "WordLadderSolver.h"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <limits>
#include <queue>
#include <stdexcept>

std::string WordLadderSolver::normalizeWord(const std::string& word) {
    std::string result = word;

    std::transform(result.begin(), result.end(), result.begin(), [](unsigned char character) {
        return static_cast<char>(std::toupper(character));
    });

    return result;
}

bool WordLadderSolver::differByOneLetter(const std::string& firstWord, const std::string& secondWord) {
    if (firstWord.length() != secondWord.length()) {
        return false;
    }

    int differences = 0;

    for (size_t index = 0; index < firstWord.length(); index++) {
        if (firstWord[index] != secondWord[index]) {
            differences++;
        }

        if (differences > 1) {
            return false;
        }
    }

    return differences == 1;
}

int WordLadderSolver::heuristicDifferentLetters(const std::string& currentWord, const std::string& targetWord) {
    int differences = 0;

    for (size_t index = 0; index < currentWord.length(); index++) {
        if (currentWord[index] != targetWord[index]) {
            differences++;
        }
    }

    return differences;
}

void WordLadderSolver::loadDictionary(const std::string& filename, int wordLength) {
    dictionaryWords.clear();
    graph.clear();

    std::ifstream inputFile(filename);

    if (!inputFile.is_open()) {
        throw std::runtime_error("Could not open dictionary file: " + filename);
    }

    std::set<std::string> uniqueWords;
    std::string word;

    while (inputFile >> word) {
        word = normalizeWord(word);

        bool containsOnlyLetters = std::all_of(word.begin(), word.end(), [](unsigned char character) {
            return std::isalpha(character);
        });

        if (containsOnlyLetters && static_cast<int>(word.length()) == wordLength) {
            uniqueWords.insert(word);
        }
    }

    dictionaryWords.assign(uniqueWords.begin(), uniqueWords.end());

    if (dictionaryWords.empty()) {
        throw std::runtime_error("No words with the requested length were found in the dictionary.");
    }
}

void WordLadderSolver::buildGraph() {
    graph.clear();

    for (const std::string& word : dictionaryWords) {
        graph.addWord(word);
    }

    for (size_t i = 0; i < dictionaryWords.size(); i++) {
        for (size_t j = i + 1; j < dictionaryWords.size(); j++) {
            if (differByOneLetter(dictionaryWords[i], dictionaryWords[j])) {
                graph.addEdge(dictionaryWords[i], dictionaryWords[j]);
            }
        }
    }
}

SearchResult WordLadderSolver::bfsShortestPath(const std::string& startWordRaw, const std::string& targetWordRaw) const {
    std::string startWord = normalizeWord(startWordRaw);
    std::string targetWord = normalizeWord(targetWordRaw);

    if (!graph.containsWord(startWord)) {
        throw std::invalid_argument("Start word is not in the dictionary graph.");
    }

    if (!graph.containsWord(targetWord)) {
        throw std::invalid_argument("Target word is not in the dictionary graph.");
    }

    std::queue<std::string> queue;
    std::set<std::string> visited;
    std::map<std::string, std::string> parent;

    queue.push(startWord);
    visited.insert(startWord);

    bool found = false;

    while (!queue.empty()) {
        std::string currentWord = queue.front();
        queue.pop();

        if (currentWord == targetWord) {
            found = true;
            break;
        }

        for (const std::string& neighbor : graph.getNeighbors(currentWord)) {
            if (visited.find(neighbor) == visited.end()) {
                visited.insert(neighbor);
                parent[neighbor] = currentWord;
                queue.push(neighbor);
            }
        }
    }

    SearchResult result;
    result.visitedNodes = static_cast<int>(visited.size());

    if (!found) {
        return result;
    }

    std::vector<std::string> reversedPath;
    std::string currentWord = targetWord;
    reversedPath.push_back(currentWord);

    while (currentWord != startWord) {
        currentWord = parent[currentWord];
        reversedPath.push_back(currentWord);
    }

    std::reverse(reversedPath.begin(), reversedPath.end());
    result.path = reversedPath;
    return result;
}

SearchResult WordLadderSolver::bidirectionalBfsShortestPath(const std::string& startWordRaw, const std::string& targetWordRaw) const {
    std::string startWord = normalizeWord(startWordRaw);
    std::string targetWord = normalizeWord(targetWordRaw);

    if (!graph.containsWord(startWord)) {
        throw std::invalid_argument("Start word is not in the dictionary graph.");
    }

    if (!graph.containsWord(targetWord)) {
        throw std::invalid_argument("Target word is not in the dictionary graph.");
    }

    if (startWord == targetWord) {
        return SearchResult{{startWord}, 1};
    }

    std::queue<std::string> queueFromStart;
    std::queue<std::string> queueFromTarget;

    std::set<std::string> visitedFromStart;
    std::set<std::string> visitedFromTarget;

    std::map<std::string, std::string> parentFromStart;
    std::map<std::string, std::string> parentFromTarget;

    queueFromStart.push(startWord);
    queueFromTarget.push(targetWord);
    visitedFromStart.insert(startWord);
    visitedFromTarget.insert(targetWord);

    std::string meetingWord;
    bool found = false;

    auto expandOneLevel = [&](std::queue<std::string>& queue,
                              std::set<std::string>& thisVisited,
                              const std::set<std::string>& otherVisited,
                              std::map<std::string, std::string>& parent,
                              std::string& meeting) -> bool {
        int levelSize = static_cast<int>(queue.size());

        for (int i = 0; i < levelSize; i++) {
            std::string currentWord = queue.front();
            queue.pop();

            for (const std::string& neighbor : graph.getNeighbors(currentWord)) {
                if (thisVisited.find(neighbor) == thisVisited.end()) {
                    thisVisited.insert(neighbor);
                    parent[neighbor] = currentWord;
                    queue.push(neighbor);

                    if (otherVisited.find(neighbor) != otherVisited.end()) {
                        meeting = neighbor;
                        return true;
                    }
                }
            }
        }

        return false;
    };

    while (!queueFromStart.empty() && !queueFromTarget.empty()) {
        if (queueFromStart.size() <= queueFromTarget.size()) {
            found = expandOneLevel(queueFromStart, visitedFromStart, visitedFromTarget, parentFromStart, meetingWord);
        } else {
            found = expandOneLevel(queueFromTarget, visitedFromTarget, visitedFromStart, parentFromTarget, meetingWord);
        }

        if (found) {
            break;
        }
    }

    SearchResult result;
    result.visitedNodes = static_cast<int>(visitedFromStart.size() + visitedFromTarget.size());

    if (!found) {
        return result;
    }

    std::vector<std::string> pathFromStart;
    std::string currentWord = meetingWord;
    pathFromStart.push_back(currentWord);

    while (currentWord != startWord) {
        currentWord = parentFromStart[currentWord];
        pathFromStart.push_back(currentWord);
    }

    std::reverse(pathFromStart.begin(), pathFromStart.end());

    std::vector<std::string> pathToTarget;
    currentWord = meetingWord;

    while (currentWord != targetWord) {
        currentWord = parentFromTarget[currentWord];
        pathToTarget.push_back(currentWord);
    }

    pathFromStart.insert(pathFromStart.end(), pathToTarget.begin(), pathToTarget.end());
    result.path = pathFromStart;
    return result;
}

SearchResult WordLadderSolver::aStarShortestPath(const std::string& startWordRaw, const std::string& targetWordRaw) const {
    std::string startWord = normalizeWord(startWordRaw);
    std::string targetWord = normalizeWord(targetWordRaw);

    if (!graph.containsWord(startWord)) {
        throw std::invalid_argument("Start word is not in the dictionary graph.");
    }

    if (!graph.containsWord(targetWord)) {
        throw std::invalid_argument("Target word is not in the dictionary graph.");
    }

    struct QueueEntry {
        std::string word;
        int priority;

        bool operator>(const QueueEntry& other) const {
            return priority > other.priority;
        }
    };

    std::priority_queue<QueueEntry, std::vector<QueueEntry>, std::greater<QueueEntry>> openSet;
    std::map<std::string, int> distanceFromStart;
    std::map<std::string, std::string> parent;
    std::set<std::string> closedSet;

    for (const auto& pair : graph.getAdjacencyList()) {
        distanceFromStart[pair.first] = std::numeric_limits<int>::max();
    }

    distanceFromStart[startWord] = 0;
    openSet.push({startWord, heuristicDifferentLetters(startWord, targetWord)});

    bool found = false;

    while (!openSet.empty()) {
        std::string currentWord = openSet.top().word;
        openSet.pop();

        if (closedSet.find(currentWord) != closedSet.end()) {
            continue;
        }

        closedSet.insert(currentWord);

        if (currentWord == targetWord) {
            found = true;
            break;
        }

        for (const std::string& neighbor : graph.getNeighbors(currentWord)) {
            int newDistance = distanceFromStart[currentWord] + 1;

            if (newDistance < distanceFromStart[neighbor]) {
                distanceFromStart[neighbor] = newDistance;
                parent[neighbor] = currentWord;
                int priority = newDistance + heuristicDifferentLetters(neighbor, targetWord);
                openSet.push({neighbor, priority});
            }
        }
    }

    SearchResult result;
    result.visitedNodes = static_cast<int>(closedSet.size());

    if (!found) {
        return result;
    }

    std::vector<std::string> reversedPath;
    std::string currentWord = targetWord;
    reversedPath.push_back(currentWord);

    while (currentWord != startWord) {
        currentWord = parent[currentWord];
        reversedPath.push_back(currentWord);
    }

    std::reverse(reversedPath.begin(), reversedPath.end());
    result.path = reversedPath;
    return result;
}

int WordLadderSolver::wordCount() const {
    return graph.numberOfWords();
}

int WordLadderSolver::edgeCount() const {
    return graph.numberOfEdges();
}

int WordLadderSolver::dictionarySize() const {
    return static_cast<int>(dictionaryWords.size());
}

const WordGraph& WordLadderSolver::getGraph() const {
    return graph;
}
