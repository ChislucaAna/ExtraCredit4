#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "WordLadderSolver.h"

#include <QGraphicsEllipseItem>
#include <QGraphicsScene>
#include <QGraphicsTextItem>
#include <QMainWindow>
#include <QMap>
#include <QPushButton>
#include <QRadioButton>
#include <QTextEdit>
#include <QLineEdit>
#include <QLabel>
#include <QGraphicsView>

class MainWindow : public QMainWindow {
    Q_OBJECT

private:
    WordLadderSolver solver;

    QLineEdit* dictionaryPathEdit;
    QLineEdit* startWordEdit;
    QLineEdit* targetWordEdit;
    QTextEdit* outputTextEdit;
    QLabel* statisticsLabel;
    QGraphicsView* graphView;
    QGraphicsScene* graphScene;

    QRadioButton* bfsRadioButton;
    QRadioButton* bidirectionalRadioButton;
    QRadioButton* aStarRadioButton;

    QPushButton* browseButton;
    QPushButton* buildGraphButton;
    QPushButton* solveButton;
    QPushButton* clearButton;

    QMap<QString, QGraphicsEllipseItem*> nodeItems;
    QMap<QString, QGraphicsTextItem*> labelItems;

    void createInterface();
    void connectSignals();
    void drawGraph(const std::vector<std::string>& highlightedPath = {});
    void appendPathToOutput(const SearchResult& result, const QString& algorithmName);
    void updateStatistics();
    QString defaultDictionaryPath() const;

private slots:
    void browseDictionary();
    void buildGraph();
    void solvePuzzle();
    void clearOutput();

public:
    explicit MainWindow(QWidget* parent = nullptr);
};

#endif
