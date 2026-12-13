#include "scrollpanel.h"

#include "../utils.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commctrl.h>

static void set_scrollbar(perse_widget_t* widget, int dir, int position) {
	scroll_panel_data_t* data = (scroll_panel_data_t*)widget->data;
	
	if (dir == SB_HORZ && !data->horizontal) return;
	if (dir == SB_VERT && !data->vertical) return;
	
	SCROLLINFO scroll_info = {sizeof(SCROLLINFO)};
	scroll_info.fMask = SIF_POS;
	scroll_info.nPos = position;
	SetScrollInfo(widget->system, dir, &scroll_info, TRUE);
	GetScrollInfo(widget->system, dir, &scroll_info);
	
	int delta = 0;
	if (dir == SB_HORZ) {
		delta = data->scroll_x - scroll_info.nPos;
		if (delta == 0) return;
		data->scroll_x = scroll_info.nPos;
	} else {
		delta = data->scroll_y - scroll_info.nPos;
		if (delta == 0) return;
		data->scroll_y = scroll_info.nPos;
	}
	
	perse_property_t* scroll_x = perse_CreatePropertyInteger(data->scroll_x);
	perse_property_t* scroll_y = perse_CreatePropertyInteger(data->scroll_y);
	perse_property_t* delta_x = perse_CreatePropertyInteger(dir == SB_HORZ ? delta : 0);
	perse_property_t* delta_y = perse_CreatePropertyInteger(dir == SB_VERT ? delta : 0);
	
	scroll_x->next = scroll_y;
	scroll_y->next = delta_x;
	delta_x->next = delta_y;
	
	perse_property_t* p = prop(PERSE_NAME_ON_SCROLL, widget);
	if (p && p->type != PERSE_TYPE_CALLBACK) {
		perse_Log("ERROR WIN32:: perse_WindowProc scroll callback wrong type\n");
	} else if (p) {
		p->callback(widget, scroll_x);
	}
	
	perse_DestroyProperty(scroll_x);
	perse_DestroyProperty(scroll_y);
	perse_DestroyProperty(delta_x);
	perse_DestroyProperty(delta_y);
	
	ScrollWindowEx(widget->system,
				   dir == SB_HORZ ? delta : 0,
				   dir == SB_VERT ? delta : 0,
				   NULL, NULL, NULL, NULL,
				   SW_SCROLLCHILDREN | SW_INVALIDATE | SW_ERASE);
}

static void process_scrollbar(perse_widget_t* widget, int dir, int scroll_type) {
	SCROLLINFO info = {sizeof(SCROLLINFO)};
	info.fMask = SIF_ALL;
	GetScrollInfo(widget->system, dir, &info);
	
	int pos = info.nPos;
	switch (scroll_type) {
		case SB_LINEUP:		pos -= 20;				break;
		case SB_LINEDOWN:	pos += 20;				break;
		case SB_PAGEUP:		pos -= (int)info.nPage;	break;
		case SB_PAGEDOWN:	pos += (int)info.nPage;	break;
		case SB_THUMBTRACK:	pos = info.nTrackPos;	break;
		case SB_TOP:		pos = info.nMin;		break;
		case SB_BOTTOM:		pos = info.nMax;		break;
		default: return;
	}
	
	set_scrollbar(widget, dir, pos);
}

static void update_scrollbar(perse_widget_t* widget) {
	scroll_panel_data_t* data = (scroll_panel_data_t*)widget->data;
	
	RECT rc;
	GetClientRect(widget->system, &rc);
	
	SCROLLINFO info = {sizeof(SCROLLINFO)};
	info.fMask = SIF_RANGE | SIF_PAGE;
	info.nMin = 0;
	
	if (data->horizontal) {
		info.nMax = data->width - 1;
		info.nPage = rc.right;
		SetScrollInfo(widget->system, SB_HORZ, &info, TRUE);
	}
	
	GetClientRect(widget->system, &rc);
	
	if (data->vertical) {
		info.nMax = data->height - 1;
		info.nPage = rc.bottom;
		SetScrollInfo(widget->system, SB_VERT, &info, TRUE);
	}
	
	set_scrollbar(widget, SB_HORZ, GetScrollPos(widget->system, SB_HORZ));
	set_scrollbar(widget, SB_VERT, GetScrollPos(widget->system, SB_VERT));
}

