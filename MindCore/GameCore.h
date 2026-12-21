#ifndef _MindCore_GameCore_h_
#define _MindCore_GameCore_h_

#include <Core/Core.h>

namespace MindTheGame {

enum class Area { City, Cafeteria, Lab };
enum class Command { StepUp, StepDown, StepLeft, StepRight, Run, TurnLeft, TurnRight, Jump, ExtendJump, Stop, Use, RotateLeft, RotateRight };

struct PlayerState {
	double x = 2.5, y = 10.0, vx = 0, vy = 0;
	double jump_left = 0;
	bool running = false;
};

struct World {
	Area area = Area::City;
	PlayerState player;
	int rotation = 0;
	int actions = 0;
	double elapsed = 0;
	bool complete = false;
	bool secret_found = false;

	void Apply(Command command);
	void Tick(double seconds);
	bool IsSolid(int x, int y) const;
	void Load(Area next);
};

}

#endif
