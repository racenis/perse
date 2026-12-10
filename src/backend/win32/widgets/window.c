#include "window.h"

#include "../utils.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commctrl.h>

void perse_WindowCreate(perse_widget_t* widget) {
	
}

void perse_WindowDestroy(perse_widget_t* widget) {
	if (!widget->system) perse_Log("ERROR WIN32:: widg t %i no system??\n", widget->type);
	if (!widget->data) perse_Log("ERROR WIN32:: widg t %i no data??\n", widget->type);
	
	DestroyWindow(widget->system);
	
	widget->system = NULL;
	widget->data = NULL;
}

void perse_WindowSetProperty(perse_widget_t* widget, perse_property_t* p) {
	
}

void perse_WindowSetSizePos(perse_widget_t* widget) {
	
}

void perse_WindowProcessCommand(perse_widget_t* widget, int wmEvent, long long wParam, long long lParam) {
	
}