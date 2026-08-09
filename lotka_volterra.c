#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <gnuplot_piper.h>

#define NUM_STEPS 2000
#define NUM_CURVES 3

typedef struct { double x; double y; } State;

State derivatives(State s, double alpha, double beta, double gamma, double delta) {
    return (State){ alpha * s.x - beta * s.x * s.y, delta * s.x * s.y - gamma * s.y };
}

State rk4_step(State s, double dt, double alpha, double beta, double gamma, double delta) {
    State k1 = derivatives(s, alpha, beta, gamma, delta);
    State k2 = derivatives((State){s.x + 0.5*dt*k1.x, s.y + 0.5*dt*k1.y}, alpha, beta, gamma, delta);
    State k3 = derivatives((State){s.x + 0.5*dt*k2.x, s.y + 0.5*dt*k2.y}, alpha, beta, gamma, delta);
    State k4 = derivatives((State){s.x + dt*k3.x, s.y + dt*k3.y}, alpha, beta, gamma, delta);
    return (State){ s.x + (dt/6.0)*(k1.x + 2*k2.x + 2*k3.x + k4.x), s.y + (dt/6.0)*(k1.y + 2*k2.y + 2*k3.y + k4.y) };
}

int main(void) {
    double dt = 0.01;
    State initial_state = {10.0, 5.0};
    double alpha = 1.1, beta = 0.4, delta = 0.1;
    double gammas[NUM_CURVES] = {0.2, 0.4, 0.8};

    double t_data[NUM_STEPS];
    double x_data[NUM_CURVES][NUM_STEPS];

    for (int c = 0; c < NUM_CURVES; c++) {
        State current = initial_state;
        for (int i = 0; i < NUM_STEPS; i++) {
            if (c == 0) t_data[i] = i * dt;
            x_data[c][i] = current.x;
            current = rk4_step(current, dt, alpha, beta, gammas[c], delta);
        }
    }

    GnuplotSession *gp = gnuplot_init();
    gnuplot_cmd(gp, "set terminal x11 persist"); // Force display driver
    gnuplot_title(gp, "Lotka-Volterra: Prey Population Dynamics");
    gnuplot_xlabel(gp, "Time (t)");
    gnuplot_ylabel(gp, "Prey Population (x)");
    gnuplot_grid(gp, 1);

    // Clean Matplotlib-style calls!
    gnuplot_plot(gp, t_data, x_data[0], NUM_STEPS, "gamma = 0.20", "lines");
    gnuplot_plot(gp, t_data, x_data[1], NUM_STEPS, "gamma = 0.40", "lines");
    gnuplot_plot(gp, t_data, x_data[2], NUM_STEPS, "gamma = 0.80", "lines");

    // Render all buffered series at once
    gnuplot_show(gp);

    printf("Press ENTER to close plot...\n");
    getchar();

    gnuplot_close(gp);
    return 0;
}
