# GdipFree — `00875c84`

| Field | Value |
|-------|-------|
| Entry | `00875c84` |
| Size | 6 bytes |
| Status | `skip:thunk` |
| Namespace | GDIPLUS.DLL |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
thunk
```

## Note

Win32/GDI+ import thunk GdipFree; runtime glue, not game logic.

## Callees

none

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
thunk->GdipFree@00000132
```
