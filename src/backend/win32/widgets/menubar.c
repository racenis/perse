#include "menubar.h"

#include "../utils.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commctrl.h>

void perse_MenuBarCreate(perse_widget_t* widget) {
	if (widget->parent->type != PERSE_WIDGET_WINDOW) {
		perse_Log("ERROR WIN32:: MENU_BAR not attach to window?\n");
	}
	
	widget->system = CreateMenu();
	SetMenu(widget->parent->system, widget->system);
	DrawMenuBar(widget->parent->system);
}

void perse_MenuBarDestroy(perse_widget_t* widget) {
	
}

void perse_MenuBarSetProperty(perse_widget_t* widget, perse_property_t* p) {
	
}

void perse_MenuBarSetSizePos(perse_widget_t* widget) {
	
}

void perse_MenuBarProcessCommand(perse_widget_t* widget, int wmEvent, long long wParam, long long lParam) {
	
}