#ifndef PERSE_BACKEND_WIN32_ARROW_BUTTON
#define PERSE_BACKEND_WIN32_ARROW_BUTTON

#include "../../library/widget.h"

void perse_ArrowButtonCreate(perse_widget_t* widget);
void perse_ArrowButtonDestroy(perse_widget_t* widget);
void perse_ArrowButtonSetProperty(perse_widget_t* widget, perse_property_t* p);
void perse_ArrowButtonSetSizePos(perse_widget_t* widget);

void perse_ArrowButtonProcessCommand(perse_widget_t*, int, long long, long long);
int perse_ArrowButtonProcessDraw(perse_widget_t*, int, long long, long long);

#endif // PERSE_BACKEND_WIN32_ARROW_BUTTON