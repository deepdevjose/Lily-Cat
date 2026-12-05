# Architecture

PetApplication owns all long-lived application objects. Board owns shared bus
initialization and expander operations. DisplayController owns TFT_eSPI;
TouchController owns a concrete manufacturer CST226 driver with no heap
allocation. UI and pet logic compile on the host without Arduino.

PetEngine runs timed reactions and autonomous choices. Personality owns bounded
attributes and powered-on lifetime. GestureRecognizer debounces both edges for
20 ms, emits a preview DOWN, recognizes 330 ms double taps, 650 ms holds and
42-pixel swipes, cancels invalid strokes and suppresses a tap after a hold.
The preview DOWN provides immediate affection feedback before tap release.

AnimationEngine generates quantized poses and one-pixel transitions from
monotonic timestamps. Fourteen states use the same logical sprite design, with lifted paws, quantized
lean and pounce poses.
Canvas uses a 24-color palette at 111 × 240, expanded exactly 2× to native LCD
pixels. SpriteRenderer draws original procedural pixel art, with no assets
allocated while rendering. UI screens share a restrained pixel typeface.

The render deadline is 33,333 microseconds. Late frames are dropped rather than
caught up in a blocking loop. The CPU composes a logical canvas; only changed
spans in four-row bands are sent over SPI. Static buffers: canvas 26,640 bytes,
previous image 26,640 bytes, transfer band 3,552 bytes. No dynamic allocation
in animation or gesture loops. Driver/USB/filesystem internals can allocate;
flash checkpoints synchronously pause the loop and are deliberately rare.
Frame duration and missed deadlines are observable on serial and Settings.
30 FPS is a scheduling target, not a measured hardware performance claim.

LVGL is present in the manufacturer's factory app, so it is compatible there;
this small UI does not require its object tree, heap or display buffers. The
custom renderer preserves their TFT driver and spends 56,832 bytes on fixed
render buffers. CPU, display and touch behavior still need board measurement.

PetStorage uses LittleFS on the last reserved 1 MiB of the 16 MiB flash.
Two alternating 40-byte little-endian records contain magic, schema version,
length, generation, attributes, settings, lifetime, last interaction and CRC32.
Reads validate both checksum and semantic bounds. A partial new write retains
the previous slot. A corrupted newest slot recovers the other. The filesystem
is never automatically formatted. Save failures stop further writes.


## Interactive toy, version 1.1

YarnToy receives continuous validated samples every 8 ms, independently of the
release-based tap/swipe recognizer. A 16 ms stable ball contact captures the
whole stroke. The grab offset prevents snapping. Coordinates are clamped to
x=18..204 and y=48..400, leaving room for the ball radius above navigation.
No duration limit applies. Capture persists for gesture suppression after
release; the next contact resets it. Invalid/multitouch input cancels without
throwing. Screen changes cancel the toy.

Fixed-point Q8 positions and velocities provide bounded 16 ms physics steps,
release inertia, friction and damped edge reflection. At most four steps run
per tick, with no catch-up loops. Eight trail points use a fixed array. Rewards
have a 1.4-second limit and a nine-point combo ceiling. Continuous play keeps
gato awake without repeatedly charging the personality's swipe energy cost.
Contact, ongoing stroking and reward reactions have separate rate limits.
