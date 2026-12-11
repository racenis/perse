#ifndef PERSE_BACKEND_WIN32_COMBO_BOX
#define PERSE_BACKEND_WIN32_COMBO_BOX

#include "../../library/widget.h"

void perse_ComboBoxCreate(perse_widget_t* widget);
void perse_ComboBoxDestroy(perse_widget_t* widget);
void perse_ComboBoxSetProperty(perse_widget_t* widget, perse_property_t* p);
void perse_ComboBoxSetSizePos(perse_widget_t* widget);

void perse_ComboBoxProcessCommand(perse_widget_t*, int, long long, long long);

void perse_ComboBoxCreateItem(perse_widget_t*);
void perse_ComboBoxDestroyItem(perse_widget_t*);
void perse_ComboBoxSetPropertyItem(perse_widget_t*, perse_property_t*);

#endif // PERSE_BACKEND_WIN32_COMBO_BOX