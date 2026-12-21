# Playing MindTheGame

The player leaves home for school. A fence blocks the short route, but the
street beside it gives a long run-up. Is it worth spending a command to
rotate the neighborhood? Can a single jump carry the player over the fence
and through the door?

The game teaches how to choose effective commands with a limited input
budget. A keyboard simulates the same decisions as a brain-computer
interface. No headset is required to play.

## From launch to play

1. Open a desktop window on the title screen. A large **MindTheGame** logo
   dominates the scene. Animated graphics and a visible start cue make it
   clear that the game is waiting for input.
2. One press or recognized action starts the trip at home. Consume that
   action on the title screen so it cannot also move the player or cost effort.
3. Move through the city, cafeteria and lab. Store each level separately
   and change maps as the player crosses an exit. Preserve the impression
   of one continuous journey.
4. A full program restart always returns to the title. Even after a secret
   encounter, entering play takes one fresh action.

An example title animation would show a runner leaping a hedge and nudging
sideways to land on a path. A child could see the maneuver before learning
its name.

## A handheld look at desktop scale

Design the composition for **1920 × 1080** in a resizable window. Take
inspiration from Game Boy Color adventures through original tile art,
compact palettes, expressive character silhouettes and short animation
loops. Keep the player, openings and action cues easy to read across a room.

One possible rendering scale is a 480 × 270 art surface enlarged four times.
Test that scale against a crowded cafeteria before fixing tile sizes. Keep
the simulation independent of pixel rounding.

Use a top-down view with ray-cast visibility. At home, a patch of morning
light can draw the eye toward the door. In the cafeteria, the windows offer
a preview of a route before the player reaches it. Make glass, fences,
doors and open floor distinguishable by shape as well as color.

## Designed for ages 3 and up

Show ordinary play through motion, symbols and immediate feedback. Make
exits recognizable without reading. A missed jump should be easy to try
again. Keep unusual discoveries gentle and optional. A player who ignores
every conversation and code can still enjoy the journey.

See [movement](movement.md) for the action economy and [level sketches](levels.md)
for the first three environments.
