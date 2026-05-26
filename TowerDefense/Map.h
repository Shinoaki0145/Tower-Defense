#pragma once

#include "tower_manager.h"
#include "wave.h"
#include "homebase.h"
#include "UI.h"

using namespace std;

class Map {
	string map_type;
	int height, width;
	Point top_left_corner, center;
	vector<vector<char>> C;
	HomeBase hbase;
public:
	Map();
	~Map() {}

	int getHeight();
	int getWidth();
	Point getTopLeftCorner();
	Point getCenter();
	HomeBase& getBase();
	string getMapType();

	void setMapType(const string&);
	void loadMatrixC(TManager& tManager, Wave& wave);
	void displayMap(const string&);
};
