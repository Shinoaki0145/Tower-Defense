#include "sound.h"

bool Sound::button = true;

bool Sound::getButton() {
	return button;
}

void Sound::setButton() {
	if (button == true) {
		button = false;
		return;
	}
	else {
		button = true;
		return;
	}
}

void Sound::playSoundMenu() {
	if (button) {
		string command = "start /B powershell -Command \"while ($true) { $player = New-Object Media.SoundPlayer 'data/Sound/menu.wav'; $player.PlaySync(); Start-Sleep -Milliseconds 47 }\"";

		system(command.c_str());
	}
}

void Sound::playSoundLeaderboard() {
	if (button) {
		string command = "start /B powershell -Command \"while ($true) { $player = New-Object Media.SoundPlayer 'data/Sound/army.wav'; $player.PlaySync(); Start-Sleep -Milliseconds 28 }\"";

		system(command.c_str());
	}
}

void Sound::playSoundChooseMap() {
	if (button) {
		string command = "start /B powershell -Command \"while ($true) { $player = New-Object Media.SoundPlayer 'data/Sound/menuOrGamePlay.wav'; $player.PlaySync(); Start-Sleep -Milliseconds 117 }\"";
		system(command.c_str());
	}
}

void Sound::playSoundEnter(){
	if (button) {
		string command = "start /B powershell -Command \"$player = New-Object Media.SoundPlayer 'data/Sound/are you sure.wav'; $player.Play(); $player.Play(); Start-Sleep -Seconds 1\"";

		system(command.c_str());
	}
}

void Sound::playSoundGameOver() {
	if (button) {
		string command = "start /B powershell -Command \"$player = New-Object Media.SoundPlayer 'data/Sound/gameover.wav'; $player.Play(); Start-Sleep -Seconds 9\"";

		system(command.c_str());
	}
}

void Sound::playSoundWinGame() {
	if (button) {
		string command = "start /B powershell -Command \"$player = New-Object Media.SoundPlayer 'data/Sound/win.wav'; $player.Play(); Start-Sleep -Seconds 2\"";

		system(command.c_str());
	}
}

void Sound::playSoundEnemy() {
	if (button) {
		string command = "start /B powershell -Command \"$player = New-Object Media.SoundPlayer 'data/Sound/monster.wav'; $player.Play(); Start-Sleep -Seconds 2\"";
		system(command.c_str());
	}
}

void Sound::playSoundBoss() {
	if(button) {
		string command = "start /B powershell -Command \"$player = New-Object Media.SoundPlayer 'data/Sound/Boss.wav'; $player.Play(); Start-Sleep -Seconds 41\"";

		system(command.c_str());
	}
}

void Sound::playSoundBasicGun() {
	if (button) {
		string command = "start /B powershell -Command \"$player = New-Object Media.SoundPlayer 'data/Sound/cg1.wav'; $player.Play(); Start-Sleep -Seconds 1\"";

		system(command.c_str());
	}
}

void Sound::playSoundExpGun() {
	if (button) {
		string command = "start /B powershell -Command \"$player = New-Object Media.SoundPlayer 'data/Sound/pistol.wav'; $player.Play(); Start-Sleep -Seconds 1\"";

		system(command.c_str());
	}
}

void Sound::playSoundSlowGun() {
	if (button) {
		string command = "start /B powershell -Command \"$player = New-Object Media.SoundPlayer 'data/Sound/rifle.wav'; $player.Play(); Start-Sleep -Seconds 2\"";

		system(command.c_str());
	}
}

void Sound::playSoundPoisonGun() {
	if (button) {
		string command = "start /B powershell -Command \"$player = New-Object Media.SoundPlayer 'data/Sound/shotgun.wav'; $player.Play(); Start-Sleep -Seconds 2\"";

		system(command.c_str());
	}
}

void Sound::playSoundDestroyBase() {
	if (button) {
		string command = "start /B powershell -Command \"$player = New-Object Media.SoundPlayer 'data/Sound/8bit_bomb_explosion.wav'; $player.Play(); Start-Sleep -Seconds 1\"";

		system(command.c_str());
	}
}

void Sound::playSoundCoin() {
	if (button) {
		string command = "start /B powershell -Command \"$player = New-Object Media.SoundPlayer 'data/Sound/snd_purchase.wav'; $player.Play(); Start-Sleep -Seconds 1\"";

		system(command.c_str());
	}
}

void Sound::playSoundError() {
	if (button) {
		string command = "start /B powershell -Command \"$player = New-Object Media.SoundPlayer 'data/Sound/error.wav'; $player.Play(); Start-Sleep -Seconds 1\"";

		system(command.c_str());
	}
}

void Sound::playSoundMoveButton() {
	if (button) {
		string command = "start /B powershell -Command \"$player = New-Object Media.SoundPlayer 'data/Sound/movebutton.wav'; $player.Play(); Start-Sleep -Seconds 1\"";

		system(command.c_str());
	}
}

void Sound::stopSound(const string& processName) {
	string command = "powershell -Command \"Get-Process | Where-Object { $_.ProcessName -like '" + processName + "' } | Stop-Process -Force\"";

	system(command.c_str());
}


