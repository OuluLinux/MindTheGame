# MindTheGame

MindTheGame is an all-ages movement puzzle adventure for Linux desktop,
written in C++ with the OuluBSD Ultimate++ fork. It takes visual inspiration
from colorful Game Boy Color era adventures and presents the game in a
resizable Full HD window.

The player travels through the city, cafeteria and lab as one continuous
journey. The keyboard simulates discrete brain-computer-interface commands.
A headless game core supports automated testing without opening a window or
connecting EEG hardware.

## Current state

The repository has an early playable prototype. It draws a title screen and
three map areas, accepts keyboard input and contains a hidden lab room.
Movement, level geometry, transitions and the hidden route are still being
developed.

## Controls

- Arrow keys move in the corresponding visible direction.
- During a jump, arrows nudge sideways relative to the run.
- A keeps moving, S/D turn, F starts a jump, Q extends it, W stops, and E
  uses or talks to an entity.
- Z/X rotate the map and viewport.

## Development

See [AGENTS.md](AGENTS.md) for architecture and build instructions.

- [Game and presentation](docs/game.md)
- [Commands and movement](docs/movement.md)
- [Level sketches](docs/levels.md)
- [Hidden encounters](docs/secrets.md)

Build on Linux with:

    ~/bin/uppbuilder MindTheGame -a ~/OuluBSD/BazaarCore/staged/uppsrc \
      --bazaarcore ~/OuluBSD/BazaarCore

The game is free software under [GPL-3.0](LICENSE).
