#include "arrowbutton.h"

#include "../utils.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commctrl.h>

void perse_ArrowButtonCreate(perse_widget_t* widget) {
	int position_x = widget->actual_pos.x;
	int position_y = widget->actual_pos.y;
	perse_widget_t* w = parent_offset(widget, &position_x, &position_y);
	
	int enabled = 1;
	perse_prop_bool(enabled, ENABLED, widget, ARROW_BUTTON)
	
	HWND hwnd = CreateWindow( 
		"BUTTON",
		"",
		WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_OWNERDRAW,
		position_x, position_y,
		widget->current_size.w, widget->current_size.h,
		w->system,
		(HMENU)(long long)AllocateIndex(widget),
		(HINSTANCE)GetWindowLongPtr(w->system, GWLP_HINSTANCE), 
		NULL
	);
	
	if (hwnd == NULL) {
		perse_Log("ERROR WIN32:: ARROW_BUTTON CreateWindow failed\n");
		return;
	}

	HFONT font = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
	SendMessage(hwnd, WM_SETFONT, (WPARAM)font, TRUE);
	
	if (!enabled) {
		EnableWindow(hwnd, FALSE);
	}
	
	widget->system = hwnd;
}

void perse_ArrowButtonDestroy(perse_widget_t* widget) {
	perse_Log("ERROR WIN32:: perse_ArrowButtonDestroy() not implemented!\n");
}

void perse_ArrowButtonSetProperty(perse_widget_t* widget, perse_property_t* p) {
	if (p->name == PERSE_NAME_DIRECTION_STYLE) {
		InvalidateRect(widget->system, NULL, TRUE);
	}
	if (p->name == PERSE_NAME_ENABLED && p->type == PERSE_TYPE_BOOLEAN) {
		EnableWindow(widget->system,  p->boolean);
	}
}

void perse_ArrowButtonSetSizePos(perse_widget_t* widget) {
	perse_Log("ERROR WIN32:: perse_ArrowButtonSetSizePos() not implemented!\n");
}

void perse_ArrowButtonProcessCommand(perse_widget_t* widget, int wmEvent, long long wParam, long long lParam) {
	perse_Log("ERROR WIN32:: perse_ArrowButtonProcessCommand() not implemented!\n");
}

int perse_ArrowButtonProcessDraw(perse_widget_t* widget, int wmEvent, long long wParam, long long lParam) {
	LPDRAWITEMSTRUCT draw = (LPDRAWITEMSTRUCT)lParam;
	
	if (draw->CtlType != ODT_BUTTON) return FALSE;
	
	int style = 0;
	perse_prop_int(style, DIRECTION_STYLE, widget, ARROW_BUTTON)
	
	int style_flags = 0;
	switch (style) {
		case PERSE_ENUM_STYLE_UP:		style_flags = DFCS_SCROLLUP;	break;
		case PERSE_ENUM_STYLE_DOWN:		style_flags = DFCS_SCROLLDOWN;	break;
		case PERSE_ENUM_STYLE_LEFT:		style_flags = DFCS_SCROLLLEFT;	break;
		case PERSE_ENUM_STYLE_RIGHT:	style_flags = DFCS_SCROLLRIGHT;	break;
		default: return FALSE;
	}
	
	if (draw->itemState & ODS_SELECTED)	style_flags |= DFCS_PUSHED;
	if (draw->itemState & ODS_DISABLED)	style_flags |= DFCS_INACTIVE;
	if (draw->itemState & ODS_FOCUS)	style_flags |= DFCS_HOT;
	
	FillRect(draw->hDC, &draw->rcItem, (HBRUSH)(COLOR_BTNFACE + 1));
	DrawFrameControl(draw->hDC, &draw->rcItem, DFC_SCROLL, style_flags);
	
	if (draw->itemState & ODS_FOCUS) {
		InflateRect(&draw->rcItem, -2, -2);
		DrawFocusRect(draw->hDC, &draw->rcItem);
	}
	
	return TRUE;
}