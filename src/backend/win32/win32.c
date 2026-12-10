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

static int should_quit = 0;

static HWND main_window = NULL;
static perse_widget_t* main_window_widg = NULL;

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

static LRESULT CALLBACK perse_WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
	case WM_COMMAND: {
		int wmId = LOWORD(wParam);
		int wmEvent = HIWORD(wParam);
		
		perse_widget_t* widget = LookupWidget(wmId);
		
		// ignore messages for uninitialized widgets
		if (!widget->system) break;
		
		switch (widget->type) {
			case PERSE_WIDGET_ARROW_BUTTON:
			case PERSE_WIDGET_TEXT_BUTTON:
				perse_TextButtonProcessCommand(widget, wmEvent, wParam, lParam);	break;
			case PERSE_WIDGET_CHECK_BOX:
				perse_CheckBoxProcessCommand(widget, wmEvent, wParam, lParam);		break;
			case PERSE_WIDGET_RADIO_BUTTON:
				perse_RadioButtonProcessCommand(widget, wmEvent, wParam, lParam);	break;
			case PERSE_WIDGET_LIST_BOX:
				perse_ListBoxProcessCommand(widget, wmEvent, wParam, lParam);		break;
			case PERSE_WIDGET_COMBO_BOX:
				perse_ComboBoxProcessCommand(widget, wmEvent, wParam, lParam);		break;
			case PERSE_WIDGET_TEXT_AREA:
				perse_TextAreaProcessCommand(widget, wmEvent, wParam, lParam);		break;
			case PERSE_WIDGET_TEXT_BOX:
				perse_TextBoxProcessCommand(widget, wmEvent, wParam, lParam);		break;
		}
	} break;

	case WM_NOTIFY: {
		int wmId = LOWORD(wParam);
		int wmEvent = HIWORD(wParam); // this isn't used?? TODO: fix
		
		perse_widget_t* widget = LookupWidget(wmId);
		
		// ignore messages for uninitialized widgets
		if (!widget->system) break;
		
		switch (widget->type) {
			case PERSE_WIDGET_TAB_GROUP:
				perse_TabGroupProcessNotify(widget, wmEvent, wParam, lParam);		break;
		}
	} break;
	
	case WM_SIZE: {
		int wmId = LOWORD(wParam);
		int wmEvent = HIWORD(wParam);
		
		perse_widget_t* widget = main_window_widg;
		if (wmId) widget = LookupWidget(wmId);
		
		if (widget->type != PERSE_WIDGET_WINDOW) {
			perse_Log("ERROR WIN32:: WM_SIZE not generated by window!\n");
			break;
		}
		
		int new_width = LOWORD(lParam);
		int new_height = HIWORD(lParam);
		
		if (widget->current_size.w == new_width) {
			if (widget->current_size.h == new_height) {
				break;
			}
		}
		
		widget->constraint_size.min.w = new_width;
		widget->constraint_size.max.w = new_width;
		
		widget->constraint_size.min.h = new_height;
		widget->constraint_size.max.h = new_height;
		
		widget->current_size.w = new_width;
		widget->current_size.h = new_height;
		widget->actual_size.w = new_width;
		widget->actual_size.h = new_height;
		
		perse_property_t* p = prop(PERSE_NAME_ON_RESIZE, widget);
		if (!p) {
			perse_Log("ERROR WIN32:: window has no ON_RESIZE\n");
		} else if (p->type != PERSE_TYPE_CALLBACK) {
			perse_Log("ERROR WIN32:: window ON_RESIZE wrong type\n");
		} else {
			p->callback(widget, NULL);
		}
		
	} break;
	
	case WM_DRAWITEM: {
		LPDRAWITEMSTRUCT draw = (LPDRAWITEMSTRUCT)lParam;
		perse_widget_t* widget = LookupWidget(draw->CtlID);
		
		if (widget->type == PERSE_WIDGET_ARROW_BUTTON) {
			return perse_ArrowButtonProcessDraw(widget, 0, wParam, lParam);
		}
	}
	
	case WM_CLOSE:
		DestroyWindow(hwnd);
		log("WIN32:: received WM_CLOSE\n");
		break;
	case WM_DESTROY:
		should_quit = 1;
		PostQuitMessage(0);
		log("WIN32:: received WM_DESTROY\n");
		return 0;
	case WM_QUIT:
		should_quit = 1;
		log("WIN32:: received WM_QUIT\n");
		break;
		
	case WM_PAINT: {
		PAINTSTRUCT ps;
		HDC hdc = BeginPaint(hwnd, &ps);

		//FillRect(hdc, &ps.rcPaint, (HBRUSH) (COLOR_WINDOW+1));

		EndPaint(hwnd, &ps);
	} return 0;
	}
	
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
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
		
		case PERSE_WIDGET_WINDOW: {
			static int registered_class = 0;
			
			// set up window class
			static WNDCLASS wc = {};
			
			if (!registered_class) {
				// TODO: check if this actually works
				INITCOMMONCONTROLSEX icc = {0};
				icc.dwSize = sizeof(icc);
				icc.dwICC = ICC_WIN95_CLASSES;
				InitCommonControlsEx(&icc);
				
				wc.lpfnWndProc   = perse_WindowProc;
				wc.hInstance     = GetModuleHandle(NULL);
				wc.hCursor = LoadCursor(NULL, IDC_ARROW);
				wc.hbrBackground = (HBRUSH)(COLOR_3DFACE + 1);
				wc.lpszClassName = "libperse Window Class";

				RegisterClass(&wc);
				
				registered_class = 1;
			}
			
			perse_property_t* p = NULL;
			
			// gather parameters
			const char* title = "libperse window";
			perse_prop_str(title, TITLE, widget, WIDGET_WINDOW)
			
			
			// calculate window size
			DWORD dwStyle = WS_OVERLAPPEDWINDOW;
			DWORD dwExStyle = 0;
			
			RECT desired_rect = { 0, 0, widget->current_size.w, widget->current_size.h};
			
			AdjustWindowRectEx(
				&desired_rect,
				dwStyle,
				FALSE, // set to true if menu
				dwExStyle
			);
			
			int requiredWidth = desired_rect.right - desired_rect.left;
			int requiredHeight = desired_rect.bottom - desired_rect.top;
			
			// create the window
			HWND hwnd = CreateWindowEx(
				dwExStyle,
				"libperse Window Class",
				title,
				dwStyle,

				widget->actual_pos.x, widget->actual_pos.y,
				requiredWidth, requiredHeight,

				NULL,       // Parent window
				NULL,       // Menu
				wc.hInstance,  // Instance handle
				NULL        // Additional application data
			);

			if (hwnd == NULL) {
				log("ERROR WIN32:: WIDGET_WINDOW CreateWindowEx failed\n");
				return;
			}
			
			// this means that this is the main window
			if (!widget->parent) {
				main_window = hwnd;
				main_window_widg = widget;
			}

			widget->system = hwnd;
			
			ShowWindow(hwnd, SW_NORMAL);
		} break;
		case PERSE_WIDGET_MENU_BAR:			perse_MenuBarCreate(widget);		return;
		case PERSE_WIDGET_STATUS_BAR:		perse_StatusBarCreate(widget);		return;
		case PERSE_WIDGET_ITEM:				perse_ItemCreate(widget);			return;
		case PERSE_WIDGET_TAB_GROUP:		perse_TabGroupCreate(widget);		return;
		case PERSE_WIDGET_TAB_PANEL:		perse_TabPanelCreate(widget);		return;
		case PERSE_WIDGET_PANEL:			perse_PanelCreate(widget);			return;
		case PERSE_WIDGET_GROUP_PANEL:		perse_GroupPanelCreate(widget);		return;
		case PERSE_WIDGET_SCROLL_PANEL:		perse_ScrollPanelCreate(widget);	return;
		case PERSE_WIDGET_ARROW_BUTTON:		perse_ArrowButtonCreate(widget);	return;
		case PERSE_WIDGET_TEXT_BUTTON:		perse_TextButtonCreate(widget);		return;
		case PERSE_WIDGET_IMAGE_BUTTON:											return;
		case PERSE_WIDGET_CHECK_BOX:		perse_CheckBoxCreate(widget);		return;
		case PERSE_WIDGET_RADIO_BUTTON:		perse_RadioButtonCreate(widget);	return;
		case PERSE_WIDGET_COMBO_BOX:		perse_ComboBoxCreate(widget);		return;
		case PERSE_WIDGET_LIST_BOX:			perse_ListBoxCreate(widget);		return;
		case PERSE_WIDGET_TEXT_AREA:		perse_TextAreaCreate(widget);		return;
		case PERSE_WIDGET_TEXT_BOX:			perse_TextBoxCreate(widget);		return;
		case PERSE_WIDGET_LABEL:			perse_LabelCreate(widget);			return;
		case PERSE_WIDGET_DATE_PICKER:											return;
		case PERSE_WIDGET_IP_ADDRESS_PICKER:									return;
		case PERSE_WIDGET_IMAGE:												return;
		case PERSE_WIDGET_CANVAS:												return;
		case PERSE_WIDGET_PROGRESS_BAR:		perse_ProgressBarCreate(widget);	return;
		case PERSE_WIDGET_PROPERTY_LIST:										return;
		case PERSE_WIDGET_TREE_VIEW:											return;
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
		
		case PERSE_WIDGET_TAB_PANEL:
			// doesn't have a win32 control attached
			break;
				
		case PERSE_WIDGET_MENU_BAR:
			// TODO: implement
			break;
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
		
		case PERSE_WIDGET_WINDOW:															return;
		case PERSE_WIDGET_MENU_BAR:															return;
		case PERSE_WIDGET_STATUS_BAR:														return;
		case PERSE_WIDGET_TAB_PANEL:			perse_TabPanelSetProperty(widget, p);		return;
		case PERSE_WIDGET_ITEM:					perse_ItemSetProperty(widget, p);			return;
		case PERSE_WIDGET_PANEL:				perse_PanelSetProperty(widget, p);			return;
		case PERSE_WIDGET_GROUP_PANEL:			perse_GroupPanelSetProperty(widget, p);		return;
		case PERSE_WIDGET_SCROLL_PANEL:														return;
		case PERSE_WIDGET_ARROW_BUTTON:			perse_ArrowButtonSetProperty(widget, p);	return;
		case PERSE_WIDGET_TEXT_BUTTON:			perse_TextButtonSetProperty(widget, p);		return;
		case PERSE_WIDGET_IMAGE_BUTTON:														return;
		case PERSE_WIDGET_CHECK_BOX:			perse_CheckBoxSetProperty(widget, p);		return;
		case PERSE_WIDGET_RADIO_BUTTON:			perse_RadioButtonSetProperty(widget, p);	return;
		case PERSE_WIDGET_COMBO_BOX:			perse_ComboBoxSetProperty(widget, p);		return;
		case PERSE_WIDGET_TEXT_AREA:			perse_TextBoxSetProperty(widget, p);		return;
		case PERSE_WIDGET_TEXT_BOX:				perse_TextAreaSetProperty(widget, p);		return;
		case PERSE_WIDGET_LABEL:				perse_LabelSetProperty(widget,  p);			return;
		case PERSE_WIDGET_DATE_PICKER:														return;
		case PERSE_WIDGET_IP_ADDRESS_PICKER:												return;
		case PERSE_WIDGET_IMAGE:															return;
		case PERSE_WIDGET_CANVAS:															return;
		case PERSE_WIDGET_PROGRESS_BAR:			perse_ProgressBarSetProperty(widget, p);	return;
		case PERSE_WIDGET_PROPERTY_LIST:													return;
		case PERSE_WIDGET_TREE_VIEW:														return;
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
		
		// unimplemented
		case PERSE_WIDGET_IMAGE_BUTTON:
		case PERSE_WIDGET_DATE_PICKER:
		case PERSE_WIDGET_IP_ADDRESS_PICKER:
		case PERSE_WIDGET_IMAGE:
		case PERSE_WIDGET_CANVAS:
		case PERSE_WIDGET_PROPERTY_LIST:
		case PERSE_WIDGET_TREE_VIEW:
	}
}

// evil hack..
// TODO: fix
#include "../../library/property.c"
