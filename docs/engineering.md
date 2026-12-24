[← Project overview](../README.md)

# From an electrical signal to a bench alert

The design uses two separate pairs of electrodes. The first pair carries a known alternating current through the model. The second pair picks up the resulting voltage. A change in the electrical properties of the gel can therefore change the measured voltage.

## Excitation circuit

The design uses an AD9833 signal generator, active filters and a modified Howland current pump. The LTspice model represents the generator with a 50 kHz sinusoidal voltage source.

![LTspice schematic with cascaded active filters and a voltage-to-current converter](images/excitation-circuit.png)

The plot below shows simulated current through the model load, R11. After the initial transient, the waveform oscillates around zero with a peak amplitude of about 50 µA.

![Simulated R11 current over one millisecond, showing approximately 50 cycles](images/excitation-current.png)

## Reading the response

An INA128 instrumentation amplifier measures the voltage difference across the sensing electrodes. Two switches sample the amplified signal using reference clocks a quarter-cycle apart. This technique, called synchronous demodulation, separates the in-phase and quadrature components of the response.

![LTspice acquisition circuit with an INA128, two clocked switches and two low-pass filters](images/acquisition-circuit.png)

The low-pass filters smooth the switched signals. The green and blue traces show the two simulated outputs settling at different voltages. The hardware design uses an ADS1115 converter to digitize these channels for the ESP32.

![LTspice plot of the two filtered voltages settling over 200 milliseconds](images/filtered-outputs.png)

## What the team tested

<p align="center">
  <img src="images/agar-phantom.jpg" width="290" alt="Agar gel model in a white container with two embedded tubes">
</p>

The embedded tubes represented veins in the bench model. The team used a mixture of saline and hot water to produce electrical and thermal changes together. The ESP32 tracked both signals relative to their starting values.

| Measure | Project target | Reported bench result |
| --- | --- | --- |
| Simulated leak volume | Below 10 mL | 5.0 mL |
| Time to alert | Below 30 seconds | 28 ± 2.4 seconds |

The reported time applies to the combined test condition. It does not tell us how much each sensor contributed, how often false alarms occurred or how the system would perform in patients. The report does not define the ± term or give a trial count for this result.

## Sources

Group 1, *Dual-Sensor Patch for Chemotherapy Extravasation Early Detection*, BM 2210 Biomedical Device Design, University of Moratuwa. Figures 3–4 show the circuit models, Figures 6–7 show the LTspice simulations and Figure 8 shows the bench setup. The firmware overview follows Section 3.4. The test figures come from Table 1 in Section 5.3.
