#include "scrollpanel.h"

#include "../utils.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commctrl.h>

void perse_ScrollPanelCreate(perse_widget_t* widget) {
	
}

void perse_ScrollPanelDestroy(perse_widget_t* widget) {
	FreeIndex(((scroll_panel_data_t*)widget->data)->index);
	free(widget->data);
	
	DestroyWindow(widget->system);
	
	widget->system = NULL;
	widget->data = NULL;
}

void perse_ScrollPanelSetProperty(perse_widget_t* widget, perse_property_t* p) {
	
}

void perse_ScrollPanelSetSizePos(perse_widget_t* widget) {
	
}

void perse_ScrollPanelProcessCommand(perse_widget_t* widget, int wmEvent, long long wParam, long long lParam) {
	
}