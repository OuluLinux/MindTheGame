# Commands, movement and scoring

The player occupies about one map cell and moves continuously. Grid lines
describe the environment and help interpret intent. Crossing a grid line
never forces the player to stop.

## One command at a time

A run persists after its initiating command. This leaves the input channel
free for a turn, jump or nudge. A keyboard player should be able to perform
the full sequence without holding several keys together.

| Command | Effect |
| --- | --- |
| Move briefly | Make a short adjustment in a chosen direction. |
| Rotate map | Turn the view by 90 degrees for one action. |
| Keep moving | Start a sustained run with a fast initial speed. Accelerate over roughly two to six cells. |
| Turn | Redirect the run while preserving speed. |
| Jump | Clear a fence or other low obstacle while moving. |
| Extend jump | Spend another action in flight to stay airborne longer. |
| Nudge left or right | Shift sideways in flight relative to the runner, preserving forward heading and speed. |
| Open door | Spend an action to open a closed door normally. |
| Talk | Interact with an entity. Conversation rarely improves a score. |

A fast jump can slam a door open, saving the separate open command.
A walking approach cannot pass through a fence.

### Example run

A runner heading north sees a door slightly east of the current path,
just beyond a fence. Jump before the fence, then nudge right in flight.
The runner moves east while continuing north. On landing the runner is
still heading north. A right turn would instead leave the runner heading east.

An extension buys time in the air. It should be possible to tell from the
animation whether the runner needs more airtime or a lateral correction.

## Forgiving precision

Use the grid to help a near miss express the intended movement. For example,
when a one-cell-wide player enters a one-cell-wide corridor a little off
center, guide them onto its centerline if the path is clear. A solid corner
must still block a route through the wall.

Candidate assists include a short buffer for early turns at intersections,
a grace interval for a late jump and gentle landing alignment. Test both
sides of each tolerance. A small error should succeed consistently, while
a clearly different route should remain under the player's control.

## Route choices

Directions are priced in screen space. Right is cheaper than down, and down
is cheaper than left. Up and right are generally favorable. The player
decides when a quarter turn will pay for itself without a suggested orientation.
Starting and sustaining a run should cost about as much as two short moves.
This makes a long clear stretch valuable even if it adds distance.

Track raw command count, effort spent and elapsed play time separately.
The budget limits effort. High scores reward fewer actions and shorter
times. Keep the exact prices, scoring formula, budget exhaustion behavior,
stopping controls, mid-run rotation behavior and nudge distance open for
playtesting.
