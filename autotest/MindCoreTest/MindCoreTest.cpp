#include <MindCore/GameCore.h>

using namespace Upp;
using namespace MindTheGame;

CONSOLE_APP_MAIN
{
	World w;
	w.Apply(Command::RotateRight);
	ASSERT(w.rotation == 1);
	w.Apply(Command::Jump);
	ASSERT(w.player.jump_left > 0);
	w.Apply(Command::ExtendJump);
	ASSERT(w.player.jump_left > .5);
	w.Apply(Command::Stop);
	ASSERT(!w.player.running);
	w.Tick(.1);
	ASSERT(w.elapsed > 0);
	LOG("MindCore tests passed");
}
