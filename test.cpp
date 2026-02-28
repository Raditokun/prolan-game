#include "graphics.h"
#include "stdlib.h"
#include "time.h"
#include "stdio.h"
#include <vector>
#include <string>
#include <iostream>
#include "SpriteLoader.h"

using namespace std;

class Sprite {
private:
	vector<void*> frames;
	vector<void*> masks;
	int frameCount;
	int currentFrame;
	int x, y;

public:
	Sprite() : frameCount(0), currentFrame(0), x(0), y(0) {}
	void Load(const string& spriteFile, const string& maskFile, int numFrames) {
		SpriteLoader spriteLoader;
		frames = spriteLoader.LoadStrip(spriteFile, numFrames);

		SpriteLoader maskLoader;
		masks = maskLoader.LoadStrip(maskFile, numFrames);

		frameCount = numFrames;
		currentFrame = 0;
	}

	void SetPosition(int newX, int newY) {
		x = newX;
		y = newY;
	}

	void Move(int dx, int dy) {
		x += dx;
		y += dy;
	}
	void NextFrame() {
		currentFrame = (currentFrame + 1) % frameCount;
	}
	

	void Draw() {
		putimage(x, y, masks[currentFrame], AND_PUT);
		putimage(x, y, frames[currentFrame], OR_PUT);
	}

	int GetX() const { return x; }
	int GetY() const { return y; }

	void Free() {
		SpriteLoader::Free(frames);
		SpriteLoader::Free(masks);
	}

    
};

class Player {
private:
	std::string name;
	int hp;
	int maxHp;
	Sprite sprite;

public:
	Player() : hp(0), maxHp(0) {}

	void Init(const std::string& playerName, int health) {
		name = playerName;
		hp = health;
		maxHp = health;
	}

	void LoadSprite(const std::string& spriteFile, const std::string& maskFile, int numFrames) {
		sprite.Load(spriteFile, maskFile, numFrames);
	}

	void SetPosition(int x, int y) { sprite.SetPosition(x, y); }
	void Move(int dx, int dy) { sprite.Move(dx, dy); }

	void Update() {
		sprite.NextFrame();
	}

	void Draw() {
		sprite.Draw();

		char hpText[50];
		sprintf(hpText, "%s HP: %d/%d", name.c_str(), hp, maxHp);
		setcolor(WHITE);
		outtextxy(50, 500, hpText);
	}

	void TakeDamage(int damage) { hp -= damage; if (hp < 0) hp = 0; }
	bool IsAlive() const { return hp > 0; }
	int GetHp() const { return hp; }

	void Free() { sprite.Free(); }
};

class Game {
private:
	int screenWidth;
	int screenHeight;
	int page;
	bool running;
	Player player;

public:
	Game() : screenWidth(1280), screenHeight(720), page(0), running(true) {}

	void Init() {
		player.Init("Hero", 100);
		player.LoadSprite("sprite_down.bmp", "sprite_down_mask.bmp", 4);
		player.SetPosition(590, 310);

		initwindow(screenWidth, screenHeight, "Slay The Anomaly", 0, 0, true, true);
	}

	void HandleInput() {
		if (kbhit()) {
			char key = getch();
			switch (key) {
			case 'w': player.Move(0, -5); break;
			case 's': player.Move(0, 5);  break;
			case 'a': player.Move(-5, 0); break;
			case 'd': player.Move(5, 0);  break;
			case 27:  running = false;     break;
			}
		}
	}

	void Update() {
		player.Update();
	}

	void Draw() {
		setactivepage(1 - page);
		cleardevice();

		player.Draw();

		setvisualpage(1 - page);
		page = 1 - page;
	}

	void Run() {
		while (running) {
			HandleInput();
			Update();
			Draw();
			delay(100);
		}
	}

	void Cleanup() {
		player.Free();
		closegraph();
	}
};


int main() {

	Game game;
	game.Init();
	game.Run();
	game.Cleanup();
	return 0;

}