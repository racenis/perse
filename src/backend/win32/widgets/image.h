#ifndef PERSE_BACKEND_WIN32_IMAGE
#define PERSE_BACKEND_WIN32_IMAGE

#include "../../library/widget.h"

void perse_ImageCreate(perse_widget_t* widget);
void perse_ImageDestroy(perse_widget_t* widget);
void perse_ImageSetProperty(perse_widget_t* widget, perse_property_t* p);
void perse_ImageSetSizePos(perse_widget_t* widget);

void perse_ImageProcessCommand(perse_widget_t*, int, long long, long long);

#endif // PERSE_BACKEND_WIN32_IMAGE