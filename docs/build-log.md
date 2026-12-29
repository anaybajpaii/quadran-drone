## 2026-12-23

**Goal:** Make the dry-fit skeleton of the drone. 

**What I did:**
- Attached the 4 motos to an arm
- Made a dry fit of what it would look like mounted to the bottom plate

**What went wrong:**
- Nothing

**Next:**
- Soldering ESC's to the plate via the XT60 pigtails

**Photos:**
![The parts](photos/2026-12-23-dryfitmotorsparts.jpeg)
![The build](photos/2026-12-23-dryfitmotors.jpeg)

## 2026-12-24

**Goal:** Set up the Teensy 4.1 development environment and establish a reliable 1 kHz timing and SD-card logging system.

**What I did:**
- Installed Arduino IDE and Teensy board support on Windows.
- Successfully uploaded and tested the Blink sketch on the Teensy 4.1.
- Implemented a fixed 1 kHz loop and measured its timing.
- Tested the onboard 32 GB microSD card for reading and writing.
- Implemented a buffered SD logger using `IntervalTimer` and a RAM ring buffer.
- Tested continuous SD logging with 74,999 records written and zero dropped records.
- Measured timer intervals under SD logging load, recording 1000 μs minimum and maximum intervals and 0 μs reported absolute jitter.

**What went wrong:**
- Nothing

**Next:**
- solder and create the power frame

**Photos:**
![Test results](test-results.md)
![The build](photos/2026-12-24-blinktest.jpeg)

## 2026-12-25

**Goal:** Implement a hardware-independent iBUS receiver parser and establish host-side testing.

**What I did:**
- Created a modular firmware directory structure separating libraries, tests and hardware-specific examples.
- Implemented a byte-by-byte iBUS parser in C++17.
- Added 32-byte packet recognition and checksum validation.
- Implemented extraction of all 14 receiver channels.
- Added packet resynchronisation to handle junk bytes and partial packets.
- Created five host-side unit tests using `assert`.
- Compiled and successfully ran all five tests using g++ on Windows.

**What went wrong:**
- A couple of bugs in compiling and running the .exe file
- Initially had to account for packet misalignment and partial packets, ensuring the parser could resynchronise and accept subsequent valid packets.

**Next:**
- Integrate the iBUS receiver with the Teensy 4.1 serial interface and implement receiver timeout detection.

## 2026-12-28

**Goal:** Assemble the F450 quadcopter's physical frame and begin installing the propulsion system; practice soldering

**What I did:**
- Assembled the F450 frame by attaching all four arms to the centre plates.
- Mounted all four brushless motors onto their respective arms.
- Mounted all four SimonK 30A ESCs onto the arms.
- Practiced soldering using some spare wires and a perfboard.

**What went wrong:**
- Initially mounted the ESCs before completing the PDB wiring, which would have made soldering and accessing the power connections more difficult.
- Had to reconsider the assembly order to keep the PDB accessible during electrical integration.

**Next:**
- Reposition the ESCs to allow access to the PDB.
- Complete the power distribution assembly with the battery lead, ESC power connections and capacitors.
- Install the PDB and continue with the remaining frame and electronics assembly.
![The build](photos/2026-12-28-escmount.jpeg)


## 2026-12-29

**Goal:** Set up the Raspberry Pi Zero W camera system, troubleshoot connectivity and camera hardware, and practice soldering.

**What I did:**
- Connected and set up the Raspberry Pi Camera Module with the Raspberry Pi Zero W.
- Flashed the Raspberry Pi OS onto the Pi using Raspberry Pi Imager.
- Configured and troubleshooted SSH connectivity to establish remote access to the Pi.
- Identified and resolved a camera ribbon cable compatibility issue by obtaining the correct ribbon cable size.
- Conducted a stopwatch-based test to measure camera feed latency and lag.
- Practiced soldering on a perfboard to improve soldering technique.
- Replaced the soldering iron tip after the original tip oxidised.

**What went wrong:**
- Initially encountered SSH connectivity issues while attempting to access the Raspberry Pi remotely.
- The camera ribbon cable was incompatible with the Pi's connector, requiring a correctly sized replacement.
- The soldering iron tip oxidised during practice, requiring it to be replaced.

**Next:**
- Practice soldering on the perfboard, focusing on clean, properly wetted joints.

![Camera](photos/2026-12-28-picamera.jpeg)