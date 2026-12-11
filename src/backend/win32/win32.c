#include "../../library/widget.h"

#include "utils.h"

#include "widgets/window.h"
#include "widgets/menubar.h"
#include "widgets/statusbar.h"
#include "widgets/item.h"
#include "widgets/tabpanel.h"
#include "widgets/tabgroup.h"
#include "widgets/panel.h"
#include "widgets/grouppanel.h"
#include "widgets/scrollpanel.h"
#include "widgets/arrowbutton.h"
#include "widgets/textbutton.h"
#include "widgets/imagebutton.h"
#include "widgets/combobox.h"
#include "widgets/checkbox.h"
#include "widgets/radiobutton.h"
#include "widgets/listbox.h"
#include "widgets/textbox.h"
#include "widgets/textarea.h"
#include "widgets/label.h"
#include "widgets/datepicker.h"
#include "widgets/ipaddresspicker.h"
#include "widgets/image.h"
#include "widgets/canvas.h"
#include "widgets/progressbar.h"
#include "widgets/propertylist.h"
#include "widgets/treeview.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commctrl.h>

#pragma comment(linker,"\"/manifestdependency:type='win32' \
name='Microsoft.Windows.Common-Controls' version='6.0.0.0' \
processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")

#ifdef _WIN32
  #define PERSE_API __declspec(dllexport)
#else
  #define PERSE_API __attribute__((visibility("default")))
#endif

static void (*log)(const char* fmt, ...) = NULL;
void (*perse_Log)(const char* fmt, ...) = NULL;

int should_quit = 0;

PERSE_API void perse_impl_BackendSetLogger(void(*fn)(const char* fmt, ...)) {
	log = fn;
	perse_Log = fn;
}

PERSE_API void perse_impl_BackendProcessEvents() {
	MSG msg = {};

	if (GetMessage(&msg, NULL, 0, 0) > 0) {
		TranslateMessage(&msg);
		DispatchMessage(&msg);

		while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) {
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}
	}
}

PERSE_API int perse_impl_BackendShouldQuit() {
	return should_quit;
}

// returns true for types that have a hwnd and widgets can be inserted into
static int attachable(perse_widget_t* widg) {
	switch (widg->type) {
		case PERSE_WIDGET_WINDOW:
		case PERSE_WIDGET_TAB_GROUP:
		case PERSE_WIDGET_PANEL:
		//case PERSE_WIDGET_GROUP_PANEL:
		case PERSE_WIDGET_SCROLL_PANEL:
			return 1;
		default:
			return 0;
	}
}

// finds first ancestor widget that has a meaningful hwnd associated with it
static perse_widget_t* parent(perse_widget_t* widg) {
	while ((widg = widg->parent) && !attachable(widg));
	return widg;
}

typedef struct {
	perse_widget_t* widget;
} win32_widget_t;

const int WIN32_WIDGET_SIZE = 1000;
static win32_widget_t win32_widgets[1000];

int AllocateIndex(perse_widget_t* widget) {
	
	// TODO: add free list
	
	int index = -1;
	for (int i = 0; i < WIN32_WIDGET_SIZE; i++) {
		if (win32_widgets[i].widget) continue;
			
		index = i;
		break;
	}
	
	if (index == -1) {
		log("ERROR WIN32:: ran out of WIN32_WIDGET_SIZE\n");
		abort();
	}
	
	win32_widgets[index].widget = widget;
	
	// offsetting the index a bit, so that it doesn't conflict with reserved
	// win32 indexes
	index += 1000;
	
	widget->data = (void*)(long long)index;
	
	return index;
}

void FreeIndex(int index) {
	if (index < 1000 || index >= 1000 + WIN32_WIDGET_SIZE) {
		log("ERROR WIN32:: windows index %i out of bounds\n", index);
		abort();
	}
	
	index -= 1000;
	win32_widgets[index].widget = NULL;
}

perse_widget_t* LookupWidget(int index) {
	if (index < 1000 || index >= 1000 + WIN32_WIDGET_SIZE) {
		log("ERROR WIN32:: windows index %i out of bounds\n", index);
		abort();
	}
	
	index -= 1000;
	return win32_widgets[index].widget;
}

