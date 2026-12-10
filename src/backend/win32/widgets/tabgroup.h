#ifndef PERSE_BACKEND_WIN32_TAB_GROUP
#define PERSE_BACKEND_WIN32_TAB_GROUP

#include "../../library/widget.h"

void perse_TabGroupCreate(perse_widget_t* widget);
void perse_TabGroupDestroy(perse_widget_t* widget);
void perse_TabGroupSetProperty(perse_widget_t* widget, perse_property_t* p);
void perse_TabGroupSetSizePos(perse_widget_t* widget);

void perse_TabGroupProcessCommand(perse_widget_t*, int, long long, long long);
void perse_TabGroupProcessNotify(perse_widget_t*, int, long long, long long);

#endif // PERSE_BACKEND_WIN32_TAB_GROUP