static LRESULT CALLBACK perse_ScrollPanelProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
	perse_widget_t *widget = (perse_widget_t*)GetWindowLongPtr(hwnd, GWLP_USERDATA);
	
	switch (uMsg) {
	case WM_NCCREATE: {
		CREATESTRUCTW* cs = (CREATESTRUCTW*)lParam;
		SetWindowLongPtr(hwnd, GWLP_USERDATA, (LONG_PTR)cs->lpCreateParams);
		break;
	}
	case WM_SIZE:
		update_scrollbar(widget);
		return 0;
	case WM_HSCROLL:
		process_scrollbar(widget, SB_HORZ, LOWORD(wParam));
		return 0;
	case WM_VSCROLL:
		process_scrollbar(widget, SB_VERT, LOWORD(wParam));
		return 0;
	case WM_MOUSEWHEEL: {
		scroll_panel_data_t* data = (scroll_panel_data_t*)widget->data;
		
		int step = MulDiv(GET_WHEEL_DELTA_WPARAM(wParam), 40, WHEEL_DELTA);
		if (data->vertical) {
			set_scrollbar(widget, SB_VERT, data->scroll_y - step);
		} else {
			set_scrollbar(widget, SB_HORZ, data->scroll_x - step);
		}
		
		return 0;
	}
	case WM_LBUTTONDOWN:
		SetFocus(hwnd);
		return 0;
	case WM_COMMAND:
	case WM_NOTIFY:
		return SendMessage(GetParent(hwnd), uMsg, wParam, lParam);
	}
	
	return DefWindowProc(hwnd, uMsg, wParam, lParam);
}


void perse_ScrollPanelCreate(perse_widget_t* widget) {
	static int registered_class = 0;
				
	// set up window class
	static WNDCLASS wc = {};

	if (!registered_class) {
		wc.lpfnWndProc   = perse_ScrollPanelProc;
		wc.hInstance     = GetModuleHandle(NULL);
		wc.hCursor = LoadCursor(NULL, IDC_ARROW);
		wc.hbrBackground = (HBRUSH)(COLOR_3DFACE + 1);
		wc.lpszClassName = "libperse Scroll Panel Class";

		RegisterClass(&wc);
		
		registered_class = 1;
	}

	perse_widget_t* container = widget->child;
	if (container) {
		if (container->next) {
			perse_Log("ERROR WIN32:: SCROLL_PANEL multiple inner containers\n");
		}
	} else {
		perse_Log("ERROR WIN32:: SCROLL_PANEL has no inner container\n");
		container = widget;
	}

	scroll_panel_data_t* state = malloc(sizeof(scroll_panel_data_t));
	state->width = container->current_size.w;
	state->height = container->current_size.h;
	state->scroll_x = 0;
	state->scroll_y = 0;
	state->horizontal = container->current_size.w > widget->current_size.w;
	state->vertical = container->current_size.h > widget->current_size.h;
	state->index = AllocateIndex(widget);

	int position_x = widget->actual_pos.x;
	int position_y = widget->actual_pos.y;
	perse_widget_t* w = parent_offset(widget, &position_x, &position_y);

	int scroll_flags = 0;
	if (state->horizontal) scroll_flags |= WS_HSCROLL;
	if (state->vertical) scroll_flags |= WS_VSCROLL;

	HWND hwnd = CreateWindowEx(
		WS_EX_CONTROLPARENT | WS_EX_CLIENTEDGE,
		"libperse Scroll Panel Class",
		NULL,
		WS_CHILD | WS_VISIBLE | scroll_flags | WS_CLIPCHILDREN,
		position_x, position_y,
		widget->current_size.w, widget->current_size.h,
		w->system,
		(HMENU)(long long)state->index,
		(HINSTANCE)GetWindowLongPtr(w->system, GWLP_HINSTANCE), 
		widget
	);

	if (hwnd == NULL) {
		perse_Log("ERROR WIN32:: SCROLL_PANEL CreateWindowEx failed\n");
		return;
	}

	widget->system = hwnd;
	widget->data = state;

	update_scrollbar(widget);
}

void perse_ScrollPanelDestroy(perse_widget_t* widget) {
	FreeIndex(((scroll_panel_data_t*)widget->data)->index);
	free(widget->data);
	
	DestroyWindow(widget->system);
	
	widget->system = NULL;
	widget->data = NULL;
}

void perse_ScrollPanelSetProperty(perse_widget_t* widget, perse_property_t* p) {
	perse_Log("ERROR WIN32:: perse_ScrollPanelSetProperty() not implemented!\n");
}

void perse_ScrollPanelSetSizePos(perse_widget_t* widget) {
	perse_Log("ERROR WIN32:: perse_ScrollPanelSetSizePos() not implemented!\n");
}

void perse_ScrollPanelProcessCommand(perse_widget_t* widget, int wmEvent, long long wParam, long long lParam) {
	perse_Log("ERROR WIN32:: perse_ScrollPanelProcessCommand() not implemented!\n");
}