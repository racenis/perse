#include "radiobutton.h"

#include "../utils.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commctrl.h>

void perse_RadioButtonCreate(perse_widget_t* widget) {
	perse_property_t* p = NULL;
	const char* text = "libperse radio button";
	perse_prop_str(text, TEXT, widget, RADIO_BUTTON)
	
	int selected = 0;
	perse_prop_bool(selected, SELECTED, widget, RADIO_BUTTON)
	
	int enabled = 1;
	perse_prop_bool(enabled, ENABLED, widget, RADIO_BUTTON)
	
	int position_x = widget->actual_pos.x;
	int position_y = widget->actual_pos.y;
	perse_widget_t* w = parent_offset(widget, &position_x, &position_y);
	
	HWND hwnd = CreateWindow( 
		"BUTTON",
		text,
		WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_AUTORADIOBUTTON,
		position_x, position_y,
		widget->current_size.w, widget->current_size.h,
		w->system,
		(HMENU)(long long)AllocateIndex(widget),
		(HINSTANCE)GetWindowLongPtr(w->system, GWLP_HINSTANCE), 
		NULL
	);
	
	if (hwnd == NULL) {
		perse_Log("ERROR WIN32:: RADIO_BUTTON CreateWindow failed\n");
		return;
	}

	HFONT font = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
	SendMessage(hwnd, WM_SETFONT, (WPARAM)font, TRUE);
	
	if (selected) {
		SendMessage(hwnd, BM_SETCHECK, BST_CHECKED, 0);
	} else {
		SendMessage(hwnd, BM_SETCHECK, BST_UNCHECKED, 0);
	}
	
	if (!enabled) {
		EnableWindow(hwnd, FALSE);
	}
	
	widget->system = hwnd;
}

void perse_RadioButtonDestroy(perse_widget_t* widget) {
	perse_Log("ERROR WIN32:: perse_RadioButtonDestroy() not implemented!\n");
}

void perse_RadioButtonSetProperty(perse_widget_t* widget, perse_property_t* p) {
	if (p->name == PERSE_NAME_TEXT && p->type == PERSE_TYPE_STRING) {
		SetWindowText(widget->system,  p->string);
	}
	if (p->name == PERSE_NAME_SELECTED && p->type == PERSE_TYPE_BOOLEAN) {
		if (p->boolean) {
			SendMessage(widget->system, BM_SETCHECK, BST_CHECKED, 0);
		} else {
			SendMessage(widget->system, BM_SETCHECK, BST_UNCHECKED, 0);
		}
	}
	if (p->name == PERSE_NAME_ENABLED && p->type == PERSE_TYPE_BOOLEAN) {
		EnableWindow(widget->system,  p->boolean);
	}
}

void perse_RadioButtonSetSizePos(perse_widget_t* widget) {
	perse_Log("ERROR WIN32:: perse_RadioButtonSetSizePos() not implemented!\n");
}

void perse_RadioButtonProcessCommand(perse_widget_t* widget, int wmEvent, long long wParam, long long lParam) {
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