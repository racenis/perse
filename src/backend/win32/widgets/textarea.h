#ifndef PERSE_BACKEND_WIN32_TEXT_AREA
#define PERSE_BACKEND_WIN32_TEXT_AREA

#include "../../library/widget.h"

void perse_TextAreaCreate(perse_widget_t* widget);
void perse_TextAreaDestroy(perse_widget_t* widget);
void perse_TextAreaSetProperty(perse_widget_t* widget, perse_property_t* p);
void perse_TextAreaSetSizePos(perse_widget_t* widget);

void perse_TextAreaProcessCommand(perse_widget_t*, int, long long, long long);

#endif // PERSE_BACKEND_WIN32_TEXT_AREA