PERSE_API void perse_impl_BackendCreateWidget(perse_widget_t* widget) {
	switch (widget->type) {
		case PERSE_WIDGET_INVALID:
			log("ERROR WIN32:: BackendCreateWidget passed in an INVALID\n");
		break;
	
		case PERSE_WIDGET_ABSOLUTE_LAYOUT:
		case PERSE_WIDGET_HORIZONTAL_LAYOUT:
		case PERSE_WIDGET_VERTICAL_LAYOUT:
		case PERSE_WIDGET_GRID_LAYOUT:
		case PERSE_WIDGET_FLOW_LAYOUT:
		case PERSE_WIDGET_SPLITTER_LAYOUT:
		case PERSE_WIDGET_FLEX_LAYOUT:
			// layouts don't need anything!!! fake widgets
			break;
		
		case PERSE_WIDGET_WINDOW:				perse_WindowCreate(widget);				return;
		case PERSE_WIDGET_MENU_BAR:				perse_MenuBarCreate(widget);			return;
		case PERSE_WIDGET_STATUS_BAR:			perse_StatusBarCreate(widget);			return;
		case PERSE_WIDGET_ITEM:					perse_ItemCreate(widget);				return;
		case PERSE_WIDGET_TAB_GROUP:			perse_TabGroupCreate(widget);			return;
		case PERSE_WIDGET_TAB_PANEL:			perse_TabPanelCreate(widget);			return;
		case PERSE_WIDGET_PANEL:				perse_PanelCreate(widget);				return;
		case PERSE_WIDGET_GROUP_PANEL:			perse_GroupPanelCreate(widget);			return;
		case PERSE_WIDGET_SCROLL_PANEL:			perse_ScrollPanelCreate(widget);		return;
		case PERSE_WIDGET_ARROW_BUTTON:			perse_ArrowButtonCreate(widget);		return;
		case PERSE_WIDGET_TEXT_BUTTON:			perse_TextButtonCreate(widget);			return;
		case PERSE_WIDGET_IMAGE_BUTTON:			perse_ImageButtonCreate(widget);		return;
		case PERSE_WIDGET_CHECK_BOX:			perse_CheckBoxCreate(widget);			return;
		case PERSE_WIDGET_RADIO_BUTTON:			perse_RadioButtonCreate(widget);		return;
		case PERSE_WIDGET_COMBO_BOX:			perse_ComboBoxCreate(widget);			return;
		case PERSE_WIDGET_LIST_BOX:				perse_ListBoxCreate(widget);			return;
		case PERSE_WIDGET_TEXT_AREA:			perse_TextAreaCreate(widget);			return;
		case PERSE_WIDGET_TEXT_BOX:				perse_TextBoxCreate(widget);			return;
		case PERSE_WIDGET_LABEL:				perse_LabelCreate(widget);				return;
		case PERSE_WIDGET_DATE_PICKER:			perse_DatePickerCreate(widget);			return;
		case PERSE_WIDGET_IP_ADDRESS_PICKER:	perse_IPAddressPickerCreate(widget);	return;
		case PERSE_WIDGET_IMAGE:				perse_ImageCreate(widget);				return;
		case PERSE_WIDGET_CANVAS:				perse_CanvasCreate(widget);				return;
		case PERSE_WIDGET_PROGRESS_BAR:			perse_ProgressBarCreate(widget);		return;
		case PERSE_WIDGET_PROPERTY_LIST:		perse_PropertyListCreate(widget);		return;
		case PERSE_WIDGET_TREE_VIEW:			perse_TreeViewCreate(widget);			return;
	}
}

