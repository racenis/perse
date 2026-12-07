#ifndef PERSE_BACKEND_WIN32_CHECK_BOX
#define PERSE_BACKEND_WIN32_CHECK_BOX

#include "../../library/widget.h"

void perse_CheckBoxCreate(perse_widget_t* widget);
void perse_CheckBoxDestroy(perse_widget_t* widget);
void perse_CheckBoxSetProperty(perse_widget_t* widget, perse_property_t* p);
void perse_CheckBoxSetSizePos(perse_widget_t* widget);

void perse_CheckBoxProcessCommand(perse_widget_t*, int, long long, long long);

#endif // PERSE_BACKEND_WIN32_CHECK_BOX