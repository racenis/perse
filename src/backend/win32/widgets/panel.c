#include "panel.h"

#include "../utils.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commctrl.h>

void perse_PanelCreate(perse_widget_t* widget) {
	
}

void perse_PanelDestroy(perse_widget_t* widget) {
	
}

void perse_PanelSetProperty(perse_widget_t* widget, perse_property_t* p) {
	perse_Log("ERROR WIN32:: PANEL cannot change properties after creation!\n");
}

void perse_PanelSetSizePos(perse_widget_t* widget) {
	
}

void perse_PanelProcessCommand(perse_widget_t* widget, int wmEvent, long long wParam, long long lParam) {
	
}