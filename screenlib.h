#ifndef SCREENLIB_C_LIB_H
#define SCREENLIB_C_LIB_H

#include <sys/ioctl.h>

#define BOLD          1
#define UNDERLINE     2
#define REVERSE       4
#define BLINK         8
#define DIM           16
#define ITALIC        32
#define STRIKETHROUGH 64
#define HIDDEN        128

typedef struct Ticker  Ticker;
typedef struct winsize winsize;

struct Ticker {
    int _start_time_ms;
    int _interval_ms;
};

struct winsize get_terminal_size(void);
void clear_screen(void);
void fill_screen(char c);
void set_background_256(unsigned char color);
void set_background_rgb(int r, int g, int b);
void reset_style(void);
void hide_cursor(void);
void show_cursor(void);
void set_cursor_pos(int x, int y);
void move_cursor(int x, int y);
void save_cursor_pos(void);
void restore_cursor_pos(void);
void set_text_color_256(unsigned char color);
void set_text_color_rgb(int r, int g, int b);
void add_text_style(int style);
void remove_text_style(int style);
void add_style(unsigned char style);
void clear_line(void);
void draw_point(int x, int y, char c);
void draw_line(int x1, int y1, int x2, int y2, char c);
void draw_rect(int x, int y, int width, int height, char c);
void draw_circle(int centerX, int centerY, int radius, char c);

struct Ticker* create_ticker(int fps);
void ticker_start_frame(struct Ticker* ticker);
void ticker_end_frame(struct Ticker* ticker);
void destroy_ticker(struct Ticker* ticker);

void delay(int ms);
void refresh_screen(void);
#endif
