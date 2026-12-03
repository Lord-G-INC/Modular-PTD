# ScreenTintArea
Applies a color tint effect to the screen.

## Arguments
|Name    |Default|Description
|---     |---    |---
|Obj_arg0|255    |**Red color.**
|Obj_arg1|255    |**Green color.**
|Obj_arg2|255    |**Blue color.**
|Obj_arg3|255    |**Alpha color.** Not supported by most blend types, but kept here in case it becomes useful.
|Obj_arg4|15     |**Fade time.** Must be greater or equal to 1.
|Obj_arg5|-1     |**Use camera position?** If set, check if the camera is inside of the area instead of mario.
|Obj_arg6|0      |**Blend mode.** Supported values are *multiplication* (0), *addition* (1), *subtraction* (2) and *screen* (3).
|SW_A    |-      |If valid, supports toggling the area on and off.