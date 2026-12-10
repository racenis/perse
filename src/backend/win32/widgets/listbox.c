#include "listbox.h"

#include "../utils.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commctrl.h>

void perse_ListBoxCreate(perse_widget_t* widget) {
	int position_x = widget->actual_pos.x;
	int position_y = widget->actual_pos.y;
	perse_widget_t* w = parent_offset(widget, &position_x, &position_y);
	
	HWND hwnd = CreateWindowEx(
		WS_EX_CLIENTEDGE,
		"LISTBOX",
		"",
		WS_CHILD | WS_VISIBLE | WS_VSCROLL | LBS_NOTIFY,
		position_x, position_y,
		widget->current_size.w, widget->current_size.h,
		w->system,
		(HMENU)(long long)AllocateIndex(widget),
		(HINSTANCE)GetWindowLongPtr(w->system, GWLP_HINSTANCE), 
		NULL
	);
	
	if (hwnd == NULL) {
		perse_Log("ERROR WIN32:: LIST_BOX CreateWindow failed\n");
		return;
	}

	widget->system = hwnd;
	
	HFONT font = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
	SendMessage(hwnd, WM_SETFONT, (WPARAM)font, TRUE);
}

void perse_ListBoxDestroy(perse_widget_t* widget) {
	
}

void perse_ListBoxSetProperty(perse_widget_t* widget, perse_property_t* p) {
	
}

void perse_ListBoxSetSizePos(perse_widget_t* widget) {
	
}

void perse_ListBoxProcessCommand(perse_widget_t* widget, int wmEvent, long long wParam, long long lParam) {
	switch (wmEvent) {
		case LBN_SELCHANGE: {
			int index = SendMessage(widget->system, LB_GETCURSEL, 0, 0);
			
			perse_property_t* p = prop(PERSE_NAME_ON_CLICK, widget);
			if (p && p->type != PERSE_TYPE_CALLBACK) {
				perse_Log("ERROR WIN32:: perse_WindowProc listbox on click wrong type\n");
				break;
			} else if(p) {
				p->callback(widget, NULL);
			}
			
			if (index < 0) break;
			
			perse_widget_t* child = child_from_index(widget, index);
			
			p = prop(PERSE_NAME_ON_CLICK, child);
			if (p && p->type != PERSE_TYPE_CALLBACK) {
				perse_Log("ERROR WIN32:: perse_WindowProc listbox on click wrong type\n");
			} else if (p) {
				p->callback(child, NULL);
			}
		
		} break;
	}
}