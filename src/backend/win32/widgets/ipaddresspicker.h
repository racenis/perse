#ifndef PERSE_BACKEND_WIN32_IP_ADDRESS_PICKER
#define PERSE_BACKEND_WIN32_IP_ADDRESS_PICKER

#include "../../library/widget.h"

void perse_IPAddressPickerCreate(perse_widget_t* widget);
void perse_IPAddressPickerDestroy(perse_widget_t* widget);
void perse_IPAddressPickerSetProperty(perse_widget_t* widget, perse_property_t* p);
void perse_IPAddressPickerSetSizePos(perse_widget_t* widget);

void perse_IPAddressPickerProcessCommand(perse_widget_t*, int, long long, long long);

#endif // PERSE_BACKEND_WIN32_IP_ADDRESS_PICKER