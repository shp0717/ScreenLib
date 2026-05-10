#include "screenlib.h"

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

winsize get_terminal_size(void) {
    winsize w;
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
    return w;
}

void clear_screen(void) {
    printf("\033[H\033[2J\033[3J");
}

void fill_screen(char c) {
    clear_screen();
    winsize w = get_terminal_size();
    char *line = (char *)malloc(w.ws_col + 1);
    for (int i = 0; i < w.ws_col; i++) {
        line[i] = c;
    }
    line[w.ws_col] = '\0';
    for (int i = 0; i < w.ws_row; i++) {
        printf("%s", line);
        if (i < w.ws_row - 1) {
            putchar('\n');
        }
    }
    free(line);
    refresh_screen();
}

void set_background_256(unsigned char color) {
    printf("\033[48;5;%dm", color);
}

void set_background_rgb(int r, int g, int b) {
    printf("\033[48;2;%d;%d;%dm", r, g, b);
}

void reset_style(void) {
    printf("\033[0m");
}

void hide_cursor(void) {
    printf("\033[?25l");
}

void show_cursor(void) {
    printf("\033[?25h");
}

void set_cursor_pos(int x, int y) {
    printf("\033[%d;%dH", y, x);
}

void move_cursor(int x, int y) {
    if (y > 0) {
        printf("\033[%dB", y); // Move down
    } else if (y < 0) {
        printf("\033[%dA", -y); // Move up
    }
    if (x > 0) {
        printf("\033[%dC", x); // Move right
    } else if (x < 0) {
        printf("\033[%dD", -x); // Move left
    }
}

void save_cursor_pos(void) {
    printf("\033[s");
}

void restore_cursor_pos(void) {
    printf("\033[u");
}

void set_text_color_256(unsigned char color) {
    printf("\033[38;5;%dm", color);
}

void set_text_color_rgb(int r, int g, int b) {
    printf("\033[38;2;%d;%d;%dm", r, g, b);
}

void add_text_style(int style) {
    if (style & BOLD) {
        printf("\033[1m");
    }
    if (style & UNDERLINE) {
        printf("\033[4m");
    }
    if (style & REVERSE) {
        printf("\033[7m");
    }
    if (style & BLINK) {
        printf("\033[5m");
    }
    if (style & DIM) {
        printf("\033[2m");
    }
    if (style & ITALIC) {
        printf("\033[3m");
    }
    if (style & STRIKETHROUGH) {
        printf("\033[9m");
    }
    if (style & HIDDEN) {
        printf("\033[8m");
    }
}

void remove_text_style(int style) {
    if (style & BOLD) {
        printf("\033[22m");
    }
    if (style & UNDERLINE) {
        printf("\033[24m");
    }
    if (style & REVERSE) {
        printf("\033[27m");
    }
    if (style & BLINK) {
        printf("\033[25m");
    }
    if (style & DIM) {
        printf("\033[22m");
    }
    if (style & ITALIC) {
        printf("\033[23m");
    }
    if (style & STRIKETHROUGH) {
        printf("\033[29m");
    }
    if (style & HIDDEN) {
        printf("\033[28m");
    }
}

void add_style(unsigned char style) {
    printf("\033[%dm", style);
}

void clear_line(void) {
    printf("\033[2K");
}

void draw_point(int x, int y, char c) {
    set_cursor_pos(x, y);
    putchar(c);
}

void draw_line(int x1, int y1, int x2, int y2, char c) {
    int dx = x2 - x1;
    int dy = y2 - y1;
    int steps = (abs(dx) > abs(dy)) ? abs(dx) : abs(dy);
    for (int i = 0; i <= steps; i++) {
        int x = x1 + i * dx / steps;
        int y = y1 + i * dy / steps;
        draw_point(x, y, c);
    }
}

void draw_rect(int x, int y, int width, int height, char c) {
    for (int dx = 0; dx < width; dx++) {
        for (int dy = 0; dy < height; dy++) {
            draw_point(x + dx, y + dy, c);
        }
    }
}

void draw_circle(int centerX, int centerY, int radius, char c) {
    for (int y = -radius; y <= radius; y++) {
        for (int x = -radius; x <= radius; x++) {
            if (x * x + y * y <= radius * radius) {
                draw_point(centerX + x, centerY + y, c);
            }
        }
    }
}

Ticker* create_ticker(int fps) {
    Ticker* ticker = (Ticker*)malloc(sizeof(Ticker));
    ticker->_start_time_ms = (int)(clock() * 1000 / CLOCKS_PER_SEC);
    ticker->_interval_ms = 1000 / fps;
    return ticker;
}

void ticker_start_frame(Ticker* ticker) {
    ticker->_start_time_ms = (int)(clock() * 1000 / CLOCKS_PER_SEC);
}

void ticker_end_frame(Ticker* ticker) {
    int elapsed_ms = (int)(clock() * 1000 / CLOCKS_PER_SEC) - ticker->_start_time_ms;
    int sleep_time_ms = ticker->_interval_ms - elapsed_ms;
    refresh_screen();
    if (sleep_time_ms > 0) {
        usleep(sleep_time_ms * 1000);
    }
}

void destroy_ticker(Ticker* ticker) {
    free(ticker);
}

void delay(int ms) {
    usleep(ms * 1000);
}

void refresh_screen(void) {
    fflush(stdout);
}
