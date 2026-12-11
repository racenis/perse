#ifndef PERSE_BACKEND_WIN32_TREE_VIEW
#define PERSE_BACKEND_WIN32_TREE_VIEW

#include "../../library/widget.h"

void perse_TreeViewCreate(perse_widget_t* widget);
void perse_TreeViewDestroy(perse_widget_t* widget);
void perse_TreeViewSetProperty(perse_widget_t* widget, perse_property_t* p);
void perse_TreeViewSetSizePos(perse_widget_t* widget);

void perse_TreeViewProcessCommand(perse_widget_t*, int, long long, long long);

#endif // PERSE_BACKEND_WIN32_TREE_VIEW