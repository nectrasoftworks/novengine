/* FUN_0043b020 ThrustVelWriter — reference only; never paste into src/.
 * PE: called from HandleShip when FUN_0046df70 allows, and UpdatePlayer.
 * DAT_005754ac = 4.0f (on disk). Blends velocity toward heading * speed_cmd
 * by at most GetAccel * 4 * frame_scale per axis.
 */
/* Decompiled via Ghidra MCP 2026-07-29 — see also docs/re/functions/auto/0043b020_*.md */
void FUN_0043b020(int ship)
{
  /* save old vx,vy; zero; set target via heading table * ship+0x48;
   * step = GetAccel(ship) * 4.0 * frame_scale; approach each axis. */
}
