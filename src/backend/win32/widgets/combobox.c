#include "combobox.h"

#include "../utils.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commctrl.h>

void perse_ComboBoxCreate(perse_widget_t* widget) {
	
}

void perse_ComboBoxDestroy(perse_widget_t* widget) {
	
}

void perse_ComboBoxSetProperty(perse_widget_t* widget, perse_property_t* p) {
	if (p->name == PERSE_NAME_ALLOW_EDIT) {
		perse_Log("ERROR WIN32:: cannot allow change of editable to combobox after init\n");
	}
	if (p->name == PERSE_NAME_TEXT && p->type == PERSE_TYPE_STRING) {
		if (!SendMessage(widget->system, CB_SELECTSTRING, (WPARAM)-1, (LPARAM)p->string)) {
			SetWindowText(widget->system, p->string);
		}
	}
}

void perse_ComboBoxSetSizePos(perse_widget_t* widget) {
	
}

void perse_ComboBoxProcessCommand(perse_widget_t* widget, int wmEvent, long long wParam, long long lParam) {
	
}