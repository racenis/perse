#include "progressbar.h"

#include "../utils.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commctrl.h>

void perse_ProgressBarCreate(perse_widget_t* widget) {
	
}

void perse_ProgressBarDestroy(perse_widget_t* widget) {
	
}

void perse_ProgressBarSetProperty(perse_widget_t* widget, perse_property_t* p) {
	if (p->name == PERSE_NAME_RANGE && p->type == PERSE_TYPE_INTEGER) {
		SendMessage(widget->system, PBM_SETRANGE32, 0, p->integer);
	}
	if (p->name == PERSE_NAME_PROGRESS && p->type == PERSE_TYPE_INTEGER) {
		SendMessage(widget->system, PBM_SETPOS, p->integer, 0);
	}
}

void perse_ProgressBarSetSizePos(perse_widget_t* widget) {
	
}

void perse_ProgressBarProcessCommand(perse_widget_t* widget, int wmEvent, long long wParam, long long lParam) {
	
}