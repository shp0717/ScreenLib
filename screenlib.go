package ScreenLib

/*
#include "screenlib.h"
*/
import "C"
import "unsafe"

const (
	RESET = 1 << iota
	UNDERLINE
	REVERSE
	BLINK
	DIM
	ITALIC
	STRIKETHROUGH
	HIDDEN
)

type Ticker struct {
	startTimeMs int32
	intervalMs  int32
}

type Winsize struct {
	WsRow    uint16
	WsCol    uint16
	WsXpixel uint16
	WsYpixel uint16
}

func CreateTicker(fps int) *Ticker {
	ticker := C.create_ticker(C.int(fps))
	return &Ticker{
		startTimeMs: int32(ticker._start_time_ms),
		intervalMs:  int32(ticker._interval_ms),
	}
}

func (t *Ticker) StartFrame() {
	C.ticker_start_frame((*C.Ticker)(unsafe.Pointer(t)))
}

func (t *Ticker) EndFrame() {
	C.ticker_end_frame((*C.Ticker)(unsafe.Pointer(t)))
}

func (t *Ticker) Destroy() {
	C.destroy_ticker((*C.Ticker)(unsafe.Pointer(t)))
}

func GetTerminalSize() Winsize {
	size := C.get_terminal_size()
	return Winsize{
		WsRow:    uint16(size.ws_row),
		WsCol:    uint16(size.ws_col),
		WsXpixel: uint16(size.ws_xpixel),
		WsYpixel: uint16(size.ws_ypixel),
	}
}

func ClearScreen() {
	C.clear_screen()
}

func FillScreen(r rune) {
	C.fill_screen(C.char(r))
}

func SetBackgroundRGB(r, g, b int) {
	C.set_background_rgb(C.int(r), C.int(g), C.int(b))
}

func SetBackground256(color uint8) {
	C.set_background_256(C.uchar(color))
}

func ResetStyle() {
	C.reset_style()
}

func HideCursor() {
	C.hide_cursor()
}

func ShowCursor() {
	C.show_cursor()
}

func SetCursorPos(x, y int) {
	C.set_cursor_pos(C.int(x), C.int(y))
}

func MoveCursor(x, y int) {
	C.move_cursor(C.int(x), C.int(y))
}

func SaveCursorPos() {
	C.save_cursor_pos()
}

func RestoreCursorPos() {
	C.restore_cursor_pos()
}

func SetTextColor256(color uint8) {
	C.set_text_color_256(C.uchar(color))
}

func SetTextColorRGB(r, g, b int) {
	C.set_text_color_rgb(C.int(r), C.int(g), C.int(b))
}

func AddTextStyle(style int) {
	C.add_text_style(C.int(style))
}

func RemoveTextStyle(style int) {
	C.remove_text_style(C.int(style))
}

func AddStyle(style uint8) {
	C.add_style(C.uchar(style))
}

func ClearLine() {
	C.clear_line()
}

func DrawPoint(x, y int, r rune) {
	C.draw_point(C.int(x), C.int(y), C.char(r))
}

func DrawLine(x1, y1, x2, y2 int, r rune) {
	C.draw_line(C.int(x1), C.int(y1), C.int(x2), C.int(y2), C.char(r))
}

func DrawRect(x, y, width, height int, r rune) {
	C.draw_rect(C.int(x), C.int(y), C.int(width), C.int(height), C.char(r))
}

func DrawCircle(x, y, radius int, r rune) {
	C.draw_circle(C.int(x), C.int(y), C.int(radius), C.char(r))
}
