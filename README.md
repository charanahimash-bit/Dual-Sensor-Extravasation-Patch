# Dual-Sensor Patch for Chemotherapy Extravasation Detection

**BM 2210 · Biomedical Device Design · Group 1 · University of Moratuwa**

Can a change in electrical impedance and temperature reveal fluid leaking near an IV site? Our team explored this question with an ESP32 breadboard prototype. We simulated a leak in agar gel so we could study both signals together.

<p align="center">
  <img src="docs/images/bench-setup.png" height="286" alt="Breadboard prototype connected to the gel model on a laboratory bench">
  &nbsp;&nbsp;
  <img src="docs/images/agar-phantom.jpg" height="286" alt="Two tubes embedded in the agar gel model">
</p>
<p align="center"><em>The breadboard prototype and the agar gel model used for testing.</em></p>

## How it works

- **Electrical sensing** — The circuit applies a 50 kHz signal through one pair of electrodes. A separate pair measures the voltage response of the gel.
- **Temperature sensing** — The prototype also tracks local temperature near the simulated leak.
- **Monitoring** — The ESP32 records a 60-second baseline. If either voltage reading or the temperature moves beyond its threshold, the OLED shows an alert and the buzzer sounds.

## What we observed

Our team reported a time to alert of **28 ± 2.4 seconds** for a **5.0 mL simulated leak** of saline and hot water in the gel model. The smallest detectable leak remains unknown.

## Project files

- [Engineering notes](docs/engineering.md) include circuit diagrams, simulated waveforms and bench results.
- [ESP32 firmware](firmware/) contains the Arduino demonstration sketch.
- [LTspice simulations](simulations/) include the excitation and acquisition circuits.
- [Project report](docs/report/) and [presentation](docs/Presentation/) cover the design, experiments and limitations.

## Project status

We tested the breadboard prototype. The custom PCB is still in development. Clinical performance and electrical safety for patient use have not been established.

## Team

**BioCircuit** · Himash B.C. · Denagama M.B. · Isuru N.R.U. · Imantha B.U.A.
