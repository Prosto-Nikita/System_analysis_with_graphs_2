#include<iostream>
#include<vector>
#include<string>
#include "GraphT.h"
using namespace std;
int main() {
	vector<vector<int>> test_mass{
		{1, 2, 6},
		{2, 3},
		{3},
		{4, 1},
		{5},
		{6, 2, 4, 5}
	};
	GRight gr(test_mass, 6);
	int** massA = gr.ToAGraph();
	for (int i = 0; i < 6; i++) {
		for (int j = 0; j < 6; j++) {
			cout << massA[i][j] << " ";
		}
		cout << endl;
	}
	cout << endl << endl;
	vector<vector<int>> GLeft;
	GLeft = gr.ToGLeft();
	for (int i = 0; i < GLeft.size(); i++) {
		for (int j = 0; j < GLeft[i].size(); j++) {
			cout << GLeft[i][j] << " ";
		}
		cout << endl;
	}
}