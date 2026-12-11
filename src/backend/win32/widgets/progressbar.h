#ifndef PERSE_BACKEND_WIN32_PROGRESS_BAR
#define PERSE_BACKEND_WIN32_PROGRESS_BAR

#include "../../library/widget.h"

void perse_ProgressBarCreate(perse_widget_t* widget);
void perse_ProgressBarDestroy(perse_widget_t* widget);
void perse_ProgressBarSetProperty(perse_widget_t* widget, perse_property_t* p);
void perse_ProgressBarSetSizePos(perse_widget_t* widget);

void perse_ProgressBarProcessCommand(perse_widget_t*, int, long long, long long);

#endif // PERSE_BACKEND_WIN32_PROGRESS_BAR