PERSE_API void perse_impl_BackendDestroyWidget(perse_widget_t* widget) {
	switch (widget->type) {
		case PERSE_WIDGET_INVALID:
			log("ERROR WIN32:: BackendDestroyWidget passed in an INVALID\n");
		break;
	
		case PERSE_WIDGET_ABSOLUTE_LAYOUT:
		case PERSE_WIDGET_HORIZONTAL_LAYOUT:
		case PERSE_WIDGET_VERTICAL_LAYOUT:
		case PERSE_WIDGET_GRID_LAYOUT:
		case PERSE_WIDGET_FLOW_LAYOUT:
		case PERSE_WIDGET_SPLITTER_LAYOUT:
		case PERSE_WIDGET_FLEX_LAYOUT:
			// layouts don't need anything!!! fake widgets
			break;
				
		case PERSE_WIDGET_ITEM:				perse_ItemDestroy(widget);			return;
		case PERSE_WIDGET_SCROLL_PANEL:		perse_ScrollPanelDestroy(widget);	return;
		case PERSE_WIDGET_WINDOW:			perse_WindowDestroy(widget);		return;
		case PERSE_WIDGET_TAB_PANEL:		perse_TabPanelDestroy(widget);		return;
		case PERSE_WIDGET_MENU_BAR:			perse_MenuBarDestroy(widget);		return;
		case PERSE_WIDGET_STATUS_BAR:
		case PERSE_WIDGET_TAB_GROUP:
		case PERSE_WIDGET_PANEL:
		case PERSE_WIDGET_GROUP_PANEL:
		case PERSE_WIDGET_ARROW_BUTTON:
		case PERSE_WIDGET_TEXT_BUTTON:
		case PERSE_WIDGET_IMAGE_BUTTON:
		case PERSE_WIDGET_COMBO_BOX:
		case PERSE_WIDGET_TEXT_AREA:
		case PERSE_WIDGET_TEXT_BOX:
		case PERSE_WIDGET_LABEL:
		case PERSE_WIDGET_DATE_PICKER:
		case PERSE_WIDGET_IP_ADDRESS_PICKER:
		case PERSE_WIDGET_IMAGE:
		case PERSE_WIDGET_CANVAS:
		case PERSE_WIDGET_PROGRESS_BAR:
		case PERSE_WIDGET_PROPERTY_LIST:
		case PERSE_WIDGET_TREE_VIEW:
		default:
			if (!widget->system) log("ERROR WIN32:: widg t %i no system??\n", widget->type);
			if (!widget->data) log("ERROR WIN32:: widg t %i no data??\n", widget->type);
			
			FreeIndex((long long)widget->data);
			DestroyWindow(widget->system);
			
			widget->system = NULL;
			widget->data = NULL;
			
			break;
	}
}

PERSE_API void perse_impl_BackendSetProperty(perse_widget_t* widget, perse_property_t* p) {
	switch (widget->type) {
		case PERSE_WIDGET_INVALID:
			log("ERROR WIN32:: BackendSetProperty passed in an INVALID\n");
		return;
	
		case PERSE_WIDGET_ABSOLUTE_LAYOUT:
		case PERSE_WIDGET_HORIZONTAL_LAYOUT:
		case PERSE_WIDGET_VERTICAL_LAYOUT:
		case PERSE_WIDGET_GRID_LAYOUT:
		case PERSE_WIDGET_FLOW_LAYOUT:
		case PERSE_WIDGET_SPLITTER_LAYOUT:
		case PERSE_WIDGET_FLEX_LAYOUT:
			// layouts don't need anything!!! fake widgets
			return;
		
		case PERSE_WIDGET_WINDOW:				perse_WindowSetProperty(widget, p);				return;
		case PERSE_WIDGET_MENU_BAR:				perse_MenuBarSetProperty(widget, p);			return;
		case PERSE_WIDGET_STATUS_BAR:			perse_StatusBarSetProperty(widget, p);			return;
		case PERSE_WIDGET_TAB_PANEL:			perse_TabPanelSetProperty(widget, p);			return;
		case PERSE_WIDGET_ITEM:					perse_ItemSetProperty(widget, p);				return;
		case PERSE_WIDGET_PANEL:				perse_PanelSetProperty(widget, p);				return;
		case PERSE_WIDGET_GROUP_PANEL:			perse_GroupPanelSetProperty(widget, p);			return;
		case PERSE_WIDGET_SCROLL_PANEL:			perse_ScrollPanelSetProperty(widget, p);		return;
		case PERSE_WIDGET_ARROW_BUTTON:			perse_ArrowButtonSetProperty(widget, p);		return;
		case PERSE_WIDGET_TEXT_BUTTON:			perse_TextButtonSetProperty(widget, p);			return;
		case PERSE_WIDGET_IMAGE_BUTTON:			perse_ImageButtonSetProperty(widget, p);		return;
		case PERSE_WIDGET_CHECK_BOX:			perse_CheckBoxSetProperty(widget, p);			return;
		case PERSE_WIDGET_RADIO_BUTTON:			perse_RadioButtonSetProperty(widget, p);		return;
		case PERSE_WIDGET_COMBO_BOX:			perse_ComboBoxSetProperty(widget, p);			return;
		case PERSE_WIDGET_TEXT_AREA:			perse_TextBoxSetProperty(widget, p);			return;
		case PERSE_WIDGET_TEXT_BOX:				perse_TextAreaSetProperty(widget, p);			return;
		case PERSE_WIDGET_LABEL:				perse_LabelSetProperty(widget,  p);				return;
		case PERSE_WIDGET_DATE_PICKER:			perse_DatePickerSetProperty(widget, p);			return;
		case PERSE_WIDGET_IP_ADDRESS_PICKER:	perse_IPAddressPickerSetProperty(widget, p);	return;
		case PERSE_WIDGET_IMAGE:				perse_ImageSetProperty(widget, p);				return;
		case PERSE_WIDGET_CANVAS:				perse_CanvasSetProperty(widget, p);				return;
		case PERSE_WIDGET_PROGRESS_BAR:			perse_ProgressBarSetProperty(widget, p);		return;
		case PERSE_WIDGET_PROPERTY_LIST:		perse_PropertyListSetProperty(widget, p);		return;
		case PERSE_WIDGET_TREE_VIEW:			perse_TreeViewSetProperty(widget, p);			return;
	}
}

