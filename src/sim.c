#include "sim.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

static int idx(const Sim2D *sim, int x, int y) {
    return y * sim->width + x;
}

static int in_bounds(const Sim2D *sim, int x, int y) {
    return x >= 0 && x < sim->width && y >= 0 && y < sim->height;
}

Sim2D *sim_create(int width, int height, double courant, double freq,
                  int source_x, int sensor_x, int sensor_y) {
    Sim2D *sim = (Sim2D *)calloc(1, sizeof(Sim2D));
    if (!sim) return NULL;

    sim->width = width;
    sim->height = height;
    sim->courant = courant;
    sim->freq = freq;
    sim->source_x = source_x;
    sim->sensor_x = sensor_x;
    sim->sensor_y = sensor_y;

    size_t n = (size_t)width * (size_t)height;
    sim->u_prev = (double *)calloc(n, sizeof(double));
    sim->u_curr = (double *)calloc(n, sizeof(double));
    sim->u_next = (double *)calloc(n, sizeof(double));
    sim->mask = (unsigned char *)calloc(n, sizeof(unsigned char));

    if (!sim->u_prev || !sim->u_curr || !sim->u_next || !sim->mask) {
        sim_free(sim);
        return NULL;
    }

    return sim;
}

void sim_free(Sim2D *sim) {
    if (!sim) return;
    free(sim->u_prev);
    free(sim->u_curr);
    free(sim->u_next);
    free(sim->mask);
    free(sim);
}

void sim_clear_obstacles(Sim2D *sim) {
    if (!sim) return;
    size_t n = (size_t)sim->width * (size_t)sim->height;
    for (size_t i = 0; i < n; i++) {
        sim->mask[i] = CELL_AIR;
    }
}

void sim_add_flat_wall(Sim2D *sim, int x0, int y0, int x1, int y1) {
    if (!sim) return;

    int dx = abs(x1 - x0);
    int dy = abs(y1 - y0);
    int sx = (x0 < x1) ? 1 : -1;
    int sy = (y0 < y1) ? 1 : -1;
    int err = dx - dy;

    int x = x0;
    int y = y0;

    while (1) {
        if (in_bounds(sim, x, y)) {
            sim->mask[idx(sim, x, y)] = CELL_WALL;
        }
        if (x == x1 && y == y1) break;
        int e2 = 2 * err;
        if (e2 > -dy) {
            err -= dy;
            x += sx;
        }
        if (e2 < dx) {
            err += dx;
            y += sy;
        }
    }
}

static double edge_fn(int ax, int ay, int bx, int by, int px, int py) {
    return (double)(px - ax) * (double)(by - ay) -
           (double)(py - ay) * (double)(bx - ax);
}

void sim_add_triangle(Sim2D *sim, int x0, int y0, int x1, int y1, int x2, int y2) {
    if (!sim) return;

    int min_x = x0;
    if (x1 < min_x) min_x = x1;
    if (x2 < min_x) min_x = x2;
    if (min_x < 1) min_x = 1;

    int max_x = x0;
    if (x1 > max_x) max_x = x1;
    if (x2 > max_x) max_x = x2;
    if (max_x > sim->width - 2) max_x = sim->width - 2;

    int min_y = y0;
    if (y1 < min_y) min_y = y1;
    if (y2 < min_y) min_y = y2;
    if (min_y < 1) min_y = 1;

    int max_y = y0;
    if (y1 > max_y) max_y = y1;
    if (y2 > max_y) max_y = y2;
    if (max_y > sim->height - 2) max_y = sim->height - 2;

    double area = edge_fn(x0, y0, x1, y1, x2, y2);
    if (fabs(area) < 1e-9) return;

    for (int y = min_y; y <= max_y; y++) {
        for (int x = min_x; x <= max_x; x++) {
            double w0 = edge_fn(x1, y1, x2, y2, x, y);
            double w1 = edge_fn(x2, y2, x0, y0, x, y);
            double w2 = edge_fn(x0, y0, x1, y1, x, y);

            int inside = (area > 0.0)
                             ? (w0 >= 0.0 && w1 >= 0.0 && w2 >= 0.0)
                             : (w0 <= 0.0 && w1 <= 0.0 && w2 <= 0.0);

            if (inside) {
                sim->mask[idx(sim, x, y)] = CELL_WALL;
            }
        }
    }
}

