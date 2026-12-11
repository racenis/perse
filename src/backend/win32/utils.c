#include "utils.h"

#include <stdlib.h>

// returns true for types that have a hwnd and widgets can be inserted into
static int attachable(perse_widget_t* widg) {
	switch (widg->type) {
		case PERSE_WIDGET_WINDOW:
		case PERSE_WIDGET_TAB_GROUP:
		case PERSE_WIDGET_PANEL:
		case PERSE_WIDGET_SCROLL_PANEL:
			return 1;
		default:
			return 0;
	}
}

// finds first ancestor widget that has a meaningful hwnd associated with it
static perse_widget_t* parent(perse_widget_t* widg) {
	while ((widg = widg->parent) && !attachable(widg));
	return widg;
}

typedef struct {
	perse_widget_t* widget;
} win32_widget_t;

const int WIN32_WIDGET_SIZE = 1000;
static win32_widget_t win32_widgets[1000];

int AllocateIndex(perse_widget_t* widget) {
	
	// TODO: add free list
	
	int index = -1;
	for (int i = 0; i < WIN32_WIDGET_SIZE; i++) {
		if (win32_widgets[i].widget) continue;
			
		index = i;
		break;
	}
	
	if (index == -1) {
		perse_Log("ERROR WIN32:: ran out of WIN32_WIDGET_SIZE\n");
		abort();
	}
	
	win32_widgets[index].widget = widget;
	
	// offsetting the index a bit, so that it doesn't conflict with reserved
	// win32 indexes
	index += 1000;
	
	widget->data = (void*)(long long)index;
	
	return index;
}

void FreeIndex(int index) {
	if (index < 1000 || index >= 1000 + WIN32_WIDGET_SIZE) {
		perse_Log("ERROR WIN32:: windows index %i out of bounds\n", index);
		abort();
	}
	
	index -= 1000;
	win32_widgets[index].widget = NULL;
}

perse_widget_t* LookupWidget(int index) {
	if (index < 1000 || index >= 1000 + WIN32_WIDGET_SIZE) {
		perse_Log("ERROR WIN32:: windows index %i out of bounds\n", index);
		abort();
	}
	
	index -= 1000;
	return win32_widgets[index].widget;
}