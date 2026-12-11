#ifndef PERSE_BACKEND_WIN32_IMAGE_BUTTON
#define PERSE_BACKEND_WIN32_IMAGE_BUTTON

#include "../../library/widget.h"

void perse_ImageButtonCreate(perse_widget_t* widget);
void perse_ImageButtonDestroy(perse_widget_t* widget);
void perse_ImageButtonSetProperty(perse_widget_t* widget, perse_property_t* p);
void perse_ImageButtonSetSizePos(perse_widget_t* widget);

void perse_ImageButtonProcessCommand(perse_widget_t*, int, long long, long long);

#endif // PERSE_BACKEND_WIN32_IMAGE_BUTTON