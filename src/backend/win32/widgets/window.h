#ifndef PERSE_BACKEND_WIN32_WINDOW
#define PERSE_BACKEND_WIN32_WINDOW

#include "../../library/widget.h"

void perse_WindowCreate(perse_widget_t* widget);
void perse_WindowDestroy(perse_widget_t* widget);
void perse_WindowSetProperty(perse_widget_t* widget, perse_property_t* p);
void perse_WindowSetSizePos(perse_widget_t* widget);

void perse_WindowProcessCommand(perse_widget_t*, int, long long, long long);

#endif // PERSE_BACKEND_WIN32_WINDOW