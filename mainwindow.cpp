#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "Graph_transformation/GraphMI.h"
#include "QDebug"
#include "QRandomGenerator"
#include "algorithm"
#include "QTableWidgetItem"

GMatrixI gm(0);
bool multiGraph = false;

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    //Настройка ввода количества вершин
    ui->inputCountVertex->setValidator(new QIntValidator(1, 9999, this));
    ui->inputBegVertex->setValidator(new QIntValidator(1, 9999, this));
    ui->inputEndVertex->setValidator(new QIntValidator(1, 9999, this));
    ui->inputBegVertexDel->setValidator(new QIntValidator(1, 9999, this));
    ui->inputEndVertexDel->setValidator(new QIntValidator(1, 9999, this));
}

MainWindow::~MainWindow()
{
    delete ui;
}

vector<vector<int>> rightToIncidence(const vector<vector<int>>& right) {
    if (right.empty()) return {};

    // Определяем количество вершин (макс индекс в right)
    int maxVertex = 0;
    for (const auto& row : right) {
        for (int v : row) {
            if (v > maxVertex) maxVertex = v;
        }
    }
    int n = maxVertex; // количество вершин
    int m = right.size(); // количество дуг = строк в правой инциденции

    vector<vector<int>> incidence(n, vector<int>(m, 0));

    for (int j = 0; j < m; ++j) {
        const auto& row = right[j];
        if (row.size() < 2) continue; // нет дуг

        int from = row[0] - 1; // начало дуги (приводим к 0-индексации)
        incidence[from][j] = 1;

        for (size_t k = 1; k < row.size(); ++k) {
            int to = row[k] - 1; // конец дуги
            incidence[to][j] = -1;
        }
    }

    return incidence;
}

void MainWindow::on_btnGenerate_clicked()
{
    int randomLen;
    int randomVal;
    int randomSize = QRandomGenerator::global()->bounded(3, 8);
    vector<vector<int>> newMass(randomSize, vector<int>());
    for(int i = 0; i < randomSize; i++){
        randomLen = QRandomGenerator::global()->bounded(1, randomSize - 1);
        for(int j = 0; j < randomLen; j++){
            if(j == 0){
                newMass[i].push_back(i + 1);
            }
            while(true){
                randomVal = QRandomGenerator::global()->bounded(1, randomSize);
                if(!multiGraph){
                    if(std::find(newMass[i].begin(), newMass[i].end(), randomVal) == newMass[i].end()){
                        break;
                    }
                }
                else
                    break;
            }


            newMass[i].push_back(randomVal);
            if(randomLen != 1){
                if(randomLen > randomLen / 2)
                    break;
            }
        }
    }
    auto incidence = rightToIncidence(newMass);

    gm = GMatrixI(incidence, randomSize, incidence[0].size());
    MainWindow::PrintMatrixI();
    MainWindow::PrintV();
}


void MainWindow::on_btnCountVertex_clicked()
{
    if(ui->inputCountVertex->text().isEmpty()){
        return;
    }
    bool ok;
    GMatrixI g_new = GMatrixI((ui->inputCountVertex->text()).toInt(&ok));
    gm = g_new;

    MainWindow::PrintMatrixI();
    MainWindow::PrintV();
}

void MainWindow::PrintG_r(){
    if(gm.getMassGR().size() == 0)
        return;
    ui->textRightG->clear();
    vector<vector<int>> sort_gm = gm.getMassGR();
    // Сортировка по первому элементу (по возрастанию)
    sort(sort_gm.begin(), sort_gm.end(),
         [](const vector<int>& a, const vector<int>& b) {
             return a[0] < b[0];
         });
    for(int i = 0; i < sort_gm.size(); i++){
        sort(sort_gm[i].begin(), sort_gm[i].end());
    }
    gm.setMassGR(sort_gm);

    QString temp = "";
    qDebug() << QString::number(gm.getCountVertex());
    for(int i = 0; i < gm.getMassGR().size(); i++){
        for(int j = 0; j < gm.getMassGR()[i].size(); j++){
            if(j == 0){
                temp += "G(";
            }
            temp += QString::number(gm.getMassGR()[i][j]);
            if(j == 0){
                temp += ")={";
            }
            else {
                if(j != gm.getMassGR()[i].size() - 1){
                    temp += ",";
                }
            }
        }
        temp += "}";
        qDebug() << temp;
        ui->textRightG->append(temp);
        temp = "";
    }
}

