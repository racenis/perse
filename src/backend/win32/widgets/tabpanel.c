#include "tabpanel.h"

#include "../utils.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commctrl.h>

void perse_TabPanelCreate(perse_widget_t* widget) {
	perse_property_t* p = NULL;
	const char* title = "libperse tab";
	perse_prop_str(title, TEXT, widget, TAB_PANEL)

	// TODO: do a check for parent type

	TCITEM tie;
	tie.mask = TCIF_TEXT;

	tie.pszText = (char*)title; // this should be read only???
	TabCtrl_InsertItem(widget->parent->system, index_in_parent(widget), &tie);

	widget->system = (void*)(long long)1; // dummy value
}

void perse_TabPanelDestroy(perse_widget_t* widget) {
	perse_Log("ERROR WIN32:: perse_TabPanelDestroy() not implemented!\n");
}

void perse_TabPanelSetProperty(perse_widget_t* widget, perse_property_t* p) {
	switch (p->name) {
		case PERSE_NAME_TITLE: {
			const char* title = "perse tab";
			if (p->type != PERSE_TYPE_STRING) {
				perse_Log("ERROR WIN32:: TAB_PANEL property TEXT not string\n");
			} else {
				title = p->string;
				p->changed = 0;
			}
			
			// TODO: assert that parent is group && inited
			perse_widget_t* parent = widget->parent;
			
			TCITEM tie;
			tie.mask = TCIF_TEXT;
			tie.pszText = (char*)title;
			TabCtrl_SetItem(parent->system, index_in_parent(widget), &tie);
			
		} break;
	}
}

void perse_TabPanelSetSizePos(perse_widget_t* widget) {
	perse_Log("ERROR WIN32:: perse_TabPanelSetSizePos() not implemented!\n");
}

void perse_TabPanelProcessCommand(perse_widget_t* widget, int wmEvent, long long wParam, long long lParam) {
	perse_Log("ERROR WIN32:: perse_TabPanelProcessCommand() not implemented!\n");
}