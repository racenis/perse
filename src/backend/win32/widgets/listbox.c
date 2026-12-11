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
	perse_Log("ERROR WIN32:: perse_ListBoxDestroy() not implemented!\n");
}

void perse_ListBoxSetProperty(perse_widget_t* widget, perse_property_t* p) {
	perse_Log("ERROR WIN32:: perse_ListBoxSetProperty() not implemented!\n");
}

void perse_ListBoxSetSizePos(perse_widget_t* widget) {
	perse_Log("ERROR WIN32:: perse_ListBoxSetSizePos() not implemented!\n");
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

void perse_ListBoxCreateItem(perse_widget_t* widget) {
	perse_property_t* p = NULL;
	
	const char* title = "list item";
	perse_prop_str(title, TITLE, widget, ITEM)
	
	void* listbox = widget->parent->system;
	int index = index_in_parent(widget);
	
	int insert = SendMessage(listbox, LB_INSERTSTRING, (WPARAM)index, (LPARAM)title);
	SendMessage(listbox, LB_SETITEMDATA, insert, (LPARAM)widget);
	
	// system needs to be set to non-null
	widget->system = (void*)(long long)index + 1;
}

void perse_ListBoxDestroyItem(perse_widget_t* widget) {
	void* listbox = widget->parent->system;
		
	int count = (int)SendMessage(listbox, LB_GETCOUNT, 0, 0);
	if (count == LB_ERR) perse_Log("ERROR WIN32:: LB_GETCOUNT return LB_ERR\n");
	
	int index = -1;
	for (int i = 0; i < count; i++) {
		LPARAM data = SendMessage(listbox, LB_GETITEMDATA, i, 0);
		if (data == (LPARAM)widget) {
			SendMessage(listbox, LB_DELETESTRING, i, 0);
			break;
		}
	}
	
	widget->system = NULL;
}

void perse_ListBoxSetPropertyItem(perse_widget_t* widget, perse_property_t* p) {
	switch (p->name) {
	case PERSE_NAME_TITLE: {
		const char* title = "list item";
		perse_prop_str(title, TITLE, widget, ITEM)
		
		void* listbox = widget->parent->system;
		
		int count = (int)SendMessage(listbox, LB_GETCOUNT, 0, 0);
		if (count == LB_ERR) perse_Log("ERROR WIN32:: LB_GETCOUNT return LB_ERR\n");
		
		int index = -1;
		for (int i = 0; i < count; i++) {
			LPARAM data = SendMessage(listbox, LB_GETITEMDATA, i, 0);
			if (data == (LPARAM)widget) {
				index = i;
				break;
			}
		}
		
		if (index == -1) perse_Log("ERROR WIN32:: listbox item title update not found\n");
		
		// win32 API doesn't allow changing the text of a listbox
		// item, so we have to re-create it
		LRESULT selected = SendMessage(listbox, LB_GETSEL, (WPARAM)index, 0);

		SendMessage(listbox, LB_DELETESTRING, (WPARAM)index, 0);
		index = SendMessage(listbox,
							LB_INSERTSTRING,
							(WPARAM)index,
							(LPARAM)title);
		SendMessage(listbox, LB_SETITEMDATA, index, (LPARAM)widget);
		
		if (selected > 0) {
			SendMessage(listbox, LB_SETSEL, TRUE, index);
		}
		
		// system needs to be set to non-null
		widget->system = (void*)(long long)index + 1;
	}
	default:
			break;
	}
}