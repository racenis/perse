#include "arrowbutton.h"

#include "../utils.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commctrl.h>

void perse_ArrowButtonCreate(perse_widget_t* widget) {
	int position_x = widget->actual_pos.x;
	int position_y = widget->actual_pos.y;
	perse_widget_t* w = parent_offset(widget, &position_x, &position_y);
	
	HWND hwnd = CreateWindow( 
		"BUTTON",
		"",
		WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_OWNERDRAW,
		position_x, position_y,
		widget->current_size.w, widget->current_size.h,
		w->system,
		(HMENU)(long long)AllocateIndex(widget),
		(HINSTANCE)GetWindowLongPtr(w->system, GWLP_HINSTANCE), 
		NULL
	);
	
	if (hwnd == NULL) {
		perse_Log("ERROR WIN32:: ARROW_BUTTON CreateWindow failed\n");
		return;
	}

	HFONT font = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
	SendMessage(hwnd, WM_SETFONT, (WPARAM)font, TRUE);
	
	widget->system = hwnd;
}

void perse_ArrowButtonDestroy(perse_widget_t* widget) {
	
}

void perse_ArrowButtonSetProperty(perse_widget_t* widget, perse_property_t* p) {
	if (p->name == PERSE_NAME_DIRECTION_STYLE) {
		InvalidateRect(widget->system, NULL, TRUE);
	}
}

void perse_ArrowButtonSetSizePos(perse_widget_t* widget) {
	
}

void perse_ArrowButtonProcessCommand(perse_widget_t* widget, int wmEvent, long long wParam, long long lParam) {
	
}