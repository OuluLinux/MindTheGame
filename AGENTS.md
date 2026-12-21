# MindTheGame development guide

MindTheGame is a C++ game built with the OuluBSD Ultimate++ fork. The first
platform is Linux desktop. Follow the shared repository rules in
[OuluBSD/Map](https://github.com/OuluBSD/Map/blob/main/AGENTS.md) and build
through UppBuilder.

## Architecture

- Keep rules, map data, commands, movement, transitions and scoring in a
  headless core package. It must not depend on GUI packages.
- Treat the window program as a client of the core. Drawing and keyboard
  translation belong in the GUI package.
- Keep maps as data and treat the journey as one world with seamless area
  loads at transitions.
- Put automated core tests in an U++ autotest package. Use upptst only
  for interactive visual/manual tests.
- Do not require EEG hardware for building or testing. EEG input can later
  submit the same commands as keyboard input.
- The player moves continuously. Grid geometry assists navigation and
  collision but does not quantize movement.
- Arrows mean visible screen directions. During jumps they nudge sideways
  relative to travel. Z/X rotate the map and viewport.

## Build

From this checkout, build the GUI target with:

    ~/bin/uppbuilder MindTheGame -a ~/OuluBSD/BazaarCore/staged/uppsrc \
      --bazaarcore ~/OuluBSD/BazaarCore

Add the test assembly root when building the automated test package. The
local umk executable is expected at ~/bin/umk.

## Quality bar

Build after each meaningful change. Run the core autotests whenever core
behavior changes. Keep the GUI responsive and make the title start consume
one action. Commit and push completed increments to main.
