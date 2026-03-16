#ifndef GRAPHMI_H
#define GRAPHMI_H
#include<iostream>
#include<vector>
#include<string>
using namespace std;
class GMatrixI {
private:
    vector<vector<int>> mass;
    int count_vertex = 0;
    int count_line = 0;
    vector<vector<int>> mass_gr;
public:
    GMatrixI(vector<vector<int>>& input_mass, int input_count_vertex, int input_count_line);
    GMatrixI(int input_count_vertex);
    GMatrixI& operator=(const GMatrixI& other);

    void AddLine(int beg, int end);
    bool DeleteLine(int beg, int end);
    string ToLevelV();


    vector<vector<int>> getMass();
    vector<vector<int>> getMassGR();
    int getCountVertex();
    int getCountLine();
    void setMass(vector<vector<int>> massInput);
    void setMassGR(vector<vector<int>> massInput);
    void setCountVertex(int count);
};
#endif // GRAPHMI_H
