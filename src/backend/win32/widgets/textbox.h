#ifndef PERSE_BACKEND_WIN32_TEXT_BOX
#define PERSE_BACKEND_WIN32_TEXT_BOX

#include "../../library/widget.h"

void perse_TextBoxCreate(perse_widget_t* widget);
void perse_TextBoxDestroy(perse_widget_t* widget);
void perse_TextBoxSetProperty(perse_widget_t* widget, perse_property_t* p);
void perse_TextBoxSetSizePos(perse_widget_t* widget);

void perse_TextBoxProcessCommand(perse_widget_t*, int, long long, long long);

#endif // PERSE_BACKEND_WIN32_TEXT_BOX