# Electronic Circuit Design and Simulation Studio

A lightweight 2D circuit editor and educational simulator written in **C++17** with **Raylib**. Draw circuits on a grid, connect components, run a simulation, inspect node voltages, and probe signals with the built-in oscilloscope.

> This is an educational simulator with simplified component models. It is not a replacement for a validated SPICE tool or a safety-critical engineering simulator.

## Features

- Grid-based circuit canvas with component placement, selection, dragging, rotation, and deletion.
- Wire connections created by dragging between terminals.
- Passive and active components: resistors, capacitors, inductors, DC voltage sources, ground, LEDs, switches, two-way switches, ammeters, and voltmeters.
- Digital logic gates: AND, OR, NOT, NAND, NOR, XOR, and XNOR.
- Modified Nodal Analysis (MNA) solver using Gaussian elimination with partial pivoting.
- Live node-voltage labels and a node-voltage table.
- Probe tool and movable oscilloscope window.

## Requirements

The project currently targets Linux and requires a C++17 compiler (GCC or Clang), GNU Make, Raylib development files, and pkg-config (recommended).

### Arch Linux

Install the build tools and Raylib:

```bash
sudo pacman -S --needed base-devel raylib pkgconf
```

### Ubuntu / Debian

Install the compiler, Make, pkg-config, and the system libraries required by Raylib. Install Raylib development files using your distribution package if available, or follow the [Raylib build instructions](https://github.com/raysan5/raylib#build-and-installation).

## Build and run

Run these commands from the repository root:

```bash
make
./circuit_sim
```

Clean generated binaries:

```bash
make clean
```

If Raylib is installed in a non-standard location, set the relevant compiler and linker flags when invoking Make. The Makefile uses pkg-config for Raylib when available and falls back to common Linux linker flags.

## Basic controls

| Action | How |
|---|---|
| Place a component | Choose a component in the sidebar, then click the canvas |
| Select / move a component | Choose SELECT / DRAG, then click and drag the component |
| Connect components | Drag from one terminal to another terminal or grid point |
| Cancel a wire | Right-click |
| Rotate selected component | Press R or an arrow key |
| Delete selected component or wire | Delete or Backspace |
| Edit a supported component value | Select it, choose EDIT VALUE, type a value, then press Enter |
| Probe a node | Choose PROBE, then click a node terminal |
| Show / hide oscilloscope | Use the oscilloscope button |
| Start / pause simulation | Use RUN SIMULATION / PAUSE SIMULATION |

The value editor accepts resistance in ohms, capacitance in microfarads, inductance in millihenries, and voltage in volts.

## Project layout

```text
.
├── include/       # Circuit model, components, solver, UI and input headers
├── src/           # Application entry point
├── tests/         # Unit tests for the MNA linear solver
├── Makefile
└── README.md
```

## Numerical model and current limitations

The solver assembles a conductance matrix and voltage-source constraints using Modified Nodal Analysis. The linear system is solved with Gaussian elimination and partial pivoting.

Several component models are intentionally simplified for an interactive learning tool:

- The LED uses a basic fixed forward-voltage / series-resistance approximation.
- Switches and meters use small finite resistances rather than mathematically ideal elements.
- Logic gates use a fixed 2.5 V input threshold and a simplified output model.
- Capacitors and inductors use time-stepping companion models.

The simulator currently focuses on interactive circuit construction and basic transient behaviour. Large circuits, nonlinear convergence, parasitics, and SPICE-level model accuracy are outside its present scope.

## Tests

Run the solver unit tests with:

```bash
make test
```

## Contributing

Bug reports, focused improvements, and tests are welcome. When reporting a simulation issue, include:

1. The component types and values involved.
2. How the terminals are wired and where ground is connected.
3. The expected result and the result you observed.
4. Your operating system, compiler, and Raylib version.

Please keep changes small and reproducible, especially when modifying the numerical solver.

## License

No license file is currently included. Until a license is added by the maintainers, the repository should not be treated as granting permission to reuse, modify, or redistribute the code.
