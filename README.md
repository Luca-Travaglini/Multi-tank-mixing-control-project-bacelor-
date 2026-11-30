# Closed-Loop Industrial Liquid Mixing Simulator

Modular discrete-time simulation and closed-loop control software written in **C** for an automated multi-tank liquid blending and thermal regulation plant. Developed as a team software engineering project for the *Industrial Informatics Laboratory* course during my B.Sc. in Mechatronics Engineering at the University of Padua.

## System Overview & Physical Model
The simulator models interconnected tanks, on/off valves, transfer pumps, heaters, and virtual sensors operating at a configurable discrete time step ($\Delta t = 1.0\text{ s}$). At each simulation cycle, the physical engine updates tank states according to mass and energy conservation laws:

**Volume Balance**

$$V(t+1) = V(t) + \sum P_{\text{in}} \cdot \Delta t - \sum P_{\text{out}} \cdot \Delta t - k_{\text{evap}} \cdot V(t)$$

**Concentration Balance (Perfect Mixing)**

$$C(t+1) = \frac{C(t) \cdot V(t) + \sum P_{\text{in}} \cdot C_{\text{in}} \cdot \Delta t}{V(t+1)}$$

**Thermal Balance**

$$T(t+1) = \frac{T(t) \cdot V(t) + \sum P_{\text{in}} \cdot T_{\text{in}} \cdot \Delta t + Q_{\text{heat}} \cdot \Delta t}{V(t+1)}, \quad Q_{\text{heat}} = \frac{\text{POWER}}{\text{WATT\_PER\_DEGREE}}$$

By design convention, negative tank IDs (`tank_id < 0`) represent infinite external feed sources at constant concentration and temperature, `tank_id == 0` denotes an external drain, and positive IDs (`tank_id > 0`) identify active process tanks.

## Implemented Case Studies
The closed-loop controller parses external plant configurations (`config*.csv`) and rule sets (`rules*.txt`) to manage three industrial operating scenarios:

1. **Continuous Concentration Control (`config1.csv` / `rules1.txt`):** Blends two feed streams ($C = 0.2$ and $C = 0.9$) to maintain target concentration within $[0.4, 0.5]$ using hysteresis rules, while regulating tank volume between $80\%$ and $90\%$ via an overflow drain pump (`P10`) and interlocking inlet valves (`V11`, `V21`).
2. **Thermal Process Regulation (`config2.csv` / `rules2.txt`):** Mixes cooler inflows ($15^\circ\text{C}$ and $20^\circ\text{C}$) and controls a $5\text{ kW}$ heater (`H1`) with hysteresis to stabilize fluid temperature within $[30^\circ\text{C}, 35^\circ\text{C}]$ alongside level maintenance.
3. **Multi-Stage Batch Mixing & Transfer (`config3.csv` / `rules3.txt`):** Executes a sequential batch workflow (filling, mixing/heating to $\approx 35^\circ\text{C}$ and $C \in [0.3, 0.5]$, and transferring conditioned fluid to a downstream resource tank via pump `P13` governed by state flags).

## Project Structure
* `lib/` — Core static libraries implementing configuration/rule parsing, physical simulation dynamics, closed-loop rule evaluation, and system logging.
* `app/` — Main interactive executable (`app/src/test_simulator.c`), scenario configuration/rule files, and output simulation logs (`log.txt`).
* `test/` & `external/` — Automated unit test suite built with the **Unity** C testing framework.

## Build & Execution
The project uses **CMake** to compile static libraries, the main simulator, and the Unity test suite:

```bash
mkdir build && cd build
cmake ..
make
```

* **Run the interactive simulator** (prompts for scenario `1–3` and simulation duration in seconds):
  ```bash
  ./app/Test_simulator
  ```
* **Run the unit test suite:**
  ```bash
  ./test/test_suite
  ```

All modules were verified using **Valgrind** to ensure memory safety and zero memory leaks.
