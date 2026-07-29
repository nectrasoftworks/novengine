# _errno — `00882bc0`

| Field | Value |
|-------|-------|
| Entry | `00882bc0` |
| Size | 6 bytes |
| Status | `skip:thunk` |
| Namespace | MSVCRT.DLL |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
thunk
```

## Note

CRT/import thunk _errno; skip runtime library surface.

## Callees

none

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
thunk->_errno@00000178
```
