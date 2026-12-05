# Version 1.1 validation — 2026-11-02

Host tests pass for tap/double tap/hold/swipe, invalid touch cancellation,
coordinate bounds, long toy drags in both axes, corner clamping, grab offset,
release inertia, invalid-report cancellation without fling, reward throttling,
combos, generation/millis rollover, all single-bit record corruption,
personality transitions and all 14 animation states on all four screens.
Dirty-region reconstruction equals the full production canvas.

The production renderer was rasterized and visually inspected: home, a grabbed
toy at a new position, and a 14-state contact sheet. These are code-rendered
artifacts, not a substitute for observing the physical LCD.

Final RP2350 build: 67,944 bytes static RAM, 100,516 bytes program flash.
Upload to serial 92B7A6170EC89478 passed with 100% flash verification and reboot.
Serial confirms v1.1, touch driver ready=1, frame_us 7179 and 7822, missed=0
in a short idle observation. This does not measure dragging frame times.
Storage remains unformatted and has not been erased or provisioned.

Evidence: artifacts/build.log, upload.log, host-tests.log,
serial-after-flash.log, validation.json, SHA256SUMS, play.png and
animation-contact-sheet.png.

Physical acceptance still required:

1. Verify LCD orientation, colors and touch alignment at four corners.
2. In PLAY, grab the pink ball and hold more than 5 seconds while moving in
   both axes and near all edges. Confirm it remains captured over the navbar.
3. Release with a flick: confirm inertia, friction and wall bounces. Start the
   next touch away from the ball: confirm navigation works normally.
4. Test head strokes, head hold, belly tap/double tap and belly hold. Observe
   love hearts, stretching, dance, nap, waking and eye tracking of the toy.
5. Measure frame_us/missed under real finger input. Verify cancellation after
   multitouch and check that the ball stops rather than throwing unexpectedly.
6. Provision storage explicitly, wait for a checkpoint, reboot and inspect
   attributes; test interrupted-write recovery before claiming durability.

Build, flash, runtime serial and host evidence cover different parts of the
system. Physical dragging and visual LCD acceptance have not been observed.
