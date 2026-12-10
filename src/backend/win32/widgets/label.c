#include "label.h"

#include "../utils.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commctrl.h>

void perse_LabelCreate(perse_widget_t* widget) {
	
}

void perse_LabelDestroy(perse_widget_t* widget) {
	
}

void perse_LabelSetProperty(perse_widget_t* widget, perse_property_t* p) {
	if (p->name == PERSE_NAME_TEXT && p->type == PERSE_TYPE_STRING) {
		SetWindowText(widget->system,  p->string);
	}
}

void perse_LabelSetSizePos(perse_widget_t* widget) {
	
}

void perse_LabelProcessCommand(perse_widget_t* widget, int wmEvent, long long wParam, long long lParam) {
	
}