#ifndef PERSE_BACKEND_WIN32_RADIO_BUTTON
#define PERSE_BACKEND_WIN32_RADIO_BUTTON

#include "../../library/widget.h"

void perse_RadioButtonCreate(perse_widget_t* widget);
void perse_RadioButtonDestroy(perse_widget_t* widget);
void perse_RadioButtonSetProperty(perse_widget_t* widget, perse_property_t* p);
void perse_RadioButtonSetSizePos(perse_widget_t* widget);

void perse_RadioButtonProcessCommand(perse_widget_t*, int, long long, long long);

#endif // PERSE_BACKEND_WIN32_RADIO_BUTTON