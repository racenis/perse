#include "radiobutton.h"

#include "../utils.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commctrl.h>

void perse_RadioButtonCreate(perse_widget_t* widget) {
	
}

void perse_RadioButtonDestroy(perse_widget_t* widget) {
	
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
}

void perse_RadioButtonSetSizePos(perse_widget_t* widget) {
	
}

void perse_RadioButtonProcessCommand(perse_widget_t* widget, int wmEvent, long long wParam, long long lParam) {
	
}