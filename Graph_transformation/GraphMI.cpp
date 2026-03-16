#include<iostream>
#include<vector>
#include<string>
#include"GraphMI.h"
#include<algorithm>
#include <sstream>
#include <queue>
#include <map>
using namespace std;

GMatrixI::GMatrixI(vector<vector<int>>& input_mass, int input_count_vertex, int input_count_line) : mass(input_mass), count_vertex(input_count_vertex), count_line(input_count_line){}
GMatrixI::GMatrixI(int input_count_vertex) : count_vertex(input_count_vertex) {
    for (int i = 0; i < count_vertex; i++) {
        mass.push_back(vector<int>());
    }
}
void GMatrixI::AddLine(int beg, int end) {
    //Проверка на повторение
    for(int i = 0; i < mass[0].size(); i++){
        if(mass[beg - 1][i] == 1 && mass[end - 1][i] == -1)
            return;
    }
    //Добавление
    for(int i = 0; i < mass.size(); i++){
        if(i == beg - 1){
            mass[i].push_back(1);
        }
        else if(i == end - 1){
            mass[i].push_back(-1);
        }
        else
            mass[i].push_back(0);
    }
    count_line++;
}
bool GMatrixI::DeleteLine(int beg, int end){
    for(int i = 0; i < mass[0].size(); i++){
        if(mass[beg - 1][i] == 1 && mass[end - 1][i] == -1){
            for(int j = 0; j < mass.size(); j++){
                mass[j].erase(mass[j].begin() + i);
            }
            count_line--;
            return true;
        }
    }
    return false;
}
int GMatrixI::getCountLine(){
    return count_line;
}

vector<vector<int>> GMatrixI::getMassGR(){
    return mass_gr;
}



GMatrixI& GMatrixI::operator=(const GMatrixI& other) {
    if (this != &other) {
        mass = other.mass;
        count_vertex = other.count_vertex;
        count_line = other.count_line;
    }
    return *this;
}
vector<vector<int>> GMatrixI::getMass() {
    return mass;
}
int GMatrixI::getCountVertex() {
    return count_vertex;
}
void GMatrixI::setMass(vector<vector<int>> massInput) {
    mass = massInput;
}
void GMatrixI::setCountVertex(int count) {
    count_vertex = count;
}
void GMatrixI::setMassGR(vector<vector<int>> massInput){
    mass_gr = massInput;
}

string GMatrixI::ToLevelV() {
    if (mass.empty()) {
        return "";
    }

    // Очищаем mass_gr для нового графа
    mass_gr.clear();

    // Если граф пуст, возвращаем пустую строку
    if (count_vertex == 0) return "";

    // Создаем копию матрицы инцидентности для работы
    vector<vector<int>> temp_mass = mass;

    // Вектор для хранения уровня каждой вершины (индекс - старая вершина (0-based))
    vector<int> vertex_level(count_vertex, -1);

    // Счетчик назначенных вершин
    int assigned_count = 0;
    int current_level = 1;

    // Пока не назначили все вершины
    while (assigned_count < count_vertex) {
        // Вектор для хранения вершин текущего уровня
        vector<int> current_level_vertices;

        // Проходим по всем вершинам
        for (int v = 0; v < count_vertex; v++) {
            // Если вершина уже имеет уровень, пропускаем
            if (vertex_level[v] != -1) continue;

            // Проверяем, есть ли у вершины входящие дуги
            bool has_incoming = false;

            // Проходим по всем дугам (столбцам)
            for (int edge = 0; edge < count_line; edge++) {
                // Если в этой дуге вершина v является концом (-1)
                if (temp_mass[v][edge] == -1) {
                    has_incoming = true;
                    break;
                }
            }

            // Если нет входящих дуг, добавляем вершину в текущий уровень
            if (!has_incoming) {
                current_level_vertices.push_back(v);
            }
        }

        // Если не нашли вершин без входящих дуг, но вершины ещё остались - значит есть контур
        if (current_level_vertices.empty()) {
            mass_gr.clear();
            return "Граф содержит контур! Невозможно построить иерархию.";
        }

        // Назначаем уровень найденным вершинам
        for (int v : current_level_vertices) {
            vertex_level[v] = current_level;
            assigned_count++;
        }

        // Удаляем исходящие дуги из найденных вершин
        for (int v : current_level_vertices) {
            for (int edge = 0; edge < count_line; edge++) {
                // Если вершина v является началом дуги (+1)
                if (temp_mass[v][edge] == 1) {
                    // Находим конец этой дуги
                    for (int target = 0; target < count_vertex; target++) {
                        if (temp_mass[target][edge] == -1) {
                            // "Удаляем" дугу, обнуляя её в матрице
                            temp_mass[v][edge] = 0;
                            temp_mass[target][edge] = 0;
                            break;
                        }
                    }
                }
            }
        }

        current_level++;
    }

    // Группируем вершины по уровням
    map<int, vector<int>> levels;
    for (int v = 0; v < count_vertex; v++) {
        levels[vertex_level[v]].push_back(v);
    }

    // Создаем новую нумерацию вершин (от 1 до count_vertex)
    vector<int> new_number(count_vertex, 0);
    int new_num = 1;

    // Сначала нумеруем вершины по уровням (сначала уровень 0, потом 1 и т.д.)
    for (int level = 1; level < current_level; level++) {
        for (int v : levels[level]) {
            new_number[v] = new_num++;
        }
    }

    // Заполняем mass_gr для нового графа
    // Для каждой вершины (по старой нумерации)
    for (int v = 0; v < count_vertex; v++) {
        vector<int> row;
        // Добавляем новое имя вершины
        row.push_back(new_number[v]);

        // Ищем все дуги, где v является началом (+1)
        for (int edge = 0; edge < count_line; edge++) {
            if (mass[v][edge] == 1) {
                // Находим конец дуги
                for (int target = 0; target < count_vertex; target++) {
                    if (mass[target][edge] == -1) {
                        // Добавляем в строку новое имя целевой вершины
                        row.push_back(new_number[target]);
                        break;
                    }
                }
            }
        }

        // Если у вершины есть исходящие дуги, добавляем строку в mass_gr
        if (row.size() > 1) {
            mass_gr.push_back(row);
        }
    }

    // Формируем строку с результатом
    stringstream result;
    for (int level = 1; level < current_level; level++) {
        result << "Уровень " << level << ": ";

        vector<int> level_vertices = levels[level];
        for (size_t i = 0; i < level_vertices.size(); i++) {
            int old_v = level_vertices[i];
            int new_v = new_number[old_v];

            result << new_v << " (" << old_v + 1 << ")";

            if (i < level_vertices.size() - 1) {
                result << ", ";
            }
        }

        result << "\n";
    }

    return result.str();
}
