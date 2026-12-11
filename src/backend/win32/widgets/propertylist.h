#ifndef PERSE_BACKEND_WIN32_PROPERTY_LIST
#define PERSE_BACKEND_WIN32_PROPERTY_LIST

#include "../../library/widget.h"

void perse_PropertyListCreate(perse_widget_t* widget);
void perse_PropertyListDestroy(perse_widget_t* widget);
void perse_PropertyListSetProperty(perse_widget_t* widget, perse_property_t* p);
void perse_PropertyListSetSizePos(perse_widget_t* widget);

void perse_PropertyListProcessCommand(perse_widget_t*, int, long long, long long);

#endif // PERSE_BACKEND_WIN32_PROPERTY_LIST