#include "statusbar.h"

#include "../utils.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commctrl.h>

void perse_StatusBarCreate(perse_widget_t* widget) {
	perse_widget_t* w = window(widget);
			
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
	
}

void perse_StatusBarSetProperty(perse_widget_t* widget, perse_property_t* p) {
	
}

void perse_StatusBarSetSizePos(perse_widget_t* widget) {
	
}

void perse_StatusBarProcessCommand(perse_widget_t* widget, int wmEvent, long long wParam, long long lParam) {
	
}