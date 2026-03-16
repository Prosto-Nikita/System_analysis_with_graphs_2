#include<iostream>
#include<vector>
#include<string>
#include"GraphT.h"
#include<algorithm>
using namespace std;

GRight::GRight(vector<vector<int>>& input_mass, int input_count_vertex) : mass(input_mass), count_vertex(input_count_vertex) {}
GRight::GRight(int input_count_vertex) : count_vertex(input_count_vertex) {
    for (int i = 0; i < count_vertex; i++) {
        mass.push_back(vector<int>(1, i + 1));
    }
}
void GRight::AddLine(int beg, int end, bool multi = false) {
    if(!multi){
        if(find(mass[beg - 1].begin(), mass[beg - 1].end(), end) != mass[beg - 1].end()){
            return;
        }
    }
    mass[beg - 1].push_back(end);
}
bool GRight::DeleteLine(int beg, int end){
    for (int i = 0; i < mass.size(); i++) {
        if(mass[i][0] == beg){
            auto it = find(mass[i].begin() + 1, mass[i].end(), end);
            if(it != mass[i].end()){
                mass[i].erase(it);
                return true;
            }
            else
                return false;
        }
    }
    return false;
}
GRight& GRight::operator=(const GRight& other) {
    if (this != &other) {
        mass = other.mass;
        count_vertex = other.count_vertex;
    }
    return *this;
}
vector<vector<int>> GRight::getMass() {
    return mass;
}
int GRight::getCountVertex() {
    return count_vertex;
}
void GRight::setMass(vector<vector<int>> massInput) {
    mass = massInput;
}
void GRight::setCountVertex(int count) {
    count_vertex = count;
}

int** GRight::ToAGraph() {
    if (mass.empty()) {
        cout << "Ошибка! Исходное множество правых инциденций пусто." << endl;
        return nullptr;
    }

    //Выделение двумерного массива для матрицы смежности
    int** mass_A = new int* [count_vertex];
    for (int i = 0; i < count_vertex; i++) {
        mass_A[i] = new int[count_vertex];
    }

    //Зполнение её нулями
    for (int i = 0; i < count_vertex; i++) {
        for (int j = 0; j < count_vertex; j++) {
            mass_A[i][j] = 0;
        }
    }

    //Выставление единиц (или больше) в требуемых местах
    int vertex_L = 0;
    for (int i = 0; i < mass.size(); i++) {
        for (int j = 0; j < mass[i].size(); j++) {
            if (j == 0) {
                vertex_L = mass[i][0];
                continue;
            }
            mass_A[vertex_L - 1][mass[i][j] - 1] += 1;
        }
    }

    return mass_A;
}

vector<vector<int>> GRight::ToGLeft() {
    //Создание итогового двумерного массива
    vector<vector<int>> result(count_vertex);
    //Заполнение первого столбца вершинами от 1 до n
    for (int i = 0; i < mass.size(); i++) {
        result[i].push_back(mass[i][0]);
    }
    //Добавление остальных вершин
    for (int i = 0; i < mass.size(); i++) {
        for (int j = 0; j < mass[i].size(); j++) {
            if (j == 0) {
                continue;
            }
            result[mass[i][j] - 1].push_back(i + 1);
        }
    }
    return result;
}
