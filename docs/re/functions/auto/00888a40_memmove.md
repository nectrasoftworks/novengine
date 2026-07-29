# memmove — `00888a40`

| Field | Value |
|-------|-------|
| Entry | `00888a40` |
| Size | 6 bytes |
| Status | `skip:thunk` |
| Namespace | MSVCRT.DLL |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
thunk
```

## Note

CRT/import thunk memmove; skip runtime library surface.

## Callees

none

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
thunk->memmove@00000192
```
