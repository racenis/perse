#include "grouppanel.h"

#include "../utils.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commctrl.h>

void perse_GroupPanelCreate(perse_widget_t* widget) {
	
}

void perse_GroupPanelDestroy(perse_widget_t* widget) {
	
}

void perse_GroupPanelSetProperty(perse_widget_t* widget, perse_property_t* p) {
	if (p->name == PERSE_NAME_TEXT && p->type == PERSE_TYPE_STRING) {
		SetWindowText(widget->system,  p->string);
	}
}

void perse_GroupPanelSetSizePos(perse_widget_t* widget) {
	
}

void perse_GroupPanelProcessCommand(perse_widget_t* widget, int wmEvent, long long wParam, long long lParam) {
	
}