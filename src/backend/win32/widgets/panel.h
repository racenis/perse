#ifndef PERSE_BACKEND_WIN32_PANEL
#define PERSE_BACKEND_WIN32_PANEL

#include "../../library/widget.h"

void perse_PanelCreate(perse_widget_t* widget);
void perse_PanelDestroy(perse_widget_t* widget);
void perse_PanelSetProperty(perse_widget_t* widget, perse_property_t* p);
void perse_PanelSetSizePos(perse_widget_t* widget);

void perse_PanelProcessCommand(perse_widget_t*, int, long long, long long);

#endif // PERSE_BACKEND_WIN32_PANEL