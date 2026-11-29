# SpikeStick
Port of the 3DL skewer obstacles.

## Arguments
|Name    |Default|Description
|---     |---    |---
|Obj_arg0|0      |Delay time, in frames.
|Obj_arg1|90     |Forward delay time, in frames.
|Obj_arg2|60     |Forward movement time, in frames.
|Obj_arg3|60     |Backward delay time, in frames.
|Obj_arg4|210    |Backward movement time, in frames.
|Obj_arg5|2000   |Move distance.

## Sounds
Please add the following entries to `ActionSound.bcsv`:
```
SpikeStick,Move,SE_OJ_LV_METAL_LAND_MOVE,,0,0,0,0,0,0,0,0,0,0,-1,-1,1,-1,-1
SpikeStick,MoveStart,SE_OJ_NUT_SHIP_BRIDGE_ST,,0,0,0,0,0,0,0,0,0,0,-1,-1,0,-1,-1
SpikeStick,MoveEnd,SE_OJ_METAL_LAND_STOP,,0,0,0,0,0,0,0,0,0,0,-1,-1,0,-1,-1
```