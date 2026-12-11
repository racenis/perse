#ifndef PERSE_BACKEND_WIN32_ITEM
#define PERSE_BACKEND_WIN32_ITEM

#include "../../library/widget.h"

void perse_ItemCreate(perse_widget_t* widget);
void perse_ItemDestroy(perse_widget_t* widget);
void perse_ItemSetProperty(perse_widget_t* widget, perse_property_t* p);
void perse_ItemSetSizePos(perse_widget_t* widget);

void perse_ItemProcessCommand(perse_widget_t*, int, long long, long long);

#endif // PERSE_BACKEND_WIN32_ITEM