# vfprintf — `00882ca8`

| Field | Value |
|-------|-------|
| Entry | `00882ca8` |
| Size | 6 bytes |
| Status | `skip:thunk` |
| Namespace | MSVCRT.DLL |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
thunk
```

## Note

CRT/import thunk vfprintf; skip runtime library surface.

## Callees

none

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
thunk->vfprintf@0000019e
```
