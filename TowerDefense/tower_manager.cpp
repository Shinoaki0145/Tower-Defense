#include"tower_manager.h"


Direction TManager::intToDir(int x) {
	if (x >= 0 && x <= 7) {
		switch (x) {
		case 0:
			return NORTH;
		case 1:
			return NORTH_EAST;
		case 2:
			return EAST;
		case 3:
			return SOUTH_EAST;
		case 4:
			return SOUTH;
		case 5:
			return SOUTH_WEST;
		case 6:
			return WEST;
		case 7:
			return NORTH_WEST;
		}
	}

	return NORTH;
}

bool TManager::checkPlacing(Point pos, const vector<Point>& epath) {
	// check if collides with other towers
	Point bottomRight{ pos.getX() + 32, pos.getY() + 32};
	for (int i = 0; i < placed_towers.size(); ++i)
	{
		Point p = placed_towers[i].getPos(), q{p.getX() + 32, p.getY() + 32};
		if (pos.checkRectCollide(bottomRight, p, q))
		{
			return false;
		}
	}

	// check if collides with enemy's path
	for (int i = 0; i < epath.size(); ++i)
	{
		Point p = epath[i], q{ p.getX() + 24, p.getY() + 24};
		if (pos.checkRectCollide(bottomRight, p, q))
		{
			return false;
		}
	}

	if (unplaced_towers.empty()) {
		return false;
	}

	return true;
}

void TManager::placeTower(Point pos) {
	// Steps to place tower
	Tower& towerToPlace = unplaced_towers.back();
	towerToPlace.setPos(pos);
	placed_towers.push_back(towerToPlace);
	unplaced_towers.pop_back();
}


void TManager::moveTower(Point oldPos, Point newPos, const vector<Point>& epath)
{
	// Check if this place has tower
	auto it = placed_towers.begin();
	for (; it != placed_towers.end(); ++it)
	{
		if (oldPos == it->getPos())
			break;
	}
	if (it == placed_towers.end())
	{
		return;
	}
	// Check if new coordinate has tower
	for (int i = 0; i < placed_towers.size(); ++i)
	{
		if (newPos == placed_towers[i].getPos())
		{
			return;
		}
	}

	// Check if new position is in enemy's path
	for (int i = 0; i < epath.size(); ++i)
	{
		if (newPos == epath[i])
		{
			return;
		}
	}
	it->setPos(newPos);
}

void TManager::adjustDirection(Point pos) {
	for (int i = 0; i < placed_towers.size(); i++)
		if (pos == placed_towers[i].getPos()) {
			Tower t = placed_towers[i];
			vector<vector<int>> saved;
			int x = pos.getX(), y = pos.getY();
			int c, ex, highlight = 0;
			while (true) {
				Console::createSavedBuffer(saved, x, y, 64, 64);
				t.setDirection(intToDir(highlight));
				t.drawTower();

				c = _getch();
				if (c != 0 && c != 224) {
					if (c == KEY_ENTER) {
						Sound::playSoundEnter();
						placed_towers[i].setDirection(intToDir(highlight));

						break;
					}
				}
				else {
					switch (ex = _getch())
					{
					case KEY_LEFT:
						highlight--;
						break;
					case KEY_RIGHT:
						highlight++;
						break;
					default:
						break;
					}
				}

				// Check highlight out of range
				if (highlight < 0)
					highlight = 7;
				else if (highlight > 7)
					highlight = 0;

				Console::writeFromSavedBuffer(saved, x, y);
			}
		}
}

int TManager::sellTower() {
	vector<vector<int>> saved;
	Console::createSavedBuffer(saved, 125, 75, 250, 20);
	
	UI::drawWord("SELLING TOWER", 125, 75);
	Console::printScreen();
	Sleep(1000);

	Console::writeFromSavedBuffer(saved, 125, 75);
	Console::printScreen();

	int income = 0;

	int c, ex; 
	int highlight = 0, nHighlights;
	while (!placed_towers.empty()) {
		nHighlights = placed_towers.size();

		c = _getch();
		if (c != 0 && c != 224) {
			if (c == KEY_ENTER) {
				Tower t = placed_towers[highlight];
				income += t.getCost();
				placed_towers.erase(placed_towers.begin() + highlight);

				// Delete tower from map
				int x = t.getPos().getX(), y = t.getPos().getY();
				Console::writeFromSavedBuffer(Console::createSavedFrom(tower_buffers, x, y, 64, 64), x, y);
				Console::printScreen();
			}
			else if (c == KEY_ESCAPE) {
				break;
			}
		}
		else {
			switch (ex = _getch())
			{
			case KEY_LEFT:
				highlight--;
				break;
			case KEY_RIGHT:
				highlight++;
				break;
			default:
				break;
			}
		}

		// Check highlight out of range
		if (highlight < 0)
			highlight = nHighlights - 1;
		else if (highlight == nHighlights)
			highlight = 0;
	}

	return income;
}