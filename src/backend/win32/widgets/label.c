#include "label.h"

#include "../utils.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commctrl.h>

void perse_LabelCreate(perse_widget_t* widget) {
	const char* text = "libperse label";
	perse_prop_str(text, TEXT, widget, LABEL)
	
	int position_x = widget->actual_pos.x;
	int position_y = widget->actual_pos.y;
	perse_widget_t* w = parent_offset(widget, &position_x, &position_y);
	
	int align_flags = 0;
	switch (widget->alignment) {
		case PERSE_ALIGN_DEFAULT:
		case PERSE_ALIGN_LEFT:
			align_flags = SS_LEFT; break;
		case PERSE_ALIGN_CENTER:
			align_flags = SS_CENTER; break;
		case PERSE_ALIGN_RIGHT:
			align_flags = SS_RIGHT; break;
	}
	
	HWND hwnd = CreateWindow( 
		"STATIC",
		text,
		WS_CHILD | WS_VISIBLE | align_flags,
		position_x, position_y,
		widget->current_size.w, widget->current_size.h,
		w->system,
		(HMENU)(long long)AllocateIndex(widget),
		(HINSTANCE)GetWindowLongPtr(w->system, GWLP_HINSTANCE), 
		NULL
	);
	
	if (hwnd == NULL) {
		perse_Log("ERROR WIN32:: LABEL CreateWindow failed\n");
		return;
	}

	HFONT font = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
	SendMessage(hwnd, WM_SETFONT, (WPARAM)font, TRUE);
	
	widget->system = hwnd;
}

void perse_LabelDestroy(perse_widget_t* widget) {
	perse_Log("ERROR WIN32:: perse_LabelDestroy() not implemented!\n");
}

void perse_LabelSetProperty(perse_widget_t* widget, perse_property_t* p) {
	if (p->name == PERSE_NAME_TEXT && p->type == PERSE_TYPE_STRING) {
		SetWindowText(widget->system,  p->string);
	}
}

void perse_LabelSetSizePos(perse_widget_t* widget) {
	perse_Log("ERROR WIN32:: perse_LabelSetSizePos() not implemented!\n");
}

void perse_LabelProcessCommand(perse_widget_t* widget, int wmEvent, long long wParam, long long lParam) {
	perse_Log("ERROR WIN32:: perse_LabelProcessCommand() not implemented!\n");
}