PERSE_API void perse_impl_BackendSetSizePos(perse_widget_t* widget) {
	switch (widget->type) {
		case PERSE_WIDGET_INVALID:
			log("ERROR WIN32:: BackendSetSizePos passed in an INVALID\n");
		break;
	
		case PERSE_WIDGET_ABSOLUTE_LAYOUT:
		case PERSE_WIDGET_HORIZONTAL_LAYOUT:
		case PERSE_WIDGET_VERTICAL_LAYOUT:
		case PERSE_WIDGET_GRID_LAYOUT:
		case PERSE_WIDGET_FLOW_LAYOUT:
		case PERSE_WIDGET_SPLITTER_LAYOUT:
		case PERSE_WIDGET_FLEX_LAYOUT:
			// layouts don't need anything!!! fake widgets
			break;
			
		case PERSE_WIDGET_ITEM:
		case PERSE_WIDGET_TAB_PANEL:
			// also fake items
			break;

		// unimplemented
		case PERSE_WIDGET_IMAGE_BUTTON:
		case PERSE_WIDGET_DATE_PICKER:
		case PERSE_WIDGET_IP_ADDRESS_PICKER:
		case PERSE_WIDGET_IMAGE:
		case PERSE_WIDGET_CANVAS:
		case PERSE_WIDGET_PROPERTY_LIST:
		case PERSE_WIDGET_TREE_VIEW:
		
		// generic windows
		case PERSE_WIDGET_WINDOW:
		case PERSE_WIDGET_MENU_BAR:
		case PERSE_WIDGET_STATUS_BAR:
		case PERSE_WIDGET_PANEL:
		case PERSE_WIDGET_GROUP_PANEL:
		case PERSE_WIDGET_SCROLL_PANEL:
		case PERSE_WIDGET_LIST_BOX:
		case PERSE_WIDGET_ARROW_BUTTON:
		case PERSE_WIDGET_TEXT_BUTTON:
		case PERSE_WIDGET_TEXT_AREA:
		case PERSE_WIDGET_TEXT_BOX:
		case PERSE_WIDGET_TAB_GROUP:
		case PERSE_WIDGET_PROGRESS_BAR:
		case PERSE_WIDGET_COMBO_BOX:
		case PERSE_WIDGET_LABEL: {
			int position_x = widget->actual_pos.x;
			int position_y = widget->actual_pos.y;
			parent_offset(widget, &position_x, &position_y);
			
			MoveWindow(
				widget->system, 
				position_x, position_y,
				widget->current_size.w, widget->current_size.h,
				TRUE
			);
		} break;
		
		
	}
}

// evil hack..
// TODO: fix
#include "../../library/property.c"
