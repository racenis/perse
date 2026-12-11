#ifndef PERSE_BACKEND_WIN32_CANVAS
#define PERSE_BACKEND_WIN32_CANVAS

#include "../../library/widget.h"

void perse_CanvasCreate(perse_widget_t* widget);
void perse_CanvasDestroy(perse_widget_t* widget);
void perse_CanvasSetProperty(perse_widget_t* widget, perse_property_t* p);
void perse_CanvasSetSizePos(perse_widget_t* widget);

void perse_CanvasProcessCommand(perse_widget_t*, int, long long, long long);

#endif // PERSE_BACKEND_WIN32_CANVAS