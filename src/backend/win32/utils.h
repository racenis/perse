#ifndef PERSE_BACKEND_WIN32_UTILS
#define PERSE_BACKEND_WIN32_UTILS

#include <stddef.h>

#include "../../library/widget.h"

extern void (*perse_Log)(const char* fmt, ...);
extern int should_quit;

// finds a given property
static perse_property_t* prop(perse_name_t name, perse_widget_t* widg) {
	perse_property_t* p = widg->property;
	while (p && p->name != name && (p = p->next));
	return p;
}

typedef struct {
	int width, height;
	int scroll_x, scroll_y;
	int horizontal, vertical;
	int index;
} scroll_panel_data_t;

// same as parent(), but adjusts widget position for win32 quirks
static perse_widget_t* parent_offset(perse_widget_t* widg, int* x, int* y) {
	while (widg = widg->parent) {
		switch (widg->type) {
			case PERSE_WIDGET_WINDOW:
			case PERSE_WIDGET_TAB_GROUP:
			case PERSE_WIDGET_PANEL:
				return widg;
			case PERSE_WIDGET_SCROLL_PANEL:
				*x -= ((scroll_panel_data_t*)widg->data)->scroll_x;
				*y -= ((scroll_panel_data_t*)widg->data)->scroll_y;
				return widg;
			case PERSE_WIDGET_GROUP_PANEL:
				*x += widg->actual_pos.x;
				*y += widg->actual_pos.y;
			default: continue;
		}
	}
	
	return NULL;
}

// finds an index of a child widget
static int index_in_parent(perse_widget_t* widg) {
	int index = 0;
	for (perse_widget_t* it = widg->parent->child; it; it = it->next) {
		if (it == widg) return index;
		index++;
	}
	return -1;
}

// finds widget's window
static perse_widget_t* window(perse_widget_t* widg) {
	// TODO: instead of finding root widget, find one that is a WINDOW type
	while (widg->parent) widg = widg->parent;
	return widg;
}

// finds if there exists an ancestor of a type
static perse_widget_t* ancestor_of_type(perse_widget_t* widg, perse_type_t type) {
	while (widg && widg->type != type) {
		widg = widg->parent;
	}
	return widg;
}

// finds a child widget from an index
static perse_widget_t* child_from_index(perse_widget_t* parent, int index) {
	perse_widget_t* child = parent->child;
	for (int i = 0; child && i <= index; i++, child = child->next) {
		if (i == index) return child;
	}
	
	return NULL;
}

int AllocateIndex(perse_widget_t* widget);
void FreeIndex(int index);
perse_widget_t* LookupWidget(int index);

#define perse_prop_str(Variable, Name, Widget, WidgetName) \
{ \
	perse_property_t* p = NULL; \
	if (p = prop(PERSE_NAME_##Name, Widget)) { \
		if (p->type != PERSE_TYPE_STRING) { \
			perse_Log("ERROR WIN32:: " #WidgetName " property " #Name " not string\n"); \
		} else { \
			Variable = p->string; \
			p->changed = 0; \
		} \
	} \
}

#define perse_prop_int(Variable, Name, Widget, WidgetName) \
{ \
	perse_property_t* p = NULL; \
	if (p = prop(PERSE_NAME_##Name, Widget)) { \
		if (p->type != PERSE_TYPE_INTEGER) { \
			perse_Log("ERROR WIN32:: " #WidgetName " property " #Name " not integer\n"); \
		} else { \
			Variable = p->integer; \
			p->changed = 0; \
		} \
	} \
}

#define perse_prop_bool(Variable, Name, Widget, WidgetName) \
{ \
	perse_property_t* p = NULL; \
	if (p = prop(PERSE_NAME_##Name, Widget)) { \
		if (p->type != PERSE_TYPE_BOOLEAN) { \
			perse_Log("ERROR WIN32:: " #WidgetName " property " #Name " not boolean\n"); \
		} else { \
			Variable = p->boolean; \
			p->changed = 0; \
		} \
	} \
}

#endif // PERSE_BACKEND_WIN32_UTILS