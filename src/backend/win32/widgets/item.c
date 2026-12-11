#include "item.h"

#include "../utils.h"

#include "menubar.h"
#include "listbox.h"
#include "combobox.h"
#include "statusbar.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commctrl.h>

void perse_ItemCreate(perse_widget_t* widget) {
	if (!widget->parent) perse_Log("ERROR WIN32:: ITEM has no parent\n");

	perse_widget_t* parent = ancestor_of_type(widget, PERSE_WIDGET_MENU_BAR);
	if (parent) {
		perse_MenuBarCreateItem(widget);
		return;
	}

	switch (widget->parent->type) {
	case PERSE_WIDGET_LIST_BOX:		perse_ListBoxCreateItem(widget);	return;
	case PERSE_WIDGET_COMBO_BOX:	perse_ComboBoxCreateItem(widget);	return;
	case PERSE_WIDGET_STATUS_BAR:	perse_StatusBarCreateItem(widget);	return;
	default:
		perse_Log("ERROR WIN32:: ITEM parent unsupported type '%i'\n",
			widget->parent->type);
	}
}

void perse_ItemDestroy(perse_widget_t* widget) {
	if (!widget->parent) perse_Log("ERROR WIN32:: ITEM has no parent when destroy\n");
	
	perse_widget_t* parent = ancestor_of_type(widget, PERSE_WIDGET_MENU_BAR);
	if (parent) {
		perse_MenuBarDestroyItem(widget);
		return;
	}
	
	switch (widget->parent->type) {
	case PERSE_WIDGET_LIST_BOX:		perse_ListBoxDestroyItem(widget);	return;
	case PERSE_WIDGET_COMBO_BOX:	perse_ComboBoxDestroyItem(widget);	return;
	case PERSE_WIDGET_STATUS_BAR:	perse_StatusBarDestroyItem(widget);	return;
	default:
		perse_Log("ERROR WIN32:: item parent unsupported type '%i'\n",
			widget->parent->type);
	}
}

void perse_ItemSetProperty(perse_widget_t* widget, perse_property_t* p) {
	if (!widget->parent) perse_Log("ERROR WIN32:: item has no parent\n");
	
	perse_widget_t* parent = ancestor_of_type(widget, PERSE_WIDGET_MENU_BAR);
	if (parent) {
		perse_MenuBarSetPropertyItem(widget, p);
		return;
	}
	
	switch (widget->parent->type) {
	case PERSE_WIDGET_LIST_BOX: 	perse_ListBoxSetPropertyItem(widget, p);	return;
	case PERSE_WIDGET_COMBO_BOX:	perse_ComboBoxSetPropertyItem(widget, p);	return;
	case PERSE_WIDGET_STATUS_BAR:	perse_StatusBarSetPropertyItem(widget, p);	return;
	break;
	default:
		perse_Log("ERROR WIN32:: item parent unsupported type '%i'\n",
			widget->parent->type);
	}
}

void perse_ItemSetSizePos(perse_widget_t* widget) {
	perse_Log("ERROR WIN32:: perse_ItemSetSizePos() not implemented!\n");
}

void perse_ItemProcessCommand(perse_widget_t* widget, int wmEvent, long long wParam, long long lParam) {
	perse_Log("ERROR WIN32:: perse_ItemProcessCommand() not implemented!\n");
}