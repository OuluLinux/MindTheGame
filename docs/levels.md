# First level sketches

Maps use one character per approximate cell. They help plan routes and visibility. The player moves freely across them.

## Home to school through the city

A dim home opens into a city route. The initial ray cast reveals little, encouraging exploration. Fences create jump opportunities and the route ends at school.

```text
                  E
                ..........
                    ......
                    FFFFFF
     .....................
     .....................
     ..FFFF...FFFFF..FFF..
     ..FFFFF..FFFFF.FFFF..
     ..FFFFFF.FFFFF.FFFF..
     ...........F.....F...
     ..FF...F.F...F.F.....
   ....FFFFFF.FFFFF.FFFF..
   ....FFF.......FF.......
   ........FFFF......FF
         D
      .......B
      .  .
```

## Cafeteria

The central area can be seen from the beginning hallway through windows. Tables, fences and doors shape the possible run-ups.

```text
  ...D....F.
  .w   ...F.
  .w .....F.
  Bw .F.F.FE ...
  .w .....F.  ..D.
  .w .F.F.F.  .. .
  .w .....F.  .  .
  .w .F.F.F.  .  E
     .....F....  .
                 .
```

## Lab

A repeated door interaction can be exploited to move upward beyond the intended map. This leads to a small room with an entity and gray noticeboard. The image is blurred or obscured, while a text fragment in the lower-left remains readable. The program restarts.

```text
 ....B.......... .......................
             F.F FF.FF                 .
             ... ..... ....         !  .
             ...D.....D....        D!  .
            .... .....W....         .  .
            .    .F...             D.D..
            .    .F...D....         .
                 ..... W....       D.
                       ....         E
                                    .
```

## Map key

- `.` is open floor.
- `B` is the beginning.
- `E` is an exit.
- `F` is a fence or another jumpable obstacle.
- `D` is a door.
- `W` is a window. Visibility rays pass through it.
- `w` is a window in the cafeteria sketch.
- `!` marks a glitch or secret route.

These sketches preserve the original notes and are not calibrated dimensions.
