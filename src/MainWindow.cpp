#include "MainWindow.h"

#include <QApplication>
#include <QButtonGroup>
#include <QDir>
#include <QFileDialog>
#include <QGraphicsLineItem>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QPen>
#include <QSet>
#include <QVBoxLayout>
#include <cmath>
#include <exception>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent), graphScene(new QGraphicsScene(this)) {
    createInterface();
    connectSignals();
}

QString MainWindow::defaultDictionaryPath() const {
    QString executableDirectory = QCoreApplication::applicationDirPath();
    QString copiedDictionary = executableDirectory + "/data/dictionary.txt";

    if (QFileInfo::exists(copiedDictionary)) {
        return copiedDictionary;
    }

    return QDir::currentPath() + "/data/dictionary.txt";
}

void MainWindow::createInterface() {
    setWindowTitle("Word Ladder Graph Solver");
    resize(1100, 720);

    QWidget* centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    dictionaryPathEdit = new QLineEdit(defaultDictionaryPath(), this);
    startWordEdit = new QLineEdit("SAME", this);
    targetWordEdit = new QLineEdit("COST", this);

    browseButton = new QPushButton("Browse", this);
    buildGraphButton = new QPushButton("Build Graph", this);
    solveButton = new QPushButton("Solve", this);
    clearButton = new QPushButton("Clear Output", this);

    bfsRadioButton = new QRadioButton("BFS shortest path", this);
    bidirectionalRadioButton = new QRadioButton("Bidirectional BFS", this);
    aStarRadioButton = new QRadioButton("A* heuristic search", this);
    bfsRadioButton->setChecked(true);

    QButtonGroup* algorithmGroup = new QButtonGroup(this);
    algorithmGroup->addButton(bfsRadioButton);
    algorithmGroup->addButton(bidirectionalRadioButton);
    algorithmGroup->addButton(aStarRadioButton);

    outputTextEdit = new QTextEdit(this);
    outputTextEdit->setReadOnly(true);

    statisticsLabel = new QLabel("Build the graph to see statistics.", this);

    graphView = new QGraphicsView(graphScene, this);
    graphView->setRenderHint(QPainter::Antialiasing);

    QHBoxLayout* dictionaryLayout = new QHBoxLayout();
    dictionaryLayout->addWidget(new QLabel("Dictionary:", this));
    dictionaryLayout->addWidget(dictionaryPathEdit);
    dictionaryLayout->addWidget(browseButton);

    QHBoxLayout* wordLayout = new QHBoxLayout();
    wordLayout->addWidget(new QLabel("Start word:", this));
    wordLayout->addWidget(startWordEdit);
    wordLayout->addWidget(new QLabel("Target word:", this));
    wordLayout->addWidget(targetWordEdit);

    QVBoxLayout* algorithmLayout = new QVBoxLayout();
    algorithmLayout->addWidget(bfsRadioButton);
    algorithmLayout->addWidget(bidirectionalRadioButton);
    algorithmLayout->addWidget(aStarRadioButton);

    QGroupBox* algorithmBox = new QGroupBox("Search algorithm", this);
    algorithmBox->setLayout(algorithmLayout);

    QHBoxLayout* buttonLayout = new QHBoxLayout();
    buttonLayout->addWidget(buildGraphButton);
    buttonLayout->addWidget(solveButton);
    buttonLayout->addWidget(clearButton);

    QVBoxLayout* leftLayout = new QVBoxLayout();
    leftLayout->addLayout(dictionaryLayout);
    leftLayout->addLayout(wordLayout);
    leftLayout->addWidget(algorithmBox);
    leftLayout->addLayout(buttonLayout);
    leftLayout->addWidget(statisticsLabel);
    leftLayout->addWidget(new QLabel("Output:", this));
    leftLayout->addWidget(outputTextEdit);

    QWidget* leftPanel = new QWidget(this);
    leftPanel->setLayout(leftLayout);
    leftPanel->setMinimumWidth(430);

    QVBoxLayout* rightLayout = new QVBoxLayout();
    rightLayout->addWidget(new QLabel("Graph visualization:", this));
    rightLayout->addWidget(graphView);

    QWidget* rightPanel = new QWidget(this);
    rightPanel->setLayout(rightLayout);

    QHBoxLayout* mainLayout = new QHBoxLayout();
    mainLayout->addWidget(leftPanel);
    mainLayout->addWidget(rightPanel, 1);

    centralWidget->setLayout(mainLayout);
}

