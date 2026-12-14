#include "checkbox.h"

#include "../utils.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commctrl.h>

void perse_CheckBoxCreate(perse_widget_t* widget) {
	const char* text = "libperse checkbox";
	perse_prop_str(text, TEXT, widget, CHECK_BOX)
	
	int selected = 0;
	perse_prop_bool(selected, SELECTED, widget, CHECK_BOX)
	
	int enabled = 1;
	perse_prop_bool(enabled, ENABLED, widget, CHECK_BOX)
	
	int position_x = widget->actual_pos.x;
	int position_y = widget->actual_pos.y;
	perse_widget_t* w = parent_offset(widget, &position_x, &position_y);
	
	HWND hwnd = CreateWindow( 
		"BUTTON",
		text,
		WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_AUTOCHECKBOX,
		position_x, position_y,
		widget->current_size.w, widget->current_size.h,
		w->system,
		(HMENU)(long long)AllocateIndex(widget),
		(HINSTANCE)GetWindowLongPtr(w->system, GWLP_HINSTANCE), 
		NULL
	);
	
	if (hwnd == NULL) {
		perse_Log("ERROR WIN32:: CHECK_BOX CreateWindow failed\n");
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

void perse_CheckBoxDestroy(perse_widget_t* widget) {
	perse_Log("ERROR WIN32:: perse_CheckBoxDestroy() not implemented!\n");
}

void perse_CheckBoxSetProperty(perse_widget_t* widget, perse_property_t* p) {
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

void perse_CheckBoxSetSizePos(perse_widget_t* widget) {
	perse_Log("ERROR WIN32:: perse_CheckBoxSetSizePos() not implemented!\n");
}

void perse_CheckBoxProcessCommand(perse_widget_t* widget, int wmEvent, long long wParam, long long lParam) {
	switch (wmEvent) {
		case BN_CLICKED: {
			perse_property_t* p = prop(PERSE_NAME_ON_CLICK, widget);
			if (!p) {
				perse_Log("ERROR WIN32:: perse_WindowProc button on click missing\n");
			} else if (p->type != PERSE_TYPE_CALLBACK) {
				perse_Log("ERROR WIN32:: perse_WindowProc button on click wrong type\n");
			} else {
				p->callback(widget, NULL);
				
				LRESULT state = SendMessage((HWND)lParam, BM_GETCHECK, 0, 0);
				if (state == BST_CHECKED) {
					// we could call with a bool?
				}
			}
		}
	}
}