#ifndef PERSE_BACKEND_WIN32_DATE_PICKER
#define PERSE_BACKEND_WIN32_DATE_PICKER

#include "../../library/widget.h"

void perse_DatePickerCreate(perse_widget_t* widget);
void perse_DatePickerDestroy(perse_widget_t* widget);
void perse_DatePickerSetProperty(perse_widget_t* widget, perse_property_t* p);
void perse_DatePickerSetSizePos(perse_widget_t* widget);

void perse_DatePickerProcessCommand(perse_widget_t*, int, long long, long long);

#endif // PERSE_BACKEND_WIN32_DATE_PICKER