void MainWindow::connectSignals() {
    connect(browseButton, &QPushButton::clicked, this, &MainWindow::browseDictionary);
    connect(buildGraphButton, &QPushButton::clicked, this, &MainWindow::buildGraph);
    connect(solveButton, &QPushButton::clicked, this, &MainWindow::solvePuzzle);
    connect(clearButton, &QPushButton::clicked, this, &MainWindow::clearOutput);
}

void MainWindow::browseDictionary() {
    QString filename = QFileDialog::getOpenFileName(this, "Select dictionary file", QDir::currentPath(), "Text files (*.txt);;All files (*)");

    if (!filename.isEmpty()) {
        dictionaryPathEdit->setText(filename);
    }
}

void MainWindow::buildGraph() {
    try {
        QString startWord = startWordEdit->text().trimmed().toUpper();
        QString targetWord = targetWordEdit->text().trimmed().toUpper();

        if (startWord.isEmpty() || targetWord.isEmpty()) {
            QMessageBox::warning(this, "Missing words", "Please enter both a start word and a target word.");
            return;
        }

        if (startWord.length() != targetWord.length()) {
            QMessageBox::warning(this, "Invalid words", "The start and target words must have the same length.");
            return;
        }

        solver.loadDictionary(dictionaryPathEdit->text().toStdString(), startWord.length());
        solver.buildGraph();

        updateStatistics();
        drawGraph();

        outputTextEdit->append("Graph built successfully for " + QString::number(startWord.length()) + "-letter words.");
    } catch (const std::exception& exception) {
        QMessageBox::critical(this, "Build error", exception.what());
    }
}

void MainWindow::solvePuzzle() {
    try {
        QString startWord = startWordEdit->text().trimmed().toUpper();
        QString targetWord = targetWordEdit->text().trimmed().toUpper();

        if (solver.wordCount() == 0) {
            buildGraph();
        }

        SearchResult result;
        QString algorithmName;

        if (bfsRadioButton->isChecked()) {
            result = solver.bfsShortestPath(startWord.toStdString(), targetWord.toStdString());
            algorithmName = "BFS";
        } else if (bidirectionalRadioButton->isChecked()) {
            result = solver.bidirectionalBfsShortestPath(startWord.toStdString(), targetWord.toStdString());
            algorithmName = "Bidirectional BFS";
        } else {
            result = solver.aStarShortestPath(startWord.toStdString(), targetWord.toStdString());
            algorithmName = "A*";
        }

        appendPathToOutput(result, algorithmName);
        drawGraph(result.path);
    } catch (const std::exception& exception) {
        QMessageBox::critical(this, "Solve error", exception.what());
    }
}

void MainWindow::clearOutput() {
    outputTextEdit->clear();
}

void MainWindow::appendPathToOutput(const SearchResult& result, const QString& algorithmName) {
    outputTextEdit->append("\nAlgorithm: " + algorithmName);
    outputTextEdit->append("Visited nodes: " + QString::number(result.visitedNodes));

    if (result.path.empty()) {
        outputTextEdit->append("No path found.");
        return;
    }

    outputTextEdit->append("Path length: " + QString::number(static_cast<int>(result.path.size()) - 1));
    outputTextEdit->append("Path:");

    for (const std::string& word : result.path) {
        outputTextEdit->append("  " + QString::fromStdString(word));
    }
}

void MainWindow::updateStatistics() {
    statisticsLabel->setText(
        "Words/nodes: " + QString::number(solver.wordCount()) +
        " | Edges: " + QString::number(solver.edgeCount())
    );
}

