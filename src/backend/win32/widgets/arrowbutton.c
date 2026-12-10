#include "arrowbutton.h"

#include "../utils.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commctrl.h>

void perse_ArrowButtonCreate(perse_widget_t* widget) {
	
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