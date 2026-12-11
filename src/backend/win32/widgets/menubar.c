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
	perse_Log("ERROR WIN32:: perse_MenuBarDestroy() not implemented!\n");
}

void perse_MenuBarSetProperty(perse_widget_t* widget, perse_property_t* p) {
	perse_Log("ERROR WIN32:: perse_MenuBarSetProperty() not implemented!\n");
}

void perse_MenuBarSetSizePos(perse_widget_t* widget) {
	perse_Log("ERROR WIN32:: perse_MenuBarSetSizePos() not implemented!\n");
}

void perse_MenuBarProcessCommand(perse_widget_t* widget, int wmEvent, long long wParam, long long lParam) {
	perse_Log("ERROR WIN32:: perse_MenuBarProcessCommand() not implemented!\n");
}

void perse_MenuBarCreateItem(perse_widget_t* widget) {
	const char* title = "menu item";
	perse_prop_str(title, TITLE, widget, ITEM)

	if (widget->parent->type == PERSE_WIDGET_MENU_BAR) {
		widget->system = CreateMenu();
		AppendMenu(widget->parent->system, MF_POPUP, (UINT_PTR)widget->system, title);
	} else {
		widget->system = (void*)(long long)1; // just any non-zero value
		AppendMenu(widget->parent->system, MF_STRING, AllocateIndex(widget), title);
	}

	perse_widget_t* w = window(widget);
	DrawMenuBar(w->system);
}

void perse_MenuBarDestroyItem(perse_widget_t* widget) {
	perse_Log("ERROR WIN32:: perse_MenuBarDestroyItem() not implemented!\n");
}

void perse_MenuBarSetPropertyItem(perse_widget_t* widget, perse_property_t* p) {
	perse_Log("ERROR WIN32:: perse_MenuBarSetPropertyItem() not implemented!\n");
}