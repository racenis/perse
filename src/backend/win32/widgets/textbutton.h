#ifndef PERSE_BACKEND_WIN32_TEXT_BUTTON
#define PERSE_BACKEND_WIN32_TEXT_BUTTON

#include "../../library/widget.h"

void perse_TextButtonCreate(perse_widget_t* widget);
void perse_TextButtonDestroy(perse_widget_t* widget);
void perse_TextButtonSetProperty(perse_widget_t* widget, perse_property_t* p);
void perse_TextButtonSetSizePos(perse_widget_t* widget);

void perse_TextButtonProcessCommand(perse_widget_t*, int, long long, long long);

#endif // PERSE_BACKEND_WIN32_TEXT_BUTTON