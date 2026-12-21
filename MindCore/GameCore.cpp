#include "GameCore.h"

namespace MindTheGame {

bool World::IsSolid(int x, int y) const
{
	if(x < 0 || y < 0 || x >= 36 || y >= 20) return true;
	// Early deterministic prototype barriers.
	if(area == Area::City && ((y == 6 && x >= 7 && x < 12) || (y == 9 && x >= 15 && x < 22))) return true;
	if(area == Area::Cafeteria && ((y == 5 || y == 14) && x >= 8 && x < 20)) return true;
	if(area == Area::Lab && ((y == 6 && x >= 5 && x < 17) || (y == 13 && x >= 20 && x < 30))) return true;
	return false;
}

void World::Load(Area next)
{
	area = next;
	player = PlayerState();
	player.y = 10;
}

void World::Apply(Command c)
{
	++actions;
	switch(c) {
	case Command::Run: player.running = true; if(player.vx == 0 && player.vy == 0) player.vy = -4; break;
	case Command::TurnLeft: { double t=player.vx; player.vx=player.vy; player.vy=-t; break; }
	case Command::TurnRight: { double t=player.vx; player.vx=-player.vy; player.vy=t; break; }
	case Command::Jump: if(player.jump_left <= 0) player.jump_left=.5; break;
	case Command::ExtendJump: if(player.jump_left > 0) player.jump_left+=.35; break;
	case Command::Stop: player.running=false; player.vx=player.vy=0; break;
	case Command::RotateLeft: rotation=(rotation+3)%4; break;
	case Command::RotateRight: rotation=(rotation+1)%4; break;
	case Command::Use: break;
	default: {
		int dx = c==Command::StepRight ? 1 : c==Command::StepLeft ? -1 : 0;
		int dy = c==Command::StepDown ? 1 : c==Command::StepUp ? -1 : 0;
		for(int i=0;i<rotation;i++){int t=dx;dx=dy;dy=-t;}
		if(player.jump_left > 0) player.x += dy, player.y -= dx;
		else { player.x+=dx*.55; player.y+=dy*.55; }
		break;
	}}
}

void World::Tick(double seconds)
{
	elapsed += seconds;
	if(player.running) {
		double nx=player.x+player.vx*seconds, ny=player.y+player.vy*seconds;
		if(!IsSolid((int)nx,(int)ny)){player.x=nx;player.y=ny;}
		if(player.x>=34 && (int)player.y==10) {
			if(area==Area::City) Load(Area::Cafeteria);
			else if(area==Area::Cafeteria) Load(Area::Lab);
			else complete=true;
		}
	}
	if(player.jump_left>0) player.jump_left-=seconds;
	if(area==Area::Lab && player.y<4 && player.x>25 && player.x<30) secret_found=true;
}

}
