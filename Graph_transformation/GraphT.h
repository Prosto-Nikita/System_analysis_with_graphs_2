#ifndef GRAPHT_H
#define GRAPHT_H

#include<iostream>
#include<vector>
#include<string>
using namespace std;
class GRight {
private:
    vector<vector<int>> mass;
    int count_vertex = 0;
public:
    GRight(vector<vector<int>>& input_mass, int input_count_vertex);
    GRight(int input_count_vertex);
    GRight& operator=(const GRight& other);

    void AddLine(int beg, int end, bool multi);
    bool DeleteLine(int beg, int end);
    int** ToAGraph();
    vector<vector<int>> ToGLeft();

    vector<vector<int>> getMass();
    int getCountVertex();
    void setMass(vector<vector<int>> massInput);
    void setCountVertex(int count);
};
#endif
