# Matrix Multiplier — GTK3 GUI in C

A desktop GUI application for matrix multiplication, built with **C + GTK3**.  
Dark terminal-inspired theme with dynamic input grids and real-time validation.

![screenshot placeholder](screenshot.png)

## Features

- Dynamic matrix input grids (up to 8×8)
- Real-time dimension compatibility check
- Clean dark theme via GTK CSS
- Separated logic (`matrix.c`) from UI (`main.c`)

## Project Structure

```
matrix-gui/
├── src/
│   ├── main.c      # GTK3 GUI — window, widgets, callbacks
│   ├── matrix.c    # Pure C matrix multiplication logic
│   └── matrix.h    # Matrix struct and function declarations
├── Makefile
└── README.md
```

## Dependencies

- GCC
- GTK3 development libraries

**Ubuntu / Debian:**
```bash
sudo apt install build-essential libgtk-3-dev
```

**Fedora / RHEL:**
```bash
sudo dnf install gcc gtk3-devel
```

**Arch Linux:**
```bash
sudo pacman -S gcc gtk3
```

## Build & Run

```bash
# Build
make

# Run
./matrix_gui

# Or build and run in one step
make run

# Clean build artifacts
make clean
```

## How to Use

1. **Set dimensions** for Matrix A and Matrix B using the spin buttons
2. Click **Generate** to create the input grids
3. **Enter values** in each cell (default is 0)
4. Click **× MULTIPLY** to compute the result
5. The result matrix appears below — or an error if dimensions are incompatible

> **Note:** Matrix multiplication requires A columns == B rows.
> A valid example: A is 2×3 and B is 3×4 → result is 2×4.

## Algorithm

Standard O(n³) matrix multiplication:

```
C[i][j] = sum over k of ( A[i][k] * B[k][j] )
```

Supports integer matrices up to size 8×8.
