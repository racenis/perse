#ifndef PERSE_BACKEND_WIN32_MENU_BAR
#define PERSE_BACKEND_WIN32_MENU_BAR

#include "../../library/widget.h"

void perse_MenuBarCreate(perse_widget_t* widget);
void perse_MenuBarDestroy(perse_widget_t* widget);
void perse_MenuBarSetProperty(perse_widget_t* widget, perse_property_t* p);
void perse_MenuBarSetSizePos(perse_widget_t* widget);

void perse_MenuBarProcessCommand(perse_widget_t*, int, long long, long long);

#endif // PERSE_BACKEND_WIN32_MENU_BAR