void sim_step(Sim2D *sim, int step) {
    if (!sim) return;

    double c2 = sim->courant * sim->courant;

    /* Frontera absorbente simple de primer orden en los bordes exteriores */
    for (int x = 0; x < sim->width; x++) {
        sim->u_next[idx(sim, x, 0)] =
            sim->u_curr[idx(sim, x, 1)] +
            (sim->courant - 1.0) / (sim->courant + 1.0) *
                (sim->u_next[idx(sim, x, 1)] - sim->u_curr[idx(sim, x, 0)]);

        sim->u_next[idx(sim, x, sim->height - 1)] =
            sim->u_curr[idx(sim, x, sim->height - 2)] +
            (sim->courant - 1.0) / (sim->courant + 1.0) *
                (sim->u_next[idx(sim, x, sim->height - 2)] -
                 sim->u_curr[idx(sim, x, sim->height - 1)]);
    }

    for (int y = 0; y < sim->height; y++) {
        sim->u_next[idx(sim, 0, y)] =
            sim->u_curr[idx(sim, 1, y)] +
            (sim->courant - 1.0) / (sim->courant + 1.0) *
                (sim->u_next[idx(sim, 1, y)] - sim->u_curr[idx(sim, 0, y)]);

        sim->u_next[idx(sim, sim->width - 1, y)] =
            sim->u_curr[idx(sim, sim->width - 2, y)] +
            (sim->courant - 1.0) / (sim->courant + 1.0) *
                (sim->u_next[idx(sim, sim->width - 2, y)] -
                 sim->u_curr[idx(sim, sim->width - 1, y)]);
    }

    /* Actualización interior 2D FDTD */
    for (int y = 1; y < sim->height - 1; y++) {
        for (int x = 1; x < sim->width - 1; x++) {
            int k = idx(sim, x, y);
            if (sim->mask[k] == CELL_WALL) {
                sim->u_next[k] = 0.0;
                continue;
            }

            double laplacian = sim->u_curr[idx(sim, x + 1, y)] +
                               sim->u_curr[idx(sim, x - 1, y)] +
                               sim->u_curr[idx(sim, x, y + 1)] +
                               sim->u_curr[idx(sim, x, y - 1)] -
                               4.0 * sim->u_curr[k];

            sim->u_next[k] = 2.0 * sim->u_curr[k] - sim->u_prev[k] + c2 * laplacian;
        }
    }

    /* Fuente de onda plana armónica en source_x */
    if (sim->source_x > 0 && sim->source_x < sim->width - 1) {
        double envelope = (step < 40) ? (double)step / 40.0 : 1.0;
        double wave = envelope * sin(2.0 * M_PI * sim->freq * (double)step);
        for (int y = 1; y < sim->height - 1; y++) {
            int k = idx(sim, sim->source_x, y);
            if (sim->mask[k] != CELL_WALL) {
                sim->u_next[k] = wave;
            }
        }
    }

    /* Rotar buffers */
    double *tmp = sim->u_prev;
    sim->u_prev = sim->u_curr;
    sim->u_curr = sim->u_next;
    sim->u_next = tmp;
}

void sim_render_terminal(const Sim2D *sim, int step) {
    int step_x = 3;
    int step_y = 6;

    printf("\033[H");
    printf("\033[1m2D Wave FDTD\033[0m | Paso: %4d/%d | C: %.2f | Sensor (%d,%d): %+.4f\033[K\n",
           step, STEPS, sim->courant, sim->sensor_x, sim->sensor_y,
           sim->u_curr[idx(sim, sim->sensor_x, sim->sensor_y)]);

    for (int y = 0; y < sim->height; y += step_y) {
        for (int x = 0; x < sim->width; x += step_x) {
            int k = idx(sim, x, y);

            if (abs(x - sim->sensor_x) <= step_x / 2 &&
                abs(y - sim->sensor_y) <= step_y / 2) {
                printf("\033[38;2;255;215;0m◆\033[0m");
                continue;
            }

            if (sim->mask[k] == CELL_WALL) {
                printf("\033[38;2;150;155;165m█\033[0m");
                continue;
            }

            double val = sim->u_curr[k];
            double mag = fabs(val);
            if (mag > 1.0) mag = 1.0;

            const char *glyph = " ";
            if (mag > 0.55)      glyph = "█";
            else if (mag > 0.30) glyph = "▓";
            else if (mag > 0.12) glyph = "▒";
            else if (mag > 0.03) glyph = "░";

            if (val >= 0.0) {
                int r = 255;
                int gb = (int)(255.0 * (1.0 - 0.75 * mag));
                printf("\033[38;2;%d;%d;%dm%s\033[0m", r, gb, gb, glyph);
            } else {
                int rb = (int)(255.0 * (1.0 - 0.75 * mag));
                int b = 255;
                printf("\033[38;2;%d;%d;%dm%s\033[0m", rb, rb, b, glyph);
            }
        }
        printf("\033[K\n");
    }
    fflush(stdout);
}

void sim_save_ppm(const Sim2D *sim, const char *filename) {
    if (!sim || !filename) return;

    FILE *fp = fopen(filename, "wb");
    if (!fp) return;

    fprintf(fp, "P6\n%d %d\n255\n", sim->width, sim->height);

    for (int y = 0; y < sim->height; y++) {
        for (int x = 0; x < sim->width; x++) {
            int k = idx(sim, x, y);
            unsigned char r = 0, g = 0, b = 0;

            if (sim->mask[k] == CELL_WALL) {
                r = 150;
                g = 155;
                b = 165;
            } else {
                double val = sim->u_curr[k];
                double mag = fabs(val);
                if (mag > 1.0) mag = 1.0;

                if (val >= 0.0) {
                    r = 255;
                    g = (unsigned char)(255.0 * (1.0 - 0.8 * mag));
                    b = (unsigned char)(255.0 * (1.0 - 0.8 * mag));
                } else {
                    r = (unsigned char)(255.0 * (1.0 - 0.8 * mag));
                    g = (unsigned char)(255.0 * (1.0 - 0.8 * mag));
                    b = 255;
                }
            }

            fputc(r, fp);
            fputc(g, fp);
            fputc(b, fp);
        }
    }

    fclose(fp);
}