#ifndef PERSE_BACKEND_WIN32_TAB_PANEL
#define PERSE_BACKEND_WIN32_TAB_PANEL

#include "../../library/widget.h"

void perse_TabPanelCreate(perse_widget_t* widget);
void perse_TabPanelDestroy(perse_widget_t* widget);
void perse_TabPanelSetProperty(perse_widget_t* widget, perse_property_t* p);
void perse_TabPanelSetSizePos(perse_widget_t* widget);

void perse_TabPanelProcessCommand(perse_widget_t*, int, long long, long long);

#endif // PERSE_BACKEND_WIN32_TAB_PANEL