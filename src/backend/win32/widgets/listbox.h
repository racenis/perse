#ifndef PERSE_BACKEND_WIN32_LIST_BOX
#define PERSE_BACKEND_WIN32_LIST_BOX

#include "../../library/widget.h"

void perse_ListBoxCreate(perse_widget_t* widget);
void perse_ListBoxDestroy(perse_widget_t* widget);
void perse_ListBoxSetProperty(perse_widget_t* widget, perse_property_t* p);
void perse_ListBoxSetSizePos(perse_widget_t* widget);

void perse_ListBoxProcessCommand(perse_widget_t*, int, long long, long long);

void perse_ListBoxCreateItem(perse_widget_t*);
void perse_ListBoxDestroyItem(perse_widget_t*);
void perse_ListBoxSetPropertyItem(perse_widget_t*, perse_property_t*);

#endif // PERSE_BACKEND_WIN32_LIST_BOX