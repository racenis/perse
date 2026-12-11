#include "panel.h"

#include "../utils.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commctrl.h>

void perse_PanelCreate(perse_widget_t* widget) {
	perse_property_t* p = NULL;
	int style_flags = 0;
	if (p = prop(PERSE_NAME_BORDER_STYLE, widget)) {
		if (p->type != PERSE_TYPE_INTEGER) {
			perse_Log("ERROR WIN32:: PANEL property BORDER_STYLE not integer\n");
		} else {
			switch (p->integer) {
				case PERSE_ENUM_STYLE_NONE:		style_flags = 0;				break;
				case PERSE_ENUM_STYLE_ETCHED:	style_flags = SS_ETCHEDFRAME;	break;
				case PERSE_ENUM_STYLE_SUNKEN:	style_flags = SS_SUNKEN;		break;
				default:
					perse_Log("ERROR WIN32:: PANEL property BORDER_STYLE invalid value '%i'\n", p->integer);
			}
			p->changed = 0;
		}
	}
	
	int position_x = widget->actual_pos.x;
	int position_y = widget->actual_pos.y;
	perse_widget_t* w = parent_offset(widget, &position_x, &position_y);
	
	HWND hwnd = CreateWindow(
		"STATIC",
		"",
		WS_CHILD | WS_VISIBLE | style_flags,
		position_x, position_y,
		widget->current_size.w, widget->current_size.h,
		w->system,
		(HMENU)(long long)AllocateIndex(widget),
		(HINSTANCE)GetWindowLongPtr(w->system, GWLP_HINSTANCE), 
		NULL
	);
	
	if (hwnd == NULL) {
		perse_Log("ERROR WIN32:: PANEL CreateWindow failed\n");
		return;
	}
	
	widget->system = hwnd;
}

void perse_PanelDestroy(perse_widget_t* widget) {
	perse_Log("ERROR WIN32:: perse_PanelDestroy() not implemented!\n");
}

void perse_PanelSetProperty(perse_widget_t* widget, perse_property_t* p) {
	perse_Log("ERROR WIN32:: PANEL cannot change properties after creation!\n");
}

void perse_PanelSetSizePos(perse_widget_t* widget) {
	perse_Log("ERROR WIN32:: perse_PanelSetSizePos() not implemented!\n");
}

void perse_PanelProcessCommand(perse_widget_t* widget, int wmEvent, long long wParam, long long lParam) {
	perse_Log("ERROR WIN32:: perse_PanelProcessCommand() not implemented!\n");
}