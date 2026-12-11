#include "progressbar.h"

#include "../utils.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commctrl.h>

void perse_ProgressBarCreate(perse_widget_t* widget) {
	int range = 0;
	int progress = 0;
	
	perse_prop_int(range, RANGE, widget, PROGRESS_BAR)
	perse_prop_int(progress, PROGRESS, widget, PROGRESS_BAR)
	
	int position_x = widget->actual_pos.x;
	int position_y = widget->actual_pos.y;
	perse_widget_t* w = parent_offset(widget, &position_x, &position_y);
	
	HWND hwnd = CreateWindowEx(
		0,
		PROGRESS_CLASS,
		NULL,
		WS_CHILD | WS_VISIBLE | PBS_SMOOTH,
		position_x, position_y,
		widget->current_size.w, widget->current_size.h,
		w->system,
		(HMENU)(long long)AllocateIndex(widget),
		(HINSTANCE)GetWindowLongPtr(w->system, GWLP_HINSTANCE), 
		NULL
	);
	
	if (hwnd == NULL) {
		perse_Log("ERROR WIN32:: PROGRESS_BAR CreateWindow failed\n");
		return;
	}

	SendMessage(hwnd, PBM_SETRANGE32, 0, range);
	SendMessage(hwnd, PBM_SETPOS, progress, 0);

	widget->system = hwnd;
}

void perse_ProgressBarDestroy(perse_widget_t* widget) {
	perse_Log("ERROR WIN32:: perse_ProgressBarDestroy() not implemented!\n");
}

void perse_ProgressBarSetProperty(perse_widget_t* widget, perse_property_t* p) {
	if (p->name == PERSE_NAME_RANGE && p->type == PERSE_TYPE_INTEGER) {
		SendMessage(widget->system, PBM_SETRANGE32, 0, p->integer);
	}
	if (p->name == PERSE_NAME_PROGRESS && p->type == PERSE_TYPE_INTEGER) {
		SendMessage(widget->system, PBM_SETPOS, p->integer, 0);
	}
}

void perse_ProgressBarSetSizePos(perse_widget_t* widget) {
	perse_Log("ERROR WIN32:: perse_ProgressBarSetSizePos() not implemented!\n");
}

void perse_ProgressBarProcessCommand(perse_widget_t* widget, int wmEvent, long long wParam, long long lParam) {
	perse_Log("ERROR WIN32:: perse_ProgressBarProcessCommand() not implemented!\n");
}