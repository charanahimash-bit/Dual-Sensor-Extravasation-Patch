# LTspice simulations

These two circuits model the bioimpedance measurement in our dual-sensor patch. The excitation circuit generates a 50 kHz current. The acquisition circuit converts the voltage response into two slowly varying signals for the ESP32 to read through an external ADC.

## Open the schematics

1. Install [LTspice](https://www.analog.com/en/resources/design-tools-and-calculators/ltspice-simulator.html) and download the complete `simulations` folder.
2. Download the INA128 TINA-TI SPICE model (SBOM763)
   from [Texas Instruments](https://www.ti.com/product/INA128).
   Extract INA128.LIB and place it in the simulations
   folder alongside INA128.asy and the circuit schematics.
3. Open one `.asc` file at a time in LTspice and click **Run**. Use the components below to identify each circuit and choose what to plot.

## Excitation circuit

Look for the active filters followed by a modified Howland current pump. Click the load resistor to plot the current through it. In the project report, this resistor is **R11** and its trace is `I(R11)`.

The reference waveform settles to a sine wave with a peak current of about **50 µA**. At 50 kHz, one cycle lasts **20 µs**, so a 1 ms window shows about 50 cycles.

## Acquisition circuit

Look for the **INA128** amplifier followed by two switched signal paths. The switches use reference signals a quarter-cycle apart to separate the in-phase and quadrature components.

Click the output wire of each low-pass filter to plot both voltages. Compare how the two traces settle over time. The project report shows the simulated excitation current in Figure 6 and the filtered output voltages in Figure 7.

## If the INA128 model fails to load

Check that the symbol and model files are present. If the schematic uses a `.lib` or `.include` directive, check its filename. Also check the symbol’s `ModelFile` attribute for a path that points to another computer. See [Analog Devices’ guide to sharing custom LTspice models](https://www.analog.com/en/resources/technical-articles/ltspice-how-to-import-third-party-models.html).

These simulations cover the analog signal path. The temperature measurements and time-to-alert results come from separate bench tests.