void MainWindow::PrintV(){
    //Построение уровней
    QString res = QString::fromStdString(gm.ToLevelV());
    ui->textLevel->clear();
    ui->textLevel->append(res);

    if(gm.ToLevelV() == "Граф содержит контур! Невозможно построить иерархию."){
        ui->textRightG->clear();
        ui->textRightG->append("Граф содержит контур! Невозможно построить множество по новому графу.");
        return;
    }

    //Вызов метода отрисовки множества правых инциденций
    MainWindow::PrintG_r();
}

void MainWindow::on_btnAddArc_clicked()
{
    qDebug() << "Вызвался метод добавления дуги.";
    bool ok;
    if((ui->inputBegVertex->text()).toInt(&ok) < 1 ||
        (ui->inputEndVertex->text()).toInt(&ok) < 1 ||
        (ui->inputBegVertex->text()).toInt(&ok) > gm.getCountVertex() ||
        (ui->inputEndVertex->text()).toInt(&ok) > gm.getCountVertex()){
        ui->inputBegVertex->clear();
        ui->inputEndVertex->clear();
        return;
    }
    int beg = (ui->inputBegVertex->text()).toInt(&ok);
    int end = (ui->inputEndVertex->text()).toInt(&ok);
    gm.AddLine(beg, end);
    ui->inputBegVertex->clear();
    ui->inputEndVertex->clear();
    MainWindow::PrintMatrixI();
    MainWindow::PrintV();
}


void MainWindow::on_btnDelete_clicked()
{
    bool ok;
    if((ui->inputBegVertexDel->text()).toInt(&ok) < 1 ||
        (ui->inputEndVertexDel->text()).toInt(&ok) < 1 ||
        (ui->inputBegVertexDel->text()).toInt(&ok) > gm.getCountVertex() ||
        (ui->inputEndVertexDel->text()).toInt(&ok) > gm.getCountVertex()){
        ui->inputBegVertexDel->clear();
        ui->inputEndVertexDel->clear();
        qDebug() << "Удаляемая дуга не найдена";
        return;
    }
    bool isError = gm.DeleteLine(
        (ui->inputBegVertexDel->text()).toInt(&ok),
        (ui->inputEndVertexDel->text()).toInt(&ok)
        );
    if(isError){
        qDebug() << "Удаляемая дуга не найдена";
    }
    ui->inputBegVertexDel->clear();
    ui->inputEndVertexDel->clear();
    MainWindow::PrintMatrixI();
    MainWindow::PrintV();
}

void MainWindow::PrintMatrixI(){
    qDebug() << "Вызвался метод отрисовки матрицы инциденций";

    //Создаем новыую таблицу
    ui->tableMatrix->clear();
    ui->tableMatrix->setRowCount(gm.getCountVertex());
    ui->tableMatrix->setColumnCount(gm.getCountLine());

    //Указание ширины столбцов и высоты строк
    // Ширина всех столбцов = 30 пикселей
    for(int i = 0; i < ui->tableMatrix->columnCount(); i++) {
        ui->tableMatrix->setColumnWidth(i, 30);
    }

    // Высота всех строк = 30 пикселей
    for(int i = 0; i < ui->tableMatrix->rowCount(); i++) {
        ui->tableMatrix->setRowHeight(i, 30);
    }

    //Задание навзания строк
    QString str = "";
    for(int i = 0; i < gm.getCountVertex(); i++){
        str += "v" + QString::number(i + 1);
        ui->tableMatrix->setVerticalHeaderItem(i, new QTableWidgetItem(str));
        str = "";
    }
    //Задание названия столбов
    for(int i = 0; i < gm.getCountLine(); i++){
        str += "e" + QString::number(i + 1);
        ui->tableMatrix->setHorizontalHeaderItem(i, new QTableWidgetItem(str));
        str = "";
    }

    //Заполняем её ячейки значениями
    for(int i = 0; i < gm.getCountVertex(); i++){
        for(int j = 0; j < gm.getCountLine(); j++){
            QTableWidgetItem *item = new QTableWidgetItem(QString::number(gm.getMass()[i][j]));
            ui->tableMatrix->setItem(i, j, item);
        }
    }
}


void MainWindow::on_btnMultiG_toggled(bool checked)
{
    if(checked){
        multiGraph = true;
    }
    else
        multiGraph = false;
}

