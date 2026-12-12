#include "statusbar.h"

#include "../utils.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commctrl.h>

void perse_StatusBarCreate(perse_widget_t* widget) {
	perse_widget_t* w = ancestor_of_type(widget, PERSE_WIDGET_WINDOW);
			
	HWND hwnd = CreateWindow( 
		STATUSCLASSNAME,
		NULL,
		WS_CHILD | WS_VISIBLE | SBARS_SIZEGRIP,
		widget->actual_pos.x, widget->actual_pos.y,
		widget->current_size.w, widget->current_size.h,
		w->system,
		(HMENU)(long long)AllocateIndex(widget),
		(HINSTANCE)GetWindowLongPtr(w->system, GWLP_HINSTANCE), 
		NULL
	);
	
	if (hwnd == NULL) {
		perse_Log("ERROR WIN32:: STATUS_BAR CreateWindow failed\n");
		return;
	}
	
	widget->system = hwnd;
}

void perse_StatusBarDestroy(perse_widget_t* widget) {
	perse_Log("ERROR WIN32:: perse_StatusBarDestroy() not implemented!\n");
}

void perse_StatusBarSetProperty(perse_widget_t* widget, perse_property_t* p) {
	perse_Log("ERROR WIN32:: perse_StatusBarSetProperty() not implemented!\n");
}

void perse_StatusBarSetSizePos(perse_widget_t* widget) {
	perse_Log("ERROR WIN32:: perse_StatusBarSetSizePos() not implemented!\n");
}

void perse_StatusBarProcessCommand(perse_widget_t* widget, int wmEvent, long long wParam, long long lParam) {
	perse_Log("ERROR WIN32:: perse_StatusBarProcessCommand() not implemented!\n");
}

void perse_StatusBarCreateItem(perse_widget_t* widget) {
	perse_property_t* p = NULL;

	int sizes[16];
	int parts = 0;
	int total = 0;
	perse_widget_t* status = widget->parent->child;
	while (status) {
		// we're assuming that min size == max size (set like
		// absolute width in the frontend)
		sizes[parts] = total + status->constraint_size.min.w;
		
		total += status->constraint_size.min.w;
		
		// handle the case for stretching to rest of the window
		if (status->constraint_size.min.w < 0) {
			sizes[parts] = -1;
		}
		
		status = status->next;
		parts++;
	}
	
	SendMessage(widget->parent->system, SB_SETPARTS, parts, (LPARAM)sizes);
	
	status = widget->parent->child;
	for (int i = 0; status; i++, status = status->next) {
		const char* text = "status item";
		perse_prop_str(text, TEXT, status, ITEM)
		
		SendMessage(widget->parent->system, SB_SETTEXT, i, (LPARAM)text);
	}

	// system needs to be set to non-null
	widget->system = (void*)(long long)1;
}

void perse_StatusBarDestroyItem(perse_widget_t* widget) {
	perse_Log("ERROR WIN32:: perse_StatusBarDestroyItem() not implemented!\n");
}

void perse_StatusBarSetPropertyItem(perse_widget_t* widget, perse_property_t* p) {
	perse_Log("ERROR WIN32:: perse_StatusBarSetPropertyItem() not implemented!\n");
}