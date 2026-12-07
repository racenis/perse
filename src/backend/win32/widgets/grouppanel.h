#ifndef PERSE_BACKEND_WIN32_GROUP_PANEL
#define PERSE_BACKEND_WIN32_GROUP_PANEL

#include "../../library/widget.h"

void perse_GroupPanelCreate(perse_widget_t* widget);
void perse_GroupPanelDestroy(perse_widget_t* widget);
void perse_GroupPanelSetProperty(perse_widget_t* widget, perse_property_t* p);
void perse_GroupPanelSetSizePos(perse_widget_t* widget);

void perse_GroupPanelProcessCommand(perse_widget_t*, int, long long, long long);

#endif // PERSE_BACKEND_WIN32_GROUP_PANEL