void MainWindow::drawGraph(const std::vector<std::string>& highlightedPath) {
    graphScene->clear();
    nodeItems.clear();
    labelItems.clear();

    const auto& adjacencyList = solver.getGraph().getAdjacencyList();

    if (adjacencyList.empty()) {
        graphScene->addText("No graph loaded.");
        graphScene->setSceneRect(0, 0, 500, 300);
        graphView->fitInView(graphScene->sceneRect(), Qt::KeepAspectRatio);
        return;
    }

    QSet<QString> highlightedNodes;
    QSet<QString> highlightedEdges;

    for (size_t i = 0; i < highlightedPath.size(); i++) {
        highlightedNodes.insert(QString::fromStdString(highlightedPath[i]));

        if (i + 1 < highlightedPath.size()) {
            QString first = QString::fromStdString(highlightedPath[i]);
            QString second = QString::fromStdString(highlightedPath[i + 1]);

            QString edgeKey = first < second
                                  ? first + "-" + second
                                  : second + "-" + first;

            highlightedEdges.insert(edgeKey);
        }
    }

    int nodeCount = static_cast<int>(adjacencyList.size());
    const double pi = std::acos(-1.0);

    /*
        Small nodes, because we are no longer forcing text inside every node.
        The node label will appear as a tooltip when the mouse hovers over it.
    */
    double nodeRadius = 14.0;

    /*
        Circular layout.
        We calculate a radius large enough to reduce node overlap.
        Since nodes are small now, the graph will fit much better.
    */
    double minimumSpacing = nodeRadius * 2.0 + 25.0;

    double radius;

    if (nodeCount <= 1) {
        radius = 0.0;
    } else {
        radius = minimumSpacing / (2.0 * std::sin(pi / nodeCount));
    }

    radius = std::max(radius, 250.0);

    double margin = 100.0;
    double centerX = radius + margin;
    double centerY = radius + margin;

    double sceneWidth = 2.0 * radius + 2.0 * margin;
    double sceneHeight = 2.0 * radius + 2.0 * margin;

    std::map<std::string, QPointF> positions;

    int index = 0;

    for (const auto& pair : adjacencyList) {
        double angle = 2.0 * pi * index / nodeCount;

        double x = centerX + radius * std::cos(angle);
        double y = centerY + radius * std::sin(angle);

        positions[pair.first] = QPointF(x, y);

        index++;
    }

    /*
        Draw all edges first.
        Normal graph edges are light gray.
        Edges used in the solution path are red.
    */
    for (const auto& pair : adjacencyList) {
        QString first = QString::fromStdString(pair.first);

        for (const std::string& neighborWord : pair.second) {
            if (pair.first < neighborWord) {
                QString second = QString::fromStdString(neighborWord);

                QString edgeKey = first < second
                                      ? first + "-" + second
                                      : second + "-" + first;

                QPen edgePen;

                if (highlightedEdges.contains(edgeKey)) {
                    edgePen = QPen(Qt::red, 4);
                } else {
                    edgePen = QPen(Qt::lightGray, 1);
                }

                graphScene->addLine(
                    positions[pair.first].x(),
                    positions[pair.first].y(),
                    positions[neighborWord].x(),
                    positions[neighborWord].y(),
                    edgePen
                    );
            }
        }
    }

    /*
        Draw nodes.
        The word is shown through a tooltip when hovering with the mouse.
        Only solution nodes get visible text labels.
    */
    QFont pathFont;
    pathFont.setPointSize(10);
    pathFont.setBold(true);

    for (const auto& pair : adjacencyList) {
        QString word = QString::fromStdString(pair.first);
        QPointF position = positions[pair.first];

        bool isHighlighted = highlightedNodes.contains(word);

        double currentRadius = isHighlighted ? 20.0 : nodeRadius;

        QBrush brush = isHighlighted
                           ? QBrush(Qt::yellow)
                           : QBrush(Qt::white);

        QPen pen = isHighlighted
                       ? QPen(Qt::red, 3)
                       : QPen(Qt::black, 1);

        QGraphicsEllipseItem* node = graphScene->addEllipse(
            position.x() - currentRadius,
            position.y() - currentRadius,
            currentRadius * 2.0,
            currentRadius * 2.0,
            pen,
            brush
            );

        /*
            This is the important line:
            when the user hovers over the node, Qt displays the word.
        */
        node->setToolTip(word);

        node->setZValue(isHighlighted ? 3 : 1);

        nodeItems[word] = node;

        /*
            Only show visible labels for the actual solution path.
            This keeps the graph readable while still making the answer clear.
        */
        if (isHighlighted) {
            QGraphicsTextItem* label = graphScene->addText(word);
            label->setFont(pathFont);
            label->setDefaultTextColor(Qt::black);
            label->setToolTip(word);

            QRectF textRect = label->boundingRect();

            label->setPos(
                position.x() - textRect.width() / 2.0,
                position.y() + currentRadius + 4.0
                );

            label->setZValue(4);

            labelItems[word] = label;
        }
    }

    graphScene->setSceneRect(0, 0, sceneWidth, sceneHeight);
    graphView->fitInView(graphScene->sceneRect(), Qt::KeepAspectRatio);
}