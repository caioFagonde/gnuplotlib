#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include "gnuplot_piper.h"

GnuplotSession* gnuplot_init(void) {
    GnuplotSession *session = calloc(1, sizeof(GnuplotSession));
    if (!session) return NULL;

    session->pipe = popen("gnuplot -persistent", "w");
    if (!session->pipe) {
        free(session);
        return NULL;
    }
    return session;
}

void gnuplot_close(GnuplotSession *session) {
    if (!session) return;
    if (session->pipe) {
        fprintf(session->pipe, "exit\n");
        fflush(session->pipe);
        pclose(session->pipe);
    }
    free(session);
}

void gnuplot_cmd(GnuplotSession *session, const char *format, ...) {
    if (!session || !session->pipe) return;
    va_list args;
    va_start(args, format);
    vfprintf(session->pipe, format, args);
    va_end(args);
    fprintf(session->pipe, "\n");
    fflush(session->pipe);
}

// Buffers dataset details in session memory (like matplotlib.pyplot.plot)
void gnuplot_plot(GnuplotSession *session, const double *x, const double *y, size_t n, const char *label, const char *style) {
    if (!session || session->series_count >= MAX_SERIES) return;

    DataSeries *s = &session->series[session->series_count++];
    s->x = x;
    s->y = y;
    s->n = n;
    strncpy(s->label, label ? label : "", sizeof(s->label) - 1);
    strncpy(s->style, style ? style : "lines", sizeof(s->style) - 1);
}

// Executes rendering across all buffered datasets (like matplotlib.pyplot.show)
void gnuplot_show(GnuplotSession *session) {
    if (!session || !session->pipe || session->series_count == 0) return;

    // 1. Build plot command header
    fprintf(session->pipe, "plot ");
    for (size_t i = 0; i < session->series_count; i++) {
        DataSeries *s = &session->series[i];
        fprintf(session->pipe, "'-' binary record=%zu format='%%double%%double' using 1:2 with %s title '%s'%s",
                s->n, s->style, s->label, (i == session->series_count - 1) ? "\n" : ", ");
    }
    fflush(session->pipe);

    // 2. Stream binary payloads sequentially
    for (size_t i = 0; i < session->series_count; i++) {
        DataSeries *s = &session->series[i];
        Point2D *pts = malloc(s->n * sizeof(Point2D));
        for (size_t j = 0; j < s->n; j++) {
            pts[j].x = s->x[j];
            pts[j].y = s->y[j];
        }
        fwrite(pts, sizeof(Point2D), s->n, session->pipe);
        fflush(session->pipe);
        free(pts);
    }

    // Reset buffer count for subsequent plots
    session->series_count = 0;
}

void gnuplot_title(GnuplotSession *session, const char *title) { gnuplot_cmd(session, "set title '%s'", title); }
void gnuplot_xlabel(GnuplotSession *session, const char *label) { gnuplot_cmd(session, "set xlabel '%s'", label); }
void gnuplot_ylabel(GnuplotSession *session, const char *label) { gnuplot_cmd(session, "set ylabel '%s'", label); }
void gnuplot_grid(GnuplotSession *session, int enable) { gnuplot_cmd(session, enable ? "set grid" : "unset grid"); }
