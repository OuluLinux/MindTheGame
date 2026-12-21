# Development

MindTheGame is written in C++ using the OuluBSD Ultimate++ fork. The first
deliverable is a windowed desktop program. The visual target is Full HD with
Game Boy Color inspired art direction.

## Repository layout

- `docs/` contains design and development notes.
- `src/` will hold the initial U++ application package.
- Keep gameplay simulation separate from window drawing and input handling.
- Store levels as data so changing maps does not require changing movement code.

## Ultimate++ build

Follow the local OuluBSD instructions in `UppBuilder/AGENTS.md`,
`BazaarCore/AGENTS.md`, and the `upp-build-packaging` skill in UppSkillz.
Build through `uppbuilder` with the BazaarCore assembly and a pristine
upstream U++ checkout. Do not edit the upstream checkout.

The local machine may not have a ready `uppbuilder` binary at
`~/OuluBSD/UppBuilder/bin/uppbuilder`. Check the current builder instructions
and available checkout state before choosing a build command.

## Early implementation outline

1. Create a minimal U++ window application and verify it opens.
2. Add the title screen and one-action start transition.
3. Draw a test map at Full HD, with visibility and clear object silhouettes.
4. Implement continuous player position, heading and speed.
5. Add command costs, jumping, midair nudging and simple route scoring.
6. Load the three sketches as map data and refine them through play.

Exact action prices, input bindings, window behavior, art assets and level
geometry remain design decisions. Keyboard simulation is the first input
path. EEG integration can follow the same command interface later.
