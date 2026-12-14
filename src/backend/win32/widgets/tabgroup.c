#include "tabgroup.h"

#include "../utils.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commctrl.h>

void recursive_show(perse_widget_t* w) {
	if (w->system) ShowWindow(w->system, SW_SHOW);
	for (perse_widget_t* c = w->child; c; c = c->next){
		recursive_show(c);
	} 
}

void recursive_hide(perse_widget_t* w) {
	if (w->system) ShowWindow(w->system, SW_HIDE);
	for (perse_widget_t* c = w->child; c; c = c->next){
		recursive_hide(c);
	} 
}

static LRESULT CALLBACK perse_TabSubclassProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam, UINT_PTR uIdSubclass, DWORD_PTR dwRefData) {
	switch (uMsg) {
		case WM_COMMAND:
		case WM_NOTIFY:
			return SendMessage(GetParent(hWnd), uMsg, wParam, lParam);
		case WM_NCDESTROY:
			RemoveWindowSubclass(hWnd, perse_TabSubclassProc, uIdSubclass);
			break;
	}
	return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}


void perse_TabGroupCreate(perse_widget_t* widget) {
	int position_x = widget->actual_pos.x;
	int position_y = widget->actual_pos.y;
	perse_widget_t* w = parent_offset(widget, &position_x, &position_y);
	
	HWND hwnd = CreateWindow( 
		WC_TABCONTROL,
		NULL,
		WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS,
		position_x, position_y,
		widget->current_size.w, widget->current_size.h,
		w->system,
		(HMENU)(long long)AllocateIndex(widget),
		(HINSTANCE)GetWindowLongPtr(w->system, GWLP_HINSTANCE), 
		NULL
	);
	
	if (hwnd == NULL) {
		perse_Log("ERROR WIN32:: TAB_GROUP CreateWindow failed\n");
		return;
	}

	SetWindowSubclass(hwnd, perse_TabSubclassProc, 1, (DWORD_PTR)widget);
	
	HFONT font = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
	SendMessage(hwnd, WM_SETFONT, (WPARAM)font, TRUE);
	
	// sets selected tab to default (hardcoded to zero)
	TabCtrl_SetCurSel(hwnd, 0);
	PostMessage(w->system, WM_NOTIFY, (long long)widget->data, 
		(LPARAM)&(NMHDR){.hwndFrom = hwnd, .idFrom = (long long)widget->data, .code = TCN_SELCHANGE});
	
	widget->system = hwnd;
}

void perse_TabGroupDestroy(perse_widget_t* widget) {
	perse_Log("ERROR WIN32:: perse_TabGroupDestroy() not implemented!\n");
}

void perse_TabGroupSetProperty(perse_widget_t* widget, perse_property_t* p) {
	perse_Log("ERROR WIN32:: perse_TabGroupSetProperty() not implemented!\n");
}

void perse_TabGroupSetSizePos(perse_widget_t* widget) {
	perse_Log("ERROR WIN32:: perse_TabGroupSetSizePos() not implemented!\n");
}

void perse_TabGroupProcessCommand(perse_widget_t* widget, int wmEvent, long long wParam, long long lParam) {
	perse_Log("ERROR WIN32:: perse_TabGroupProcessCommand() not implemented!\n");
}

void perse_TabGroupProcessNotify(perse_widget_t* widget, int wmEvent, long long wParam, long long lParam) {
	LPNMHDR lpnmh = (LPNMHDR)lParam;
    if (lpnmh->code != TCN_SELCHANGE) return;
	
	int selection = TabCtrl_GetCurSel(widget->system);
	
	int child = 0;
	for (perse_widget_t* c = widget->child; c; c = c->next){
		if (child == selection) {
			recursive_show(c);
			
			perse_property_t* p = prop(PERSE_NAME_ON_CLICK, widget);
			if (!p) {
				perse_Log("ERROR WIN32:: perse_TabGroupProcessNotify tab on click missing\n");
			} else if (p->type != PERSE_TYPE_CALLBACK) {
				perse_Log("ERROR WIN32:: perse_TabGroupProcessNotify tab on click wrong type\n");
			} else {
				p->callback(widget, NULL);
			}
		} else {
			recursive_hide(c);
		}
		child++;
	}
}