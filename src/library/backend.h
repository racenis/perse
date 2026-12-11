#ifndef PERSE_BACKEND_H
#define PERSE_BACKEND_H

#include "widget.h"

typedef struct {
	const char* version;
	const char* status_message;
} perse_backend_info_t;

static const char* backend_protocol_version = "v1";

extern void (*perse_BackendCreateWidget)(perse_widget_t*);
extern void (*perse_BackendDestroyWidget)(perse_widget_t*);

extern void (*perse_BackendSetProperty)(perse_widget_t*, perse_property_t*);
extern void (*perse_BackendSetSizePos)(perse_widget_t*);

extern void (*perse_BackendGetInfo)(perse_backend_info_t*);

extern void (*perse_BackendProcessEvents)();
extern int (*perse_BackendShouldQuit)();

void perse_LoadBackend();

#endif // PERSE_BACKEND_H