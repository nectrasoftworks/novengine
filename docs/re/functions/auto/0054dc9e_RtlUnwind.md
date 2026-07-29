# RtlUnwind — `0054dc9e`

| Field | Value |
|-------|-------|
| Entry | `0054dc9e` |
| Size | 6 bytes |
| Status | `skip:thunk` |
| Namespace | KERNEL32.DLL |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
thunk
```

## Note

Win32/GDI+ import thunk RtlUnwind; runtime glue, not game logic.

## Callees

none

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
thunk->RtlUnwind@000000b1
```
