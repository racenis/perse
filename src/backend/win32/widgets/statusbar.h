#ifndef PERSE_BACKEND_WIN32_STATUS_BAR
#define PERSE_BACKEND_WIN32_STATUS_BAR

#include "../../library/widget.h"

void perse_StatusBarCreate(perse_widget_t* widget);
void perse_StatusBarDestroy(perse_widget_t* widget);
void perse_StatusBarSetProperty(perse_widget_t* widget, perse_property_t* p);
void perse_StatusBarSetSizePos(perse_widget_t* widget);

void perse_StatusBarProcessCommand(perse_widget_t*, int, long long, long long);

void perse_StatusBarCreateItem(perse_widget_t*);
void perse_StatusBarDestroyItem(perse_widget_t*);
void perse_StatusBarSetPropertyItem(perse_widget_t*, perse_property_t*);

#endif // PERSE_BACKEND_WIN32_STATUS_BAR