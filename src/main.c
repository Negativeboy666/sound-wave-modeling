#include "sim.h"
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    Sim2D *sim = sim_create(WIDTH, HEIGHT, 0.5, 0.04, 15, 220, 100);
    if (!sim) {
        fprintf(stderr, "Error al inicializar la simulación.\n");
        return 1;
    }

    sim_add_flat_wall(sim, 110, 20, 110, 75);
    sim_add_triangle(sim,
                     135, 95,
                     175, 70,
                     175, 120);

    FILE *csv = fopen("output/sensor_data.csv", "w");
    if (csv) {
        fprintf(csv, "step,amplitude\n");
    }

    for (int t = 0; t < STEPS; t++) {
        sim_step(sim, t);

        if (csv) {
            double reading = sim->u_curr[sim->sensor_y * sim->width + sim->sensor_x];
            fprintf(csv, "%d,%.6f\n", t, reading);
        }

        if (t % 10 == 0) {
            char fname[128];
            snprintf(fname, sizeof(fname), "output/frame_%04d.ppm", t);
            sim_save_ppm(sim, fname);
        }
    }

    if (csv) fclose(csv);
    sim_free(sim);

    int py_status = system("python3 make_animation.py");
    if (py_status != 0) {
        py_status = system(".venv/bin/python make_animation.py");
    }

    if (py_status == 0) {
        system("cmd.exe /c start \"\" \"output\\wave_simulation.gif\"");
    } else {
        fprintf(stderr, "No se pudo generar el GIF con make_animation.py.\n");
        return 1;
    }

    return 0;
}