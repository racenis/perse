#include "textbutton.h"

#include "../utils.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commctrl.h>

void perse_TextButtonCreate(perse_widget_t* widget) {
	const char* text = "libperse button";
	int enabled = 1;
	
	perse_prop_str(text, TEXT, widget, TEXT_BUTTON)
	perse_prop_bool(enabled, ENABLED, widget, TEXT_BUTTON)
	
	int position_x = widget->actual_pos.x;
	int position_y = widget->actual_pos.y;
	perse_widget_t* w = parent_offset(widget, &position_x, &position_y);
	
	HWND hwnd = CreateWindow( 
		"BUTTON",
		text,
		WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
		position_x, position_y,
		widget->current_size.w, widget->current_size.h,
		w->system,
		(HMENU)(long long)AllocateIndex(widget),
		(HINSTANCE)GetWindowLongPtr(w->system, GWLP_HINSTANCE), 
		NULL
	);
	
	if (hwnd == NULL) {
		perse_Log("ERROR WIN32:: TEXT_BUTTON CreateWindow failed\n");
		return;
	}
	
	HFONT font = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
	SendMessage(hwnd, WM_SETFONT, (WPARAM)font, TRUE);
	
	if (!enabled) {
		EnableWindow(hwnd, FALSE);
	}
	
	widget->system = hwnd;
}

void perse_TextButtonDestroy(perse_widget_t* widget) {
	perse_Log("ERROR WIN32:: perse_TextButtonDestroy() not implemented!\n");
}

void perse_TextButtonSetProperty(perse_widget_t* widget, perse_property_t* p) {
	if (p->name == PERSE_NAME_TEXT && p->type == PERSE_TYPE_STRING) {
		SetWindowText(widget->system,  p->string);
	}
	if (p->name == PERSE_NAME_ENABLED && p->type == PERSE_TYPE_BOOLEAN) {
		EnableWindow(widget->system,  p->boolean);
	}
}

void perse_TextButtonSetSizePos(perse_widget_t* widget) {
	perse_Log("ERROR WIN32:: perse_TextButtonSetSizePos() not implemented!\n");
}

void perse_TextButtonProcessCommand(perse_widget_t* widget, int wmEvent, long long wParam, long long lParam) {
	switch (wmEvent) {
		case BN_CLICKED: {
			perse_property_t* p = prop(PERSE_NAME_ON_CLICK, widget);
			if (!p) {
				perse_Log("ERROR WIN32:: perse_WindowProc button on click missing\n");
			} else if (p->type != PERSE_TYPE_CALLBACK) {
				perse_Log("ERROR WIN32:: perse_WindowProc button on click wrong type\n");
			} else {
				p->callback(widget, NULL);
			}
		} break;
	}
}