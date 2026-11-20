# 2D Plane Wave Simulation and Acoustic Interference

## Project Description
This project belongs to the **Modeling and Simulation** course and aims to numerically simulate the propagation of a **two-dimensional (2D) plane wave** within a virtual space, analyzing its interaction with a **flat surface** and a **triangular obstacle**.

The system solves the **2D Wave Equation** over a grid, making it possible to naturally observe fundamental wave phenomena such as reflection off walls, bending around edges (diffraction), and **constructive and destructive interference**, while recording the resulting signal at a virtual measurement point (sensor).

---

## Theoretical Background and Mathematical Model

### 1. The 2D Wave Equation
The propagation of a wave `u(x, y, t)` in a uniform medium is described by the partial differential wave equation:

```text
d²u / dt² = c² * (d²u / dx² + d²u / dy²)
```

Where:
* **`u(x, y, t)`**: Wave amplitude or displacement at coordinate `(x, y)` and time `t`.
* **`c`**: Speed at which the wave travels through the medium.

### 2. How Does the Simulation Work? (FDTD Method)
Since a computer cannot calculate infinitely many points in space or time, we divide the simulation area into a **grid** of small cells and advance time in **short steps** (`dt`), much like frames in a movie. This approach is known as **Finite-Difference Time-Domain (FDTD)**.

The rule for calculating what happens in each cell is very intuitive:
* To find a cell's amplitude at the **next time step**, the program checks its value at the **current step**, its value at the **previous step**, and the influence of its **four immediate neighbors** (up, down, left, and right).
* That way, when a cell rises, it "pulls" on its neighbors in the next step, allowing the disturbance to travel across the grid naturally.

The formula that applies this rule to each cell `(i, j)` is:

```text
u_future[i][j] = 2 * u_current[i][j] - u_past[i][j] + C² * (
    u_current[i+1][j] + u_current[i-1][j] +
    u_current[i][j+1] + u_current[i][j-1] - 4 * u_current[i][j]
)
```

Where `C` is a tuning constant (called the *Courant number*) that relates the wave speed to the cell size and time step. To keep the simulation stable and avoid numerical blow-up, this value must stay below `0.707`.

### 3. Interference at a Virtual Point
When the wavefront hits the flat surface and the triangular obstacle, part of the wave bounces back (reflection) and part bends around the corners (diffraction). At an observation point `(i_s, j_s)` placed inside the grid, the measured signal is the sum of all waves reaching that spot:
* **Constructive interference:** Two or more wave crests arrive in phase, adding their amplitudes together and producing a stronger signal.
* **Destructive interference:** The crest of one wave meets the trough of another, canceling each other out and reducing the amplitude.

---

