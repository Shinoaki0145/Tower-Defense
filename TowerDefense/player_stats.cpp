#include "player_stats.h"

PlayerStats::PlayerStats() {
	money = 500;
	scores = 0;
}

PlayerStats::PlayerStats(const string& s, int m, int p) {
	name = s;
	money = m;
	scores = p;
}

int PlayerStats::getPlayerMoney() {
	return money;
}

int PlayerStats::getPlayerScore() {
	return scores;
}

string PlayerStats::getName() {
	return name;
}

void PlayerStats::setPlayerMoney(int m) {
	if (m > 0)
		money = m;
}

void PlayerStats::setPlayerScore(int s) {
	if (s > 0)
		scores = s;
}

void PlayerStats::setPlayerName(const string& new_name) {
	name = new_name;
}

void PlayerStats::displayLevel(int _level) {
	int tmp = _level;
	string s = to_string(tmp);
	string image = "./data/Number/";
	string image1 = "./data/Alphabet/";
	string sss = "LVL";
	for (int i = 0; i < 3; i++) {
		string ss1;
		ss1 += image1 + sss[i] + "_1.png";
		UI::drawBG(ss1, 190 + i * 15 - 20 + 20, 10);
	}
	UI::drawBG("./data/Punctuation/2cham_1.png", 190 + 20 + 15 * 3 + 10 - 20 - 5, 10);
	for (int i = 0; i < s.length(); i++) {
		string ss;
		ss += image + s[s.length() - 1 - i] + "_2.png";
		UI::drawBG(ss, i * 10 + 190 + 20 + 15 * 3 + 10 - 20 + 10 - 5, 10);
	}
	Console::printScreen();
}

void PlayerStats::displayScore() {
	string s = to_string(scores);
	string image = "./data/Number/";
	string image1 = "./data/Alphabet/";
	string tmp = "SCO";
	for (int i = 0; i < 3; i++) {
		string s1;
		s1 += image1 + tmp[i] + "_1.png";
		UI::drawBG(s1, i * 15 + 140 - 20 - 20, 10);
	}
	UI::drawBG("./data/Punctuation/2cham_1.png", 140 + 3 * 15 - 20 - 20 + 5, 10);
	for (int i = 0; i < s.length(); i++) {
		string ss;
		ss += image + s[i] + "_2.png";
		UI::drawBG(ss, 140 + 3 * 15 - 20 - 20 + 10 + 10 + i * 5 - 5, 10);
	}
	Console::printScreen();
}

void PlayerStats::displayMoney() {
	string image = "./data/Number/";
	string s = to_string(money);
	string image1 = "./data/Alphabet/";
	string tmp = "MNY";
	for (int i = 0; i < 3; i++) {
		string s1;
		s1 += image1 + tmp[i] + "_1.png";
		UI::drawBG(s1, i * 15 + 280 - 30 + 10 + 10, 10);
	}
	UI::drawBG("./data/Punctuation/2cham_1.png", 280 + 3 * 15 + 5 - 30 + 10 + 10, 10);
	for (int i = 0; i < s.length(); i++) {
		string ss;
		ss += image + s[i] + "_2.png";
		UI::drawBG(ss, i * 15 + 280 + 3 * 15 + 5 + 5 - 30 + 5 + 10 + 10, 10);
	}
	Console::printScreen();
}

void PlayerStats::displayName() {
	string image = "./data/Alphabet/";
	string image1 = "./data/Alphabet/";
	string tmp = "NAME";

	int size = name.length();
	if (name.length() > 5) {
		size = 5;
	}
	for (int i = 0; i < size; i++) {
		char s = name[i];
		s = toupper(s);
		string ss;
		ss += image + s + "_2.png";
		UI::drawBG(ss, i * 15 + 10, 10);
	}
	Console::printScreen();
}

void PlayerStats::displayStatsBar(const string& map_name) {
	string image = "./data/Stats/";
	string ss;
	ss += image + "stats_bar_" + map_name + ".png";
	UI::drawBG(ss, 0, 0);
	Console::printScreen();
}