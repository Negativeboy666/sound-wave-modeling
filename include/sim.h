#ifndef SIM_H
#define SIM_H

#define WIDTH 300
#define HEIGHT 200
#define STEPS 600

typedef enum {
    CELL_AIR = 0,
    CELL_WALL = 1
} CellType;

typedef struct {
    int width;
    int height;
    double courant;
    double freq;
    int source_x;
    int sensor_x;
    int sensor_y;
    double *u_prev;
    double *u_curr;
    double *u_next;
    unsigned char *mask;
} Sim2D;

Sim2D *sim_create(int width, int height, double courant, double freq,
                  int source_x, int sensor_x, int sensor_y);
void sim_free(Sim2D *sim);
void sim_clear_obstacles(Sim2D *sim);
void sim_add_flat_wall(Sim2D *sim, int x0, int y0, int x1, int y1);
void sim_add_triangle(Sim2D *sim, int x0, int y0, int x1, int y1, int x2, int y2);
void sim_step(Sim2D *sim, int step);
void sim_render_terminal(const Sim2D *sim, int step);
void sim_save_ppm(const Sim2D *sim, const char *filename);

#endif