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
	
	widget->system = hwnd;
}

void perse_CheckBoxDestroy(perse_widget_t* widget) {
	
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
}

void perse_CheckBoxSetSizePos(perse_widget_t* widget) {
	
}

void perse_CheckBoxProcessCommand(perse_widget_t* widget, int wmEvent, long long wParam, long long lParam) {
	
}