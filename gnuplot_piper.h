#ifndef GNUPLOT_PIPER_H
#define GNUPLOT_PIPER_H

#include <stdio.h>
#include <stddef.h>

#define MAX_SERIES 16

typedef struct {
    double x;
    double y;
} Point2D;

typedef struct {
    const double *x;
    const double *y;
    size_t n;
    char label[64];
    char style[32];
} DataSeries;

typedef struct {
    FILE *pipe;
    DataSeries series[MAX_SERIES];
    size_t series_count;
} GnuplotSession;

// Core API
GnuplotSession* gnuplot_init(void);
void gnuplot_close(GnuplotSession *session);
void gnuplot_cmd(GnuplotSession *session, const char *format, ...);

// Matplotlib-style API
void gnuplot_plot(GnuplotSession *session, const double *x, const double *y, size_t n, const char *label, const char *style);
void gnuplot_show(GnuplotSession *session);

// Helpers
void gnuplot_title(GnuplotSession *session, const char *title);
void gnuplot_xlabel(GnuplotSession *session, const char *label);
void gnuplot_ylabel(GnuplotSession *session, const char *label);
void gnuplot_grid(GnuplotSession *session, int enable);

#endif
