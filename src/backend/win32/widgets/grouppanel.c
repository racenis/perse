#include "grouppanel.h"

#include "../utils.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commctrl.h>

void perse_GroupPanelCreate(perse_widget_t* widget) {
	const char* text = "libperse group panel";
	perse_prop_str(text, TEXT, widget, GROUP_PANEL)

	int position_x = widget->actual_pos.x;
	int position_y = widget->actual_pos.y;
	perse_widget_t* w = parent_offset(widget, &position_x, &position_y);

	HWND hwnd = CreateWindow( 
		"BUTTON",
		text,
		WS_VISIBLE | WS_CHILD | BS_GROUPBOX,
		position_x, position_y,
		widget->current_size.w, widget->current_size.h,
		w->system,
		(HMENU)(long long)AllocateIndex(widget),
		(HINSTANCE)GetWindowLongPtr(w->system, GWLP_HINSTANCE), 
		NULL
	);

	if (hwnd == NULL) {
		perse_Log("ERROR WIN32:: GROUP_PANEL CreateWindow failed\n");
		return;
	}

	HFONT font = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
	SendMessage(hwnd, WM_SETFONT, (WPARAM)font, TRUE);

	widget->system = hwnd;
}

void perse_GroupPanelDestroy(perse_widget_t* widget) {
	perse_Log("ERROR WIN32:: perse_GroupPanelDestroy() not implemented!\n");
}

void perse_GroupPanelSetProperty(perse_widget_t* widget, perse_property_t* p) {
	if (p->name == PERSE_NAME_TEXT && p->type == PERSE_TYPE_STRING) {
		SetWindowText(widget->system,  p->string);
	}
}

void perse_GroupPanelSetSizePos(perse_widget_t* widget) {
	perse_Log("ERROR WIN32:: perse_GroupPanelSetSizePos() not implemented!\n");
}

void perse_GroupPanelProcessCommand(perse_widget_t* widget, int wmEvent, long long wParam, long long lParam) {
	perse_Log("ERROR WIN32:: perse_GroupPanelProcessCommand() not implemented!\n");
}