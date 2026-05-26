#include "console.h"
#include "map.h"

Map::Map() {
	map_type = "leaf";
	height = 214;
	width = 474;
	C.resize(height);
	for (int i = 0; i < height; i++)
		C[i].resize(width);

	top_left_corner = { 0, 32 };
	center = { top_left_corner.getX() + width / 2, top_left_corner.getY() + height / 2};
	for (int i = 0; i < height; i++)
		for (int j = 0; j < width; j++)
			C[i][j] = ' ';
}

int Map::getHeight() {
	return height;
}

int Map::getWidth() {
	return width;
}

Point Map::getTopLeftCorner() {
	return top_left_corner;
}

Point Map::getCenter() {
	return center;
}

HomeBase& Map::getBase() {
	return hbase;
}

string Map::getMapType() {
	return map_type;
}

void Map::setMapType(const string& type) {
	map_type = type;
}

void Map::displayMap(const string& map_file) {
	UI::drawBG(map_file, top_left_corner.getX(), top_left_corner.getY());

	if (getMapType() == "leaf"){
		hbase.setPos({ 391, 92}); // leaf
	}
	else if (getMapType() == "aqua"){
		hbase.setPos({ 393, 94}); // aqua
	}
	else if (getMapType() == "fire") {

	}

	if (getMapType() != "fire")
		hbase.drawHome(map_type);
}

void Map::loadMatrixC(TManager& tManager, Wave& wave) {
	for (int i = 0; i < tManager.placed_towers.size(); ++i)
		C[tManager.placed_towers[i].getPos().getY()][tManager.placed_towers[i].getPos().getX()] = 'T';
	for (int i = 0; i < wave.totalEnemy.size(); ++i)
		C[wave.totalEnemy[i].getPos().getY()][wave.totalEnemy[i].getPos().getX()] = 'E';
}