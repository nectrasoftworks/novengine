# DrawTextW — `008723b4`

| Field | Value |
|-------|-------|
| Entry | `008723b4` |
| Size | 6 bytes |
| Status | `skip:thunk` |
| Namespace | USER32.DLL |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
thunk
```

## Note

Win32/GDI+ import thunk DrawTextW; runtime glue, not game logic.

## Callees

none

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
thunk->DrawTextW@000001a1
```
