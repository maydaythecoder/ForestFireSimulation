# ForestFireSimulation

Forest Fire Simulation using the Drossel-Schwabl model

This program simulates forest fires, and was written for the 2011 Physics Project Practical in Goettingen.
The object of study was the phenomenon of self-organized criticality.

## Quick Start (One Command)

**Copy and paste this single block (works on macOS and Linux):**

```bash
cd ~/Documents/Development && git clone https://github.com/ericschlarmann/ForestFireSimulation.git 2>/dev/null || true && cd ForestFireSimulation && rm -rf .git LICENSE 2>/dev/null || true && if command -v xcode-select >/dev/null 2>&1; then SDKROOT=$(xcrun --show-sdk-path 2>/dev/null); if [ -z "$SDKROOT" ]; then g++ -std=c++11 -o forest forestfire.cpp; else clang++ -std=c++11 -stdlib=libc++ -I"$SDKROOT/usr/include/c++/v1" -isysroot "$SDKROOT" -o forest forestfire.cpp; fi; else g++ -std=c++11 -o forest forestfire.cpp 2>/dev/null || g++ -o forest forestfire.cpp; fi && ./forest
```

**Or if you're already in the directory:**

```bash
SDKROOT=$(xcrun --show-sdk-path 2>/dev/null) && if [ -z "$SDKROOT" ]; then g++ -std=c++11 -o forest forestfire.cpp; else clang++ -std=c++11 -stdlib=libc++ -I"$SDKROOT/usr/include/c++/v1" -isysroot "$SDKROOT" -o forest forestfire.cpp; fi && ./forest
```

## Compilation

### Main Simulation (forestfire.cpp)

```bash
g++ -o forest forestfire.cpp
```

### Cluster Analysis Tool (clustersum.cpp)

```bash
g++ -o clustersum clustersum.cpp
```

### Evaluation Tool (evaluation.cpp)

```bash
g++ -o evaluation evaluation.cpp
```

## Usage

### Basic Run (Default Parameters)

```bash
./forest
```

Uses default parameters: L=200, theta=500, steps=200000, equilibriumsteps=100000

### With Custom Theta

```bash
./forest 300
```

Sets theta (growth-to-fire ratio) to 300

### With Theta and Equilibrium Steps

```bash
./forest 300 50000
```

Sets theta=300 and equilibriumsteps=50000

### Full Parameter Control

```bash
./forest <theta> <L> <FFLength> <equilibriumsteps> <steps> <scale>
```

Example:

```bash
./forest 30 200 500 150000 200000 7
```

- `theta`: Growth-to-fire ratio (p/f)
- `L`: Grid side length
- `FFLength`: Maximum spark flight distance
- `equilibriumsteps`: Number of equilibrium steps
- `steps`: Number of measurement steps
- `scale`: Scale factor (how many fields are 20ha)

## Output

The simulation creates a directory named `t<theta>_L<L>_FF<FFLength>_M<scale>/` containing:

- `density.dat`: Tree density over time
- `shape.dat`: Fire cluster statistics
- `clusterstat*.dat`: Cluster size distributions at different times
- `anim-density.gp`: Gnuplot script for density visualization

## Running Cluster Analysis

After running multiple simulations, aggregate cluster statistics:

```bash
./clustersum <theta> <L> <FF> <interval> <steps> <scale>
```

Example:

```bash
./clustersum 30 200 500 400 200000 7
```

## GUI/Visualization

The program uses **gnuplot** for visualization. First install gnuplot:

**macOS:** `brew install gnuplot`  
**Linux:** `sudo apt-get install gnuplot` or `sudo yum install gnuplot`

**Quick GUI (one command):**

```bash
brew install gnuplot && cd t500_L200_FF500_M4 && gnuplot anim-density.gp
```

**Or run individual visualizations:**

```bash
cd t500_L200_FF500_M4
gnuplot anim-density.gp      # Tree density over time
gnuplot anim-cluster.gp      # Cluster statistics
```

**Or use the GUI script:**

```bash
./run_gui.sh t500_L200_FF500_M4
```

## Example Batch Run

See `examplescript.sh` for an example of running multiple simulations with different parameters.
