#ifndef PERSE_BACKEND_WIN32_MENU_BAR
#define PERSE_BACKEND_WIN32_MENU_BAR

#include "../../library/widget.h"

void perse_MenuBarCreate(perse_widget_t* widget);
void perse_MenuBarDestroy(perse_widget_t* widget);
void perse_MenuBarSetProperty(perse_widget_t* widget, perse_property_t* p);
void perse_MenuBarSetSizePos(perse_widget_t* widget);

void perse_MenuBarProcessCommand(perse_widget_t*, int, long long, long long);

void perse_MenuBarCreateItem(perse_widget_t*);
void perse_MenuBarDestroyItem(perse_widget_t*);
void perse_MenuBarSetPropertyItem(perse_widget_t*, perse_property_t*);

#endif // PERSE_BACKEND_WIN32_MENU_BAR