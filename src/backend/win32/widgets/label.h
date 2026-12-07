#ifndef PERSE_BACKEND_WIN32_LABEL
#define PERSE_BACKEND_WIN32_LABEL

#include "../../library/widget.h"

void perse_LabelCreate(perse_widget_t* widget);
void perse_LabelDestroy(perse_widget_t* widget);
void perse_LabelSetProperty(perse_widget_t* widget, perse_property_t* p);
void perse_LabelSetSizePos(perse_widget_t* widget);

void perse_LabelProcessCommand(perse_widget_t*, int, long long, long long);

#endif // PERSE_BACKEND_WIN32_LABEL