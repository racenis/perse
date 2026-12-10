#include "textarea.h"

#include "../utils.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commctrl.h>

void perse_TextAreaCreate(perse_widget_t* widget) {
	
}

void perse_TextAreaDestroy(perse_widget_t* widget) {
	
}

void perse_TextAreaSetProperty(perse_widget_t* widget, perse_property_t* p) {
	if (p->name == PERSE_NAME_TEXT && p->type == PERSE_TYPE_STRING) {
		char prev_text[256];
		GetWindowText(widget->system, prev_text, sizeof(prev_text));
		
		// prevents event being generated if new text is the same as old
		if (strcmp(prev_text, p->string) != 0) {
			SetWindowText(widget->system, p->string);
		}
	}
}

void perse_TextAreaSetSizePos(perse_widget_t* widget) {
	
}

void perse_TextAreaProcessCommand(perse_widget_t* widget, int wmEvent, long long wParam, long long lParam) {
	
}