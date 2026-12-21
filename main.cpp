#include <Ctrl/Lib/CtrlLib.h>
#include <cmath>
#include <MindCore/GameCore.h>

using namespace Upp;

namespace {

enum class Area { City, Cafeteria, Lab };
enum class Screen { Title, Playing };

struct Player {
	double x = 2.5;
	double y = 8.5;
	double vx = 0;
	double vy = 0;
	double jump = 0;
	double jump_time = 0;
};

const int MAP_W = 36;
const int MAP_H = 20;
const int TILE = 44;

Vector<String> MakeMap(Area area)
{
	Vector<String> m;
	for(int y = 0; y < MAP_H; ++y) {
		String row;
		for(int x = 0; x < MAP_W; ++x)
			row.Cat('.');
		m.Add(row);
	}
	auto put = [&](int x, int y, char c) {
		if(x >= 0 && x < MAP_W && y >= 0 && y < MAP_H)
			m[y].Set(x, c);
	};
	for(int x = 0; x < MAP_W; ++x) { put(x, 0, 'F'); put(x, MAP_H - 1, 'F'); }
	for(int y = 0; y < MAP_H; ++y) { put(0, y, 'F'); put(MAP_W - 1, y, 'F'); }

	if(area == Area::City) {
		for(int x = 7; x < 12; ++x) put(x, 6, 'F');
		for(int x = 15; x < 22; ++x) put(x, 9, 'F');
		for(int y = 4; y < 9; ++y) put(25, y, 'F');
		put(10, 6, 'D'); put(34, 10, 'E');
	}
	else if(area == Area::Cafeteria) {
		for(int x = 8; x < 20; ++x) { put(x, 5, 'F'); put(x, 14, 'F'); }
		put(12, 5, 'D'); put(12, 14, 'D');
		for(int y = 6; y < 14; y += 2) { put(23, y, 'F'); put(24, y, 'F'); }
		for(int y = 5; y < 15; ++y) put(3, y, 'W');
		put(34, 10, 'E');
	}
	else {
		for(int x = 5; x < 17; ++x) put(x, 6, 'F');
		for(int x = 20; x < 30; ++x) put(x, 13, 'F');
		put(9, 6, 'D'); put(15, 6, 'D'); put(22, 13, 'D');
		put(27, 8, 'W'); put(34, 10, 'E');
		// The repeated doorway exposes the upward secret route.
		put(27, 4, '!'); put(28, 4, '!'); put(27, 3, '!'); put(28, 3, 'S');
	}
	return m;
}

class GameWindow : public TopWindow {
	MindTheGame::World world;
	Screen screen = Screen::Title;
	Area area = Area::City;
	Player player;
	Vector<String> map;
	int rotation = 0;
	bool moving = false;
	bool started = false;
	int actions = 0;
	double elapsed = 0;
	String message = "Press any key to start";
	bool used_secret = false;
	bool Key(dword key, int) override;
	void Paint(Draw& w) override;
	void Tick();
	void Action(const char *name);
	bool Solid(int x, int y) const;
	Point ScreenDirection(int dx, int dy) const;
	void SetDirection(int dx, int dy);
	void AdvanceArea();
public:
	GameWindow();
};

GameWindow::GameWindow()
{
	Title("MindTheGame");
	Sizeable().Zoomable();
	SetRect(0, 0, 1920, 1080);
	map = MakeMap(area);
	SetTimeCallback(-20, [=] { Tick(); });
}

bool GameWindow::Solid(int x, int y) const
{
	if(x < 0 || y < 0 || x >= MAP_W || y >= MAP_H) return true;
	char c = map[y][x];
	return c == 'F' || c == 'D';
}

Point GameWindow::ScreenDirection(int dx, int dy) const
{
	for(int i = 0; i < rotation; ++i) { int t = dx; dx = dy; dy = -t; }
	return Point(dx, dy);
}

void GameWindow::SetDirection(int dx, int dy)
{
	Point d = ScreenDirection(dx, dy);
	if(player.jump > 0) {
		// A directional key nudges across the running vector while airborne.
		double side = d.x * -player.vy + d.y * player.vx;
		player.x += side > 0 ? 0.65 : -0.65;
	}
	else {
		double speed = moving ? 4.0 : 1.0;
		player.vx = d.x * speed;
		player.vy = d.y * speed;
		if(moving) Action("Run direction");
		else { player.x += d.x * 0.55; player.y += d.y * 0.55; Action("Step"); }
	}
}

void GameWindow::Action(const char *)
{
	++actions;
}

void GameWindow::AdvanceArea()
{
	if(area == Area::City) area = Area::Cafeteria;
	else if(area == Area::Cafeteria) area = Area::Lab;
	else { message = "Journey complete!"; moving = false; return; }
	map = MakeMap(area);
	player.x = 2.5; player.y = 10.0; player.vx = 0; player.vy = 0;
}

void GameWindow::Tick()
{
	if(screen == Screen::Playing) {
		world.Tick(0.02);
		elapsed = world.elapsed;
		if(moving && (player.vx != 0 || player.vy != 0)) {
			double nx = player.x + player.vx * 0.005;
			double ny = player.y + player.vy * 0.005;
			if(!Solid((int)nx, (int)ny)) { player.x = nx; player.y = ny; }
			else { player.vx *= 0.7; player.vy *= 0.7; }
			if((int)player.x >= MAP_W - 2 && (int)player.y == 10) AdvanceArea();
			if(area == Area::Lab && player.y < 3.5 && player.x > 25 && player.x < 30) {
				used_secret = true;
				screen = Screen::Title;
				message = "A voice says: G01. Press any key to return.";
			}
		}
		if(player.jump > 0) {
			player.jump_time += 0.02;
			if(player.jump_time > player.jump) { player.jump = 0; player.jump_time = 0; }
		}
	}
	Refresh();
}

bool GameWindow::Key(dword key, int)
{
	if(screen == Screen::Title) {
		screen = Screen::Playing; area = Area::City; map = MakeMap(area);
		player = Player(); actions = 0; elapsed = 0; moving = false;
		message = "Arrows move. A run, S/D turn, F jump, Q extend, W stop, E use.";
		Action("Start");
		Refresh();
		return true;
	}
	int dx = 0, dy = 0;
	switch(key) {
	case K_LEFT: dx = -1; break; case K_RIGHT: dx = 1; break;
	case K_UP: dy = -1; break; case K_DOWN: dy = 1; break;
	case 'a': case 'A': world.Apply(MindTheGame::Command::Run); moving = true; if(player.vx == 0 && player.vy == 0) player.vy = -4; Action("Run"); break;
	case 's': case 'S': { double t = player.vx; player.vx = player.vy; player.vy = -t; Action("Turn left"); break; }
	case 'd': case 'D': { double t = player.vx; player.vx = -player.vy; player.vy = t; Action("Turn right"); break; }
	case 'f': case 'F': world.Apply(MindTheGame::Command::Jump); if(player.jump == 0) { player.jump = 0.5; player.jump_time = 0; Action("Jump"); } break;
	case 'q': case 'Q': world.Apply(MindTheGame::Command::ExtendJump); if(player.jump > 0) { player.jump += 0.35; Action("Extend jump"); } break;
	case 'w': case 'W': world.Apply(MindTheGame::Command::Stop); moving = false; player.vx = player.vy = 0; Action("Stop"); break;
	case 'e': case 'E': world.Apply(MindTheGame::Command::Use); Action("Use"); message = "Hello there!"; break;
	case 'z': case 'Z': world.Apply(MindTheGame::Command::RotateLeft); rotation = (rotation + 3) % 4; Action("Rotate map"); break;
	case 'x': case 'X': world.Apply(MindTheGame::Command::RotateRight); rotation = (rotation + 1) % 4; Action("Rotate map"); break;
	default: return true;
	}
	if(dx || dy) SetDirection(dx, dy);
	Refresh();
	return true;
}

void GameWindow::Paint(Draw& w)
{
	Size sz = GetSize();
	w.DrawRect(sz, Color(28, 32, 54));
	if(screen == Screen::Title) {
		w.DrawRect(sz, Color(36, 82, 126));
		w.DrawText(0, sz.cy / 3, "MIND THE GAME", StdFont(sz.cy / 10).Bold(), Color(255, 232, 112), sz.cx);
		w.DrawText(0, sz.cy * 2 / 3, message, StdFont(sz.cy / 28), White(), sz.cx);
		w.DrawText(0, sz.cy * 2 / 3 + 48, "A colorful movement adventure", StdFont(sz.cy / 34), Color(210, 235, 255), sz.cx);
		return;
	}
	int ox = (sz.cx - MAP_W * TILE) / 2, oy = (sz.cy - MAP_H * TILE) / 2;
	auto view = [&](double x, double y) {
		double cx = (MAP_W - 1) / 2.0, cy = (MAP_H - 1) / 2.0;
		double a = x - cx, b = y - cy;
		for(int i = 0; i < rotation; ++i) { double t = a; a = -b; b = t; }
		return Point((int)std::round(a + cx), (int)std::round(b + cy));
	};
	for(int y = 0; y < MAP_H; ++y) for(int x = 0; x < MAP_W; ++x) {
		char c = map[y][x];
		Point v = view(x, y);
		Rect r(ox + v.x*TILE, oy + v.y*TILE, ox + (v.x+1)*TILE, oy + (v.y+1)*TILE);
		Color col = Color(111, 168, 111);
		if(c == 'F') col = Color(62, 92, 130);
		if(c == 'D') col = Color(150, 94, 54);
		if(c == 'W') col = Color(100, 205, 230);
		if(c == 'E') col = Color(244, 211, 75);
		if(c == '!') col = Color(205, 105, 220);
		if(c == '.') col = Color(127, 174, 116);
		w.DrawRect(r, col);
		w.DrawRect(r.left, r.top, TILE-1, TILE-1, Color(87, 130, 96));
	}
	Point pv = view(player.x, player.y);
	int px = ox + pv.x * TILE, py = oy + pv.y * TILE;
	w.DrawEllipse(px - TILE/3, py - TILE/3 - (int)(player.jump * 18), TILE*2/3, TILE*2/3, Color(250, 214, 88), Color(80, 65, 50));
	String title = area == Area::City ? "HOME TO SCHOOL" : area == Area::Cafeteria ? "CAFETERIA" : "LAB";
	w.DrawText(30, 20, title + "   actions " + AsString(actions) + "   time " + Format("%.1f", elapsed), StdFont(22).Bold(), White());
	w.DrawText(30, sz.cy - 44, message, StdFont(18), White());
	w.DrawText(sz.cx - 280, 20, "Z/X rotate view", StdFont(18), Color(220, 230, 245));
}

} // namespace

GUI_APP_MAIN
{
	GameWindow().Run();
}
