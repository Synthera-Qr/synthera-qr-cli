#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <sys/time.h>
#include <poll.h>
#include <termios.h>
#include <stdio.h>

int term_columns(void) {
    struct winsize ws;
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == 0 && ws.ws_col > 0) return (int)ws.ws_col;
    const char *c = getenv("COLUMNS");
    if (c) { int v = atoi(c); if (v > 0) return v; }
    return 80;
}

int term_rows(void) {
    struct winsize ws;
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == 0 && ws.ws_row > 0) return (int)ws.ws_row;
    const char *c = getenv("LINES");
    if (c) { int v = atoi(c); if (v > 0) return v; }
    return 24;
}

int term_stdout_is_tty(void) { return isatty(STDOUT_FILENO) ? 1 : 0; }
int term_stdin_is_tty(void) { return isatty(STDIN_FILENO) ? 1 : 0; }

/* Probe kitty graphics protocol. Returns 1 if supported. */
int term_kitty_probe(void) {
    if (!isatty(STDIN_FILENO) || !isatty(STDOUT_FILENO)) return 0;
    struct termios orig, raw;
    if (tcgetattr(STDIN_FILENO, &orig) != 0) return 0;
    raw = orig;
    raw.c_lflag &= ~(ICANON | ECHO);
    raw.c_cc[VMIN] = 0;
    raw.c_cc[VTIME] = 0;
    if (tcsetattr(STDIN_FILENO, TCSANOW, &raw) != 0) return 0;
    const char *q = "\x1b_Ga=q,i=1\x1b\\";
    ssize_t wn = write(STDOUT_FILENO, q, strlen(q));
    (void)wn;
    int found = 0;
    char acc[512];
    size_t nacc = 0;
    struct timeval start, now;
    gettimeofday(&start, NULL);
    for (;;) {
        gettimeofday(&now, NULL);
        long ms = (now.tv_sec - start.tv_sec) * 1000 + (now.tv_usec - start.tv_usec) / 1000;
        if (ms >= 150) break;
        struct pollfd pfd;
        pfd.fd = STDIN_FILENO;
        pfd.events = POLLIN;
        pfd.revents = 0;
        int timeout = (int)(150 - ms);
        int pr = poll(&pfd, 1, timeout);
        if (pr <= 0) break;
        char buf[128];
        ssize_t n = read(STDIN_FILENO, buf, sizeof(buf));
        if (n <= 0) break;
        size_t copy = (size_t)n;
        if (nacc + copy > sizeof(acc) - 1) copy = sizeof(acc) - 1 - nacc;
        if (copy > 0) { memcpy(acc + nacc, buf, copy); nacc += copy; acc[nacc] = '\0'; }
        if (nacc >= 2 && strstr(acc, "OK") != NULL) { found = 1; break; }
    }
    tcsetattr(STDIN_FILENO, TCSANOW, &orig);
    return found;
}

#include <limits.h>
#ifdef __APPLE__
#include <mach-o/dyld.h>
#endif

const char *syntheraqr_exe(void) {
    static char resolved[PATH_MAX];
#ifdef __APPLE__
    char path[PATH_MAX];
    uint32_t size = sizeof(path);
    if (_NSGetExecutablePath(path, &size) != 0) return NULL;
    return realpath(path, resolved);
#elif defined(__linux__)
    return realpath("/proc/self/exe", resolved);
#else
    return NULL;
#endif
}
