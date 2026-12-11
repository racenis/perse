#ifndef PERSE_BACKEND_WIN32_SCROLL_PANEL
#define PERSE_BACKEND_WIN32_SCROLL_PANEL

#include "../../library/widget.h"

void perse_ScrollPanelCreate(perse_widget_t* widget);
void perse_ScrollPanelDestroy(perse_widget_t* widget);
void perse_ScrollPanelSetProperty(perse_widget_t* widget, perse_property_t* p);
void perse_ScrollPanelSetSizePos(perse_widget_t* widget);

void perse_TextBoxProcessCommand(perse_widget_t*, int, long long, long long);

#endif // PERSE_BACKEND_WIN32_SCROLL_PANEL