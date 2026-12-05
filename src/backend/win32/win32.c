#include "../../library/widget.h"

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

static int should_quit = 0;

static HWND main_window = NULL;
static perse_widget_t* main_window_widg = NULL;

PERSE_API void perse_impl_BackendSetLogger(void(*fn)(const char* fmt, ...)) {
	log = fn;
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

// finds widget's window
static perse_widget_t* window(perse_widget_t* widg) {
	// TODO: instead of finding root widget, find one that is a WINDOW type
	while (widg->parent) widg = widg->parent;
	return widg;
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
	int width, height;
	int scroll_x, scroll_y;
	int horizontal, vertical;
	int index;
} scroll_panel_data_t;

// same as parent(), but adjusts widget position for win32 quirks
static perse_widget_t* parent_offset(perse_widget_t* widg, int* x, int* y) {
	while (widg = widg->parent) {
		switch (widg->type) {
			case PERSE_WIDGET_WINDOW:
			case PERSE_WIDGET_TAB_GROUP:
			case PERSE_WIDGET_PANEL:
				return widg;
			case PERSE_WIDGET_SCROLL_PANEL:
				*x -= ((scroll_panel_data_t*)widg->data)->scroll_x;
				*y -= ((scroll_panel_data_t*)widg->data)->scroll_y;
				return widg;
			case PERSE_WIDGET_GROUP_PANEL:
				*x += widg->actual_pos.x;
				*y += widg->actual_pos.y;
			default: continue;
		}
	}
	
	return NULL;
}

// finds if there exists an ancestor of a type
static perse_widget_t* ancestor_of_type(perse_widget_t* widg, perse_type_t type) {
	while (widg && widg->type != type) {
		widg = widg->parent;
	}
	return widg;
}

// finds a given property
static perse_property_t* prop(perse_name_t name, perse_widget_t* widg) {
	perse_property_t* p = widg->property;
	while (p && p->name != name && (p = p->next));
	return p;
}

// finds an index of a child widget
static int index_in_parent(perse_widget_t* widg) {
	int index = 0;
	for (perse_widget_t* it = widg->parent->child; it; it = it->next) {
		if (it == widg) return index;
		index++;
	}
	return -1;
}

// finds a child widget from an index
static perse_widget_t* child_from_index(perse_widget_t* parent, int index) {
	perse_widget_t* child = parent->child;
	for (int i = 0; child && i <= index; i++, child = child->next) {
		if (i == index) return child;
	}
	
	return NULL;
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

void recursive_show(perse_widget_t* w) {
	if (w->system) ShowWindow(w->system, SW_SHOW);
	for (perse_widget_t* c = w->child; c; c = c->next){
		recursive_show(c);
	} 
}

void recursive_hide(perse_widget_t* w) {
	if (w->system) ShowWindow(w->system, SW_HIDE);
	for (perse_widget_t* c = w->child; c; c = c->next){
		recursive_hide(c);
	} 
}

static void set_scrollbar(perse_widget_t* widget, int dir, int position) {
	scroll_panel_data_t* data = (scroll_panel_data_t*)widget->data;
	
	if (dir == SB_HORZ && !data->horizontal) return;
	if (dir == SB_VERT && !data->vertical) return;
	
	SCROLLINFO scroll_info = {sizeof(SCROLLINFO)};
	scroll_info.fMask = SIF_POS;
	scroll_info.nPos = position;
	SetScrollInfo(widget->system, dir, &scroll_info, TRUE);
	GetScrollInfo(widget->system, dir, &scroll_info);
	
	int delta = 0;
	if (dir == SB_HORZ) {
		delta = data->scroll_x - scroll_info.nPos;
		if (delta == 0) return;
		data->scroll_x = scroll_info.nPos;
	} else {
		delta = data->scroll_y - scroll_info.nPos;
		if (delta == 0) return;
		data->scroll_y = scroll_info.nPos;
	}
	
	ScrollWindowEx(widget->system,
				   dir == SB_HORZ ? delta : 0,
				   dir == SB_VERT ? delta : 0,
				   NULL, NULL, NULL, NULL,
				   SW_SCROLLCHILDREN | SW_INVALIDATE | SW_ERASE);
}

static void process_scrollbar(perse_widget_t* widget, int dir, int scroll_type) {
	SCROLLINFO info = {sizeof(SCROLLINFO)};
	info.fMask = SIF_ALL;
	GetScrollInfo(widget->system, dir, &info);
	
	int pos = info.nPos;
	switch (scroll_type) {
		case SB_LINEUP:		pos -= 20;				break;
		case SB_LINEDOWN:	pos += 20;				break;
		case SB_PAGEUP:		pos -= (int)info.nPage;	break;
		case SB_PAGEDOWN:	pos += (int)info.nPage;	break;
		case SB_THUMBTRACK:	pos = info.nTrackPos;	break;
		case SB_TOP:		pos = info.nMin;		break;
		case SB_BOTTOM:		pos = info.nMax;		break;
		default: return;
	}
	
	set_scrollbar(widget, dir, pos);
}

static void update_scrollbar(perse_widget_t* widget) {
	scroll_panel_data_t* data = (scroll_panel_data_t*)widget->data;
	
	RECT rc;
	GetClientRect(widget->system, &rc);
	
	SCROLLINFO info = {sizeof(SCROLLINFO)};
	info.fMask = SIF_RANGE | SIF_PAGE;
	info.nMin = 0;
	
	if (data->horizontal) {
		info.nMax = data->width - 1;
		info.nPage = rc.right;
		SetScrollInfo(widget->system, SB_HORZ, &info, TRUE);
	}
	
	GetClientRect(widget->system, &rc);
	
	if (data->vertical) {
		info.nMax = data->height - 1;
		info.nPage = rc.bottom;
		SetScrollInfo(widget->system, SB_VERT, &info, TRUE);
	}
	
	set_scrollbar(widget, SB_HORZ, GetScrollPos(widget->system, SB_HORZ));
	set_scrollbar(widget, SB_VERT, GetScrollPos(widget->system, SB_VERT));
}

static LRESULT CALLBACK perse_ScrollPanelProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
	perse_widget_t *widget = (perse_widget_t*)GetWindowLongPtr(hwnd, GWLP_USERDATA);
	
	switch (uMsg) {
	case WM_NCCREATE: {
		CREATESTRUCTW* cs = (CREATESTRUCTW*)lParam;
		SetWindowLongPtr(hwnd, GWLP_USERDATA, (LONG_PTR)cs->lpCreateParams);
		break;
	}
	case WM_SIZE:
		update_scrollbar(widget);
		return 0;
	case WM_HSCROLL:
		process_scrollbar(widget, SB_HORZ, LOWORD(wParam));
		return 0;
	case WM_VSCROLL:
		process_scrollbar(widget, SB_VERT, LOWORD(wParam));
		return 0;
	case WM_MOUSEWHEEL: {
		scroll_panel_data_t* data = (scroll_panel_data_t*)widget->data;
		
		int step = MulDiv(GET_WHEEL_DELTA_WPARAM(wParam), 40, WHEEL_DELTA);
		if (data->vertical) {
			set_scrollbar(widget, SB_VERT, data->scroll_y - step);
		} else {
			set_scrollbar(widget, SB_HORZ, data->scroll_x - step);
		}
		
		return 0;
	}
	case WM_LBUTTONDOWN:
		SetFocus(hwnd);
		return 0;
	case WM_COMMAND:
	case WM_NOTIFY:
		return SendMessage(GetParent(hwnd), uMsg, wParam, lParam);
	}
	
	return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

static LRESULT CALLBACK perse_WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
	//log("WIN32:: received %hx\n", uMsg);
	
    switch (uMsg) {
	case WM_COMMAND: {
		int wmId = LOWORD(wParam);
		int wmEvent = HIWORD(wParam);
		
		perse_widget_t* widget = LookupWidget(wmId);
		
		// ignore messages for uninitialized widgets
		if (!widget->system) break;
		
		switch (widget->type) {
			
			// button events
			case PERSE_WIDGET_ARROW_BUTTON:
			case PERSE_WIDGET_TEXT_BUTTON:
			switch (wmEvent) {
				case BN_CLICKED: {
					perse_property_t* p = prop(PERSE_NAME_ON_CLICK, widget);
					if (!p) {
						log("ERROR WIN32:: perse_WindowProc button on click missing\n");
					} else if (p->type != PERSE_TYPE_CALLBACK) {
						log("ERROR WIN32:: perse_WindowProc button on click wrong type\n");
					} else {
						p->callback(widget, NULL);
					}
				} break;
			} break;
			
			// checkbox events
			case PERSE_WIDGET_CHECK_BOX:
			switch (wmEvent) {
				case BN_CLICKED: {
					perse_property_t* p = prop(PERSE_NAME_ON_CLICK, widget);
					if (!p) {
						log("ERROR WIN32:: perse_WindowProc button on click missing\n");
					} else if (p->type != PERSE_TYPE_CALLBACK) {
						log("ERROR WIN32:: perse_WindowProc button on click wrong type\n");
					} else {
						p->callback(widget, NULL);
						
						LRESULT state = SendMessage((HWND)lParam, BM_GETCHECK, 0, 0);
						if (state == BST_CHECKED) {
							// we could call with a bool?
						}
					}
				} break;
			} break;
	
			// radio button events
			case PERSE_WIDGET_RADIO_BUTTON:
			switch (wmEvent) {
				case BN_CLICKED: {
					perse_property_t* p = prop(PERSE_NAME_ON_CLICK, widget);
					if (!p) {
						log("ERROR WIN32:: perse_WindowProc button on click missing\n");
					} else if (p->type != PERSE_TYPE_CALLBACK) {
						log("ERROR WIN32:: perse_WindowProc button on click wrong type\n");
					} else {
						p->callback(widget, NULL);
					}
				} break;
			} break;
	
			// listbox events
			case PERSE_WIDGET_LIST_BOX:
			switch (wmEvent) {
				case LBN_SELCHANGE: {
					int index = SendMessage(widget->system, LB_GETCURSEL, 0, 0);
					
					perse_property_t* p = prop(PERSE_NAME_ON_CLICK, widget);
					if (p && p->type != PERSE_TYPE_CALLBACK) {
						log("ERROR WIN32:: perse_WindowProc listbox on click wrong type\n");
						break;
					} else if(p) {
						p->callback(widget, NULL);
					}
					
					if (index < 0) break;
					
					perse_widget_t* child = child_from_index(widget, index);
					
					p = prop(PERSE_NAME_ON_CLICK, child);
					if (p && p->type != PERSE_TYPE_CALLBACK) {
						log("ERROR WIN32:: perse_WindowProc listbox on click wrong type\n");
					} else if (p) {
						p->callback(child, NULL);
					}
				
				} break;
			} break;
			
			// combobox events
			case PERSE_WIDGET_COMBO_BOX:
			switch (wmEvent) {
				case CBN_SELCHANGE: {
					int index = SendMessage(widget->system, CB_GETCURSEL, 0, 0);
					
					perse_property_t* p = prop(PERSE_NAME_ON_CLICK, widget);
					if (p && p->type != PERSE_TYPE_CALLBACK) {
						log("ERROR WIN32:: perse_WindowProc combobox on click wrong type\n");
						break;
					} else if (p) {
						p->callback(widget, NULL);
					}
					
					if (index < 0) break;
					
					perse_widget_t* child = child_from_index(widget, index);
					
					p = prop(PERSE_NAME_ON_CLICK, child);
					if (p && p->type != PERSE_TYPE_CALLBACK) {
						log("ERROR WIN32:: perse_WindowProc combobox on click wrong type\n");
					} else if (p) {
						p->callback(child, NULL);
					}
				
				} break;
				
				case CBN_EDITCHANGE: {
					char text_string[256];
						GetWindowText(widget->system, text_string, sizeof(text_string));
						perse_property_t* text = perse_CreatePropertyString(text_string);
						
						perse_property_t* p = prop(PERSE_NAME_ON_CHANGE, widget);
						if (p && p->type != PERSE_TYPE_CALLBACK) {
							log("ERROR WIN32:: perse_WindowProc COMBO_BOX ON_CHANGE wrong type\n");
						} else if (p) {
							p->callback(widget, text);
						}
						
						perse_DestroyProperty(text);
				} break;
				
			} break;
			
			// textbox events
			case PERSE_WIDGET_TEXT_AREA:
			case PERSE_WIDGET_TEXT_BOX: {
				switch (wmEvent) {
					case EN_CHANGE: {
						char text_string[256];
						GetWindowText(widget->system, text_string, sizeof(text_string));
						perse_property_t* text = perse_CreatePropertyString(text_string);

						perse_property_t* p = prop(PERSE_NAME_ON_CHANGE, widget);
						if (p && p->type != PERSE_TYPE_CALLBACK) {
							log("ERROR WIN32:: perse_WindowProc textbox on change wrong type\n");
						} else if (p) {
							p->callback(widget, text);
						}
						
						perse_DestroyProperty(text);
						
					} break;
				}
			} break;
		}
	} break;

	case WM_NOTIFY: {
		int wmId = LOWORD(wParam);
		int wmEvent = HIWORD(wParam); // this isn't used?? TODO: fix
		
		perse_widget_t* widget = LookupWidget(wmId);
		
		// ignore messages for uninitialized widgets
		if (!widget->system) break;
		
		switch (widget->type) {
			case PERSE_WIDGET_TAB_GROUP: {
				int selection = TabCtrl_GetCurSel(widget->system);
				log("cliclked on tab groop : %i \n", selection);
				
				int child = 0;
				for (perse_widget_t* c = widget->child; c; c = c->next){
					if (child == selection) {
						recursive_show(c);
					} else {
						recursive_hide(c);
					}
					child++;
				}
			} break;
		}
	} break;
	
	case WM_SIZE: {
		
		int new_width = LOWORD(lParam);
		int new_height = HIWORD(lParam);
		
		//log("it is %i by %i\n", new_width, new_height);
		//log("and was %i by %i\n", main_window_widg->current_size.w, main_window_widg->current_size.h);
		
		if (main_window != hwnd) {
			log("ERROR WIN32:: resize generated by not main window\n");
			break;
		}
		
		if (main_window_widg->current_size.w == new_width) {
			if (main_window_widg->current_size.h == new_height) {
				break;
			}
		}
		
		main_window_widg->constraint_size.min.w = new_width;
		main_window_widg->constraint_size.max.w = new_width;
		
		main_window_widg->constraint_size.min.h = new_height;
		main_window_widg->constraint_size.max.h = new_height;
		
		main_window_widg->current_size.w = new_width;
		main_window_widg->current_size.h = new_height;
		main_window_widg->actual_size.w = new_width;
		main_window_widg->actual_size.h = new_height;
		
		perse_property_t* p = prop(PERSE_NAME_ON_RESIZE, main_window_widg);
		if (!p) {
			log("ERROR WIN32:: main window has no ON_RESIZE\n");
		} else if (p->type != PERSE_TYPE_CALLBACK) {
			log("ERROR WIN32:: main window ON_RESIZE wrong type\n");
		} else {
			p->callback(main_window_widg, NULL);
		}
		
	} break;
	
	case WM_DRAWITEM: {
		LPDRAWITEMSTRUCT draw = (LPDRAWITEMSTRUCT)lParam;
		perse_widget_t* widget = LookupWidget(draw->CtlID);
		
		if (widget->type != PERSE_WIDGET_ARROW_BUTTON) break;
		
		if (draw->CtlType != ODT_BUTTON) break;
		
		perse_property_t* p = NULL;
		int style = 0;
		if (p = prop(PERSE_NAME_DIRECTION_STYLE, widget)) {
			if (p->type != PERSE_TYPE_INTEGER) {
				log("ERROR WIN32:: ARROW_BUTTON property DIRECTION_STYLE not integer\n");
			} else {
				style = p->integer;
				p->changed = 0;
			}
		}
		
		int style_flags = 0;
		switch (style) {
			case PERSE_ENUM_STYLE_UP:		style_flags = DFCS_SCROLLUP;	break;
			case PERSE_ENUM_STYLE_DOWN:		style_flags = DFCS_SCROLLDOWN;	break;
			case PERSE_ENUM_STYLE_LEFT:		style_flags = DFCS_SCROLLLEFT;	break;
			case PERSE_ENUM_STYLE_RIGHT:	style_flags = DFCS_SCROLLRIGHT;	break;
			default: return FALSE;
		}
		
		if (draw->itemState & ODS_SELECTED)	style_flags |= DFCS_PUSHED;
		if (draw->itemState & ODS_DISABLED)	style_flags |= DFCS_INACTIVE;
		if (draw->itemState & ODS_FOCUS)	style_flags |= DFCS_HOT;
		
		FillRect(draw->hDC, &draw->rcItem, (HBRUSH)(COLOR_BTNFACE + 1));
		DrawFrameControl(draw->hDC, &draw->rcItem, DFC_SCROLL, style_flags);
		
		if (draw->itemState & ODS_FOCUS) {
			InflateRect(&draw->rcItem, -2, -2);
			DrawFocusRect(draw->hDC, &draw->rcItem);
		}

		return TRUE;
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

LRESULT CALLBACK textbox_subclass_handler(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam, UINT_PTR uIdSubclass, DWORD_PTR dwRefData) {
    perse_widget_t* widget = LookupWidget(GetDlgCtrlID(hwnd));
	
	switch (msg) {
        case WM_KEYDOWN:
            if (wParam == VK_RETURN) {
				perse_property_t* p = prop(PERSE_NAME_ON_SUBMIT, widget);
				if (p && p->type != PERSE_TYPE_CALLBACK) {
					log("ERROR WIN32:: textbox_subclass_handler textbox on submit wrong type\n");
				} else if (p) {
					p->callback(widget, NULL);
				}
				
                return 0;
            }
            break;
            
        case WM_CHAR:
            if (wParam == VK_RETURN) {
                return 0;
            }
            break;
			
		case WM_NCDESTROY:
            RemoveWindowSubclass(hwnd, textbox_subclass_handler, uIdSubclass);
            break;
    }
    
	return DefSubclassProc(hwnd, msg, wParam, lParam);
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
			if (p = prop(PERSE_NAME_TITLE, widget)) {
				if (p->type != PERSE_TYPE_STRING) {
					log("ERROR WIN32:: WIDGET_WINDOW property TITLE not string\n");
				} else {
					title = p->string;
					p->changed = 0;
				}
			}
			
			
			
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
		case PERSE_WIDGET_MENU_BAR: {
			
			if (widget->parent->type != PERSE_WIDGET_WINDOW) {
				log("ERROR WIN32:: MENU_BAR not attach to window?\n");
			}
			
			
			
			widget->system = CreateMenu();
			SetMenu(widget->parent->system, widget->system);
			DrawMenuBar(widget->parent->system);
			
		} break;
		case PERSE_WIDGET_STATUS_BAR: {
			perse_widget_t* w = window(widget);
			
			HWND hwnd = CreateWindow( 
				STATUSCLASSNAME,
				NULL,
				WS_CHILD | WS_VISIBLE | SBARS_SIZEGRIP,
				widget->actual_pos.x, widget->actual_pos.y,
				widget->current_size.w, widget->current_size.h,
				w->system,
				(HMENU)(long long)AllocateIndex(widget),
				(HINSTANCE)GetWindowLongPtr(w->system, GWLP_HINSTANCE), 
				NULL
			);
			
			if (hwnd == NULL) {
				log("ERROR WIN32:: STATUS_BAR CreateWindow failed\n");
				return;
			}

			//HFONT font = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
			//SendMessage(hwnd, WM_SETFONT, (WPARAM)font, TRUE);
			
			
			
			widget->system = hwnd;
			
		} break;
		
		
		case PERSE_WIDGET_ITEM: {
			if (!widget->parent) log("ERROR WIN32:: ITEM has no parent\n");
			
			// !! insertion bug? debug!
			/*for (perse_widget_t* c = widget->parent->child; c; c = c->next){
				perse_property_t* p = prop(PERSE_NAME_TITLE, c);
				log("child: %s\n", p->string);
			}*/
			
			perse_widget_t* parent = ancestor_of_type(widget, PERSE_WIDGET_MENU_BAR);
			if (parent) {
				perse_property_t* p = NULL;
				
				const char* title = "list item";
				if (p = prop(PERSE_NAME_TITLE, widget)) {
					if (p->type != PERSE_TYPE_STRING) {
						log("ERROR WIN32:: WIDGET_ITEM property TITLE not string\n");
					} else {
						title = p->string;
						p->changed = 0;
					}
				}
				
				if (widget->parent->type == PERSE_WIDGET_MENU_BAR) {
					widget->system = CreateMenu();
					AppendMenu(widget->parent->system, MF_POPUP, (UINT_PTR)widget->system, title);
				} else {
					widget->system = (void*)(long long)1; // just any non-zero value
					AppendMenu(widget->parent->system, MF_STRING, AllocateIndex(widget), title);
				}

				perse_widget_t* w = window(widget);
				DrawMenuBar(w->system);
				
				break;
			}
			
			
			switch (widget->parent->type) {
			case PERSE_WIDGET_LIST_BOX: {
				perse_property_t* p = NULL;
				
				const char* title = "list item";
				if (p = prop(PERSE_NAME_TITLE, widget)) {
					if (p->type != PERSE_TYPE_STRING) {
						log("ERROR WIN32:: WIDGET_ITEM property TITLE not string\n");
					} else {
						title = p->string;
						p->changed = 0;
					}
				}
				
				void* listbox = widget->parent->system;
				int index = index_in_parent(widget);
				
				int insert = SendMessage(listbox, LB_INSERTSTRING, (WPARAM)index, (LPARAM)title);
				SendMessage(listbox, LB_SETITEMDATA, insert, (LPARAM)widget);
				
				// system needs to be set to non-null
				widget->system = (void*)(long long)index + 1;
			} break;
			
			case PERSE_WIDGET_COMBO_BOX: {
				perse_property_t* p = NULL;
				
				const char* text = "combo box item";
				if (p = prop(PERSE_NAME_TEXT, widget)) {
					if (p->type != PERSE_TYPE_STRING) {
						log("ERROR WIN32:: WIDGET_ITEM property TEXT not string\n");
					} else {
						text = p->string;
						p->changed = 0;
					}
				}
				
				const char* parent_text = NULL;
				if (p = prop(PERSE_NAME_TEXT, widget->parent)) {
					if (p->type != PERSE_TYPE_STRING) {
						log("ERROR WIN32:: WIDGET_ITEM parent property TEXT not string\n");
					} else {
						parent_text = p->string;
					}
				}
				
				log("inserting tha item!! it's: %s\n", text);
				
				void* combobox = widget->parent->system;
				int index = index_in_parent(widget);
				
				int insert = SendMessage(combobox, CB_INSERTSTRING, (WPARAM)index, (LPARAM)text);
				SendMessage(combobox, CB_SETITEMDATA, insert, (LPARAM)widget);
				
				if (parent_text && strcmp(parent_text, text) == 0) {
					SendMessage(combobox, CB_SETCURSEL, index, 0);
				}
				
				// system needs to be set to non-null
				widget->system = (void*)(long long)index + 1;
			} break;

			case PERSE_WIDGET_STATUS_BAR: {
				perse_property_t* p = NULL;

				int sizes[16];
				int parts = 0;
				int total = 0;
				perse_widget_t* status = widget->parent->child;
				while (status) {
					// we're assuming that min size == max size (set like
					// absolute width in the frontend)
					sizes[parts] = total + status->constraint_size.min.w;
					
					total += status->constraint_size.min.w;
					
					// handle the case for stretching to rest of the window
					if (status->constraint_size.min.w < 0) {
						sizes[parts] = -1;
					}
					
					status = status->next;
					parts++;
				}
				
				SendMessage(widget->parent->system, SB_SETPARTS, parts, (LPARAM)sizes);
				
				status = widget->parent->child;
				for (int i = 0; status; i++, status = status->next) {
					const char* title = "status item";
					if (p = prop(PERSE_NAME_TITLE, status)) {
						if (p->type != PERSE_TYPE_STRING) {
							log("ERROR WIN32:: WIDGET_ITEM property TITLE not string\n");
						} else {
							title = p->string;
							p->changed = 0;
						}
					}

					SendMessage(widget->parent->system, SB_SETTEXT, i, (LPARAM)title);
				}

				// system needs to be set to non-null
				widget->system = (void*)(long long)1;
			} break;
			default:
				log("ERROR WIN32:: ITEM parent unsupported type '%i'\n",
					widget->parent->type);
			}
		} break;
		
		case PERSE_WIDGET_TAB_GROUP : {			
			int position_x = widget->actual_pos.x;
			int position_y = widget->actual_pos.y;
			perse_widget_t* w = parent_offset(widget, &position_x, &position_y);
			
			HWND hwnd = CreateWindow( 
				WC_TABCONTROL,
				NULL,
				WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS,
				position_x, position_y,
				widget->current_size.w, widget->current_size.h,
				w->system,
				(HMENU)(long long)AllocateIndex(widget),
				(HINSTANCE)GetWindowLongPtr(w->system, GWLP_HINSTANCE), 
				NULL
			);
			
			if (hwnd == NULL) {
				log("ERROR WIN32:: TAB_GROUP CreateWindow failed\n");
				return;
			}

			HFONT font = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
			SendMessage(hwnd, WM_SETFONT, (WPARAM)font, TRUE);
			
			// sets selected tab to default (hardcoded to zero)
			TabCtrl_SetCurSel(hwnd, 0);
			PostMessage(w->system, WM_NOTIFY, (long long)widget->data, 
				(LPARAM)&(NMHDR){.hwndFrom = hwnd, .idFrom = (long long)widget->data, .code = TCN_SELCHANGE});
			
			widget->system = hwnd;
		} break;
		
		case PERSE_WIDGET_TAB_PANEL: {
			perse_property_t* p = NULL;
			const char* title = "libperse tab";
			if (p = prop(PERSE_NAME_TEXT, widget)) {
				if (p->type != PERSE_TYPE_STRING) {
					log("ERROR WIN32:: TAB_PANEL property TEXT not string\n");
				} else {
					title = p->string;
					p->changed = 0;
				}
			}
			
			
			// TODO: do a check for parent type

			TCITEM tie;
            tie.mask = TCIF_TEXT;
            
            tie.pszText = (char*)title; // this should be read only???
            TabCtrl_InsertItem(widget->parent->system, index_in_parent(widget), &tie);
			
			widget->system = (void*)(long long)1; // dummy value
		} break;
		
		case PERSE_WIDGET_PANEL: {
			perse_property_t* p = NULL;
			int style_flags = 0;
			if (p = prop(PERSE_NAME_BORDER_STYLE, widget)) {
				if (p->type != PERSE_TYPE_INTEGER) {
					log("ERROR WIN32:: PANEL property BORDER_STYLE not integer\n");
				} else {
					switch (p->integer) {
						case PERSE_ENUM_STYLE_NONE:		style_flags = 0;				break;
						case PERSE_ENUM_STYLE_ETCHED:	style_flags = SS_ETCHEDFRAME;	break;
						case PERSE_ENUM_STYLE_SUNKEN:	style_flags = SS_SUNKEN;		break;
						default:
							log("ERROR WIN32:: PANEL property BORDER_STYLE invalid value '%i'\n", p->integer);
					}
					p->changed = 0;
				}
			}
			
			int position_x = widget->actual_pos.x;
			int position_y = widget->actual_pos.y;
			perse_widget_t* w = parent_offset(widget, &position_x, &position_y);
			
			HWND hwnd = CreateWindow(
				"STATIC",
				"",
				WS_CHILD | WS_VISIBLE | style_flags,
				position_x, position_y,
				widget->current_size.w, widget->current_size.h,
				w->system,
				(HMENU)(long long)AllocateIndex(widget),
				(HINSTANCE)GetWindowLongPtr(w->system, GWLP_HINSTANCE), 
				NULL
			);
			
			if (hwnd == NULL) {
				log("ERROR WIN32:: PANEL CreateWindow failed\n");
				return;
			}
			
			widget->system = hwnd;
		} break;
		
		case PERSE_WIDGET_GROUP_PANEL: {
			perse_property_t* p = NULL;
			const char* text = "libperse group panel";
			if (p = prop(PERSE_NAME_TEXT, widget)) {
				if (p->type != PERSE_TYPE_STRING) {
					log("ERROR WIN32:: GROUP_PANEL property TEXT not string\n");
				} else {
					text = p->string;
					p->changed = 0;
				}
			}
			
			int position_x = widget->actual_pos.x;
			int position_y = widget->actual_pos.y;
			perse_widget_t* w = parent_offset(widget, &position_x, &position_y);
			
			HWND hwnd = CreateWindow( 
				"BUTTON",
				text,
				WS_VISIBLE | WS_CHILD | BS_GROUPBOX,
				position_x, position_y,
				widget->current_size.w, widget->current_size.h,
				w->system,
				(HMENU)(long long)AllocateIndex(widget),
				(HINSTANCE)GetWindowLongPtr(w->system, GWLP_HINSTANCE), 
				NULL
			);
			
			if (hwnd == NULL) {
				log("ERROR WIN32:: GROUP_PANEL CreateWindow failed\n");
				return;
			}

			HFONT font = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
			SendMessage(hwnd, WM_SETFONT, (WPARAM)font, TRUE);
			
			widget->system = hwnd;
		} break;
		case PERSE_WIDGET_SCROLL_PANEL: {
			static int registered_class = 0;
			
			// set up window class
			static WNDCLASS wc = {};
			
			if (!registered_class) {
				wc.lpfnWndProc   = perse_ScrollPanelProc;
				wc.hInstance     = GetModuleHandle(NULL);
				wc.hCursor = LoadCursor(NULL, IDC_ARROW);
				wc.hbrBackground = (HBRUSH)(COLOR_3DFACE + 1);
				wc.lpszClassName = "libperse Scroll Panel Class";

				RegisterClass(&wc);
				
				registered_class = 1;
			}
			
			perse_widget_t* container = widget->child;
			if (container) {
				if (container->next) {
					log("ERROR WIN32:: SCROLL_PANEL multiple inner containers\n");
				}
			} else {
				log("ERROR WIN32:: SCROLL_PANEL has no inner container\n");
				container = widget;
			}
			
			scroll_panel_data_t* state = malloc(sizeof(scroll_panel_data_t));
			state->width = container->current_size.w;
			state->height = container->current_size.h;
			state->scroll_x = 0;
			state->scroll_y = 0;
			state->horizontal = container->current_size.w > widget->current_size.w;
			state->vertical = container->current_size.h > widget->current_size.h;
			state->index = AllocateIndex(widget);
			
			int position_x = widget->actual_pos.x;
			int position_y = widget->actual_pos.y;
			perse_widget_t* w = parent_offset(widget, &position_x, &position_y);
			
			int scroll_flags = 0;
			if (state->horizontal) scroll_flags |= WS_HSCROLL;
			if (state->vertical) scroll_flags |= WS_VSCROLL;
			
			HWND hwnd = CreateWindowEx(
				WS_EX_CONTROLPARENT | WS_EX_CLIENTEDGE,
				"libperse Scroll Panel Class",
				NULL,
				WS_CHILD | WS_VISIBLE | scroll_flags | WS_CLIPCHILDREN,
				position_x, position_y,
				widget->current_size.w, widget->current_size.h,
				w->system,
				(HMENU)(long long)state->index,
				(HINSTANCE)GetWindowLongPtr(w->system, GWLP_HINSTANCE), 
				widget
			);
			
			if (hwnd == NULL) {
				log("ERROR WIN32:: SCROLL_PANEL CreateWindowEx failed\n");
				return;
			}
			
			widget->system = hwnd;
			widget->data = state;
			
			update_scrollbar(widget);
		} break;
		
		case PERSE_WIDGET_ARROW_BUTTON: {
			int position_x = widget->actual_pos.x;
			int position_y = widget->actual_pos.y;
			perse_widget_t* w = parent_offset(widget, &position_x, &position_y);
			
			HWND hwnd = CreateWindow( 
				"BUTTON",
				"",
				WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_OWNERDRAW,
				position_x, position_y,
				widget->current_size.w, widget->current_size.h,
				w->system,
				(HMENU)(long long)AllocateIndex(widget),
				(HINSTANCE)GetWindowLongPtr(w->system, GWLP_HINSTANCE), 
				NULL
			);
			
			if (hwnd == NULL) {
				log("ERROR WIN32:: ARROW_BUTTON CreateWindow failed\n");
				return;
			}

			HFONT font = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
			SendMessage(hwnd, WM_SETFONT, (WPARAM)font, TRUE);
			
			widget->system = hwnd;
		} break;
		case PERSE_WIDGET_TEXT_BUTTON: {
			perse_property_t* p = NULL;
			const char* title = "libperse button";
			if (p = prop(PERSE_NAME_TEXT, widget)) {
				if (p->type != PERSE_TYPE_STRING) {
					log("ERROR WIN32:: TEXT_BUTTON property TEXT not string\n");
				} else {
					title = p->string;
					p->changed = 0;
				}
			}
			
			int position_x = widget->actual_pos.x;
			int position_y = widget->actual_pos.y;
			perse_widget_t* w = parent_offset(widget, &position_x, &position_y);
			
			HWND hwnd = CreateWindow( 
				"BUTTON",
				title,
				WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
				position_x, position_y,
				widget->current_size.w, widget->current_size.h,
				w->system,
				(HMENU)(long long)AllocateIndex(widget),
				(HINSTANCE)GetWindowLongPtr(w->system, GWLP_HINSTANCE), 
				NULL
			);
			
			if (hwnd == NULL) {
				log("ERROR WIN32:: TEXT_BUTTON CreateWindow failed\n");
				return;
			}

			HFONT font = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
			SendMessage(hwnd, WM_SETFONT, (WPARAM)font, TRUE);
			
			widget->system = hwnd;
		} break;
		case PERSE_WIDGET_IMAGE_BUTTON: {
			// TODO: implement
			
			/*
			
			*/
			
		} break;
		
		case PERSE_WIDGET_CHECK_BOX: {
			perse_property_t* p = NULL;
			const char* text = "libperse checkbox";
			if (p = prop(PERSE_NAME_TEXT, widget)) {
				if (p->type != PERSE_TYPE_STRING) {
					log("ERROR WIN32:: TEXT_BUTTON property TEXT not string\n");
				} else {
					text = p->string;
					p->changed = 0;
				}
			}
			
			int selected = 0;
			if (p = prop(PERSE_NAME_SELECTED, widget)) {
				if (p->type != PERSE_TYPE_BOOLEAN) {
					log("ERROR WIN32:: TEXT_BUTTON property SELECTED not boolean\n");
				} else {
					selected = p->boolean;
					p->changed = 0;
				}
			}
			
			int position_x = widget->actual_pos.x;
			int position_y = widget->actual_pos.y;
			perse_widget_t* w = parent_offset(widget, &position_x, &position_y);
			
			HWND hwnd = CreateWindow( 
				"BUTTON",
				text,
				WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_AUTOCHECKBOX,
				position_x, position_y,
				widget->current_size.w, widget->current_size.h,
				w->system,
				(HMENU)(long long)AllocateIndex(widget),
				(HINSTANCE)GetWindowLongPtr(w->system, GWLP_HINSTANCE), 
				NULL
			);
			
			if (hwnd == NULL) {
				log("ERROR WIN32:: CHECK_BOX CreateWindow failed\n");
				return;
			}

			HFONT font = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
			SendMessage(hwnd, WM_SETFONT, (WPARAM)font, TRUE);
			
			if (selected) {
				SendMessage(hwnd, BM_SETCHECK, BST_CHECKED, 0);
			} else {
				SendMessage(hwnd, BM_SETCHECK, BST_UNCHECKED, 0);
			}
			
			widget->system = hwnd;
		} break;
		
		case PERSE_WIDGET_RADIO_BUTTON: {
			perse_property_t* p = NULL;
			const char* text = "libperse radio button";
			if (p = prop(PERSE_NAME_TEXT, widget)) {
				if (p->type != PERSE_TYPE_STRING) {
					log("ERROR WIN32:: TEXT_BUTTON property TEXT not string\n");
				} else {
					text = p->string;
					p->changed = 0;
				}
			}
			
			int selected = 0;
			if (p = prop(PERSE_NAME_SELECTED, widget)) {
				if (p->type != PERSE_TYPE_BOOLEAN) {
					log("ERROR WIN32:: TEXT_BUTTON property SELECTED not boolean\n");
				} else {
					selected = p->boolean;
					p->changed = 0;
				}
			}
			
			int position_x = widget->actual_pos.x;
			int position_y = widget->actual_pos.y;
			perse_widget_t* w = parent_offset(widget, &position_x, &position_y);
			
			HWND hwnd = CreateWindow( 
				"BUTTON",
				text,
				WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_AUTORADIOBUTTON,
				position_x, position_y,
				widget->current_size.w, widget->current_size.h,
				w->system,
				(HMENU)(long long)AllocateIndex(widget),
				(HINSTANCE)GetWindowLongPtr(w->system, GWLP_HINSTANCE), 
				NULL
			);
			
			if (hwnd == NULL) {
				log("ERROR WIN32:: RADIO_BUTTON CreateWindow failed\n");
				return;
			}

			HFONT font = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
			SendMessage(hwnd, WM_SETFONT, (WPARAM)font, TRUE);
			
			if (selected) {
				SendMessage(hwnd, BM_SETCHECK, BST_CHECKED, 0);
			} else {
				SendMessage(hwnd, BM_SETCHECK, BST_UNCHECKED, 0);
			}
			
			widget->system = hwnd;
		} break;
		
		case PERSE_WIDGET_COMBO_BOX: {
			int position_x = widget->actual_pos.x;
			int position_y = widget->actual_pos.y;
			perse_widget_t* w = parent_offset(widget, &position_x, &position_y);
			
			perse_property_t* p = NULL;
			int editable = 0;
			if (p = prop(PERSE_NAME_ALLOW_EDIT, widget)) {
				if (p->type != PERSE_TYPE_BOOLEAN) {
					log("ERROR WIN32:: COMBO_BOX property ALLOW_EDIT not boolean\n");
				} else {
					editable = p->boolean;
					p->changed = 0;
				}
			}
			
			const char* text = "libperse combo box";
			if (p = prop(PERSE_NAME_TEXT, widget)) {
				if (p->type != PERSE_TYPE_STRING) {
					log("ERROR WIN32:: COMBO_BOX property TEXT not string\n");
				} else {
					text = p->string;
					p->changed = 0;
				}
			}
			
			// the widget height includes the size of the dropdown menu, so
			// we'll increase it just in case the user has incorrectly assumed
			// that the height is of the widget itself
			int height = widget->current_size.h;
			if (height < 48) height += 48;
			
			HWND hwnd = CreateWindow(
				WC_COMBOBOX,
				"",
				(editable ? CBS_DROPDOWN : CBS_DROPDOWNLIST) | CBS_HASSTRINGS | WS_CHILD | WS_OVERLAPPED | WS_VISIBLE,
				position_x, position_y,
				widget->current_size.w, height,
				w->system,
				(HMENU)(long long)AllocateIndex(widget),
				(HINSTANCE)GetWindowLongPtr(w->system, GWLP_HINSTANCE), 
				NULL
			);
			
			if (hwnd == NULL) {
				log("ERROR WIN32:: COMBO_BOX CreateWindow failed\n");
				return;
			}
			
			if (editable) {
				SetWindowText(hwnd, text);
			}
			
			widget->system = hwnd;
			
			HFONT font = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
			SendMessage(hwnd, WM_SETFONT, (WPARAM)font, TRUE);
			
		} break;
		case PERSE_WIDGET_LIST_BOX: {			
			int position_x = widget->actual_pos.x;
			int position_y = widget->actual_pos.y;
			perse_widget_t* w = parent_offset(widget, &position_x, &position_y);
			
			HWND hwnd = CreateWindowEx(
				WS_EX_CLIENTEDGE,
				"LISTBOX",
				"",
				WS_CHILD | WS_VISIBLE | WS_VSCROLL | LBS_NOTIFY,
				position_x, position_y,
				widget->current_size.w, widget->current_size.h,
				w->system,
				(HMENU)(long long)AllocateIndex(widget),
				(HINSTANCE)GetWindowLongPtr(w->system, GWLP_HINSTANCE), 
				NULL
			);
			
			if (hwnd == NULL) {
				log("ERROR WIN32:: LIST_BOX CreateWindow failed\n");
				return;
			}

			widget->system = hwnd;
			
			HFONT font = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
			SendMessage(hwnd, WM_SETFONT, (WPARAM)font, TRUE);
			
		} break;
		
		case PERSE_WIDGET_TEXT_AREA:
		case PERSE_WIDGET_TEXT_BOX: {
			
			log ("creating text box\n");
			
			perse_property_t* p = NULL;
			const char* text = "libperse textbox";
			if (p = prop(PERSE_NAME_TEXT, widget)) {
				if (p->type != PERSE_TYPE_STRING) {
					log("ERROR WIN32:: TEXT_BOX property TEXT not string\n");
				} else {
					text = p->string;
					p->changed = 0;
				}
			}
			
			int position_x = widget->actual_pos.x;
			int position_y = widget->actual_pos.y;
			perse_widget_t* w = parent_offset(widget, &position_x, &position_y);
			
			int field_flags = 0;
			
			if (widget->type == PERSE_WIDGET_TEXT_BOX) {
				field_flags = ES_AUTOHSCROLL;
			} else {
				field_flags = ES_MULTILINE | ES_AUTOVSCROLL | WS_VSCROLL | ES_WANTRETURN;
			}
			
			HWND hwnd = CreateWindowEx( 
				WS_EX_CLIENTEDGE,
				"EDIT",
				text,
				WS_CHILD | WS_VISIBLE | WS_BORDER | field_flags,
				position_x, position_y,
				widget->current_size.w, widget->current_size.h,
				w->system,
				(HMENU)(long long)AllocateIndex(widget),
				(HINSTANCE)GetWindowLongPtr(w->system, GWLP_HINSTANCE), 
				NULL
			);
			
			if (hwnd == NULL) {
				log("ERROR WIN32:: TEXT_BOX CreateWindow failed\n");
				return;
			}

			if (widget->type == PERSE_WIDGET_TEXT_BOX) {
				SetWindowSubclass(hwnd, textbox_subclass_handler, 0, 0);
			}
			
			HFONT font = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
			SendMessage(hwnd, WM_SETFONT, (WPARAM)font, TRUE);
			
			widget->system = hwnd;
			
			log ("finished text box\n");
			
		} break;
		
		case PERSE_WIDGET_LABEL: {
			perse_property_t* p = NULL;
			const char* title = "libperse label";
			if (p = prop(PERSE_NAME_TEXT, widget)) {
				if (p->type != PERSE_TYPE_STRING) {
					log("ERROR WIN32:: LABEL property TITLE not string\n");
				} else {
					title = p->string;
					p->changed = 0;
				}
			}
			
			int position_x = widget->actual_pos.x;
			int position_y = widget->actual_pos.y;
			perse_widget_t* w = parent_offset(widget, &position_x, &position_y);
			
			HWND hwnd = CreateWindow( 
				"STATIC",
				title,
				WS_CHILD | WS_VISIBLE,
				position_x, position_y,
				widget->current_size.w, widget->current_size.h,
				w->system,
				(HMENU)(long long)AllocateIndex(widget),
				(HINSTANCE)GetWindowLongPtr(w->system, GWLP_HINSTANCE), 
				NULL
			);
			
			if (hwnd == NULL) {
				log("ERROR WIN32:: LABEL CreateWindow failed\n");
				return;
			}

			HFONT font = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
			SendMessage(hwnd, WM_SETFONT, (WPARAM)font, TRUE);
			
			widget->system = hwnd;
		} break;
		
		case PERSE_WIDGET_DATE_PICKER: {
			// TODO: implement
			
			/*
			
			*/
			
		} break;
		case PERSE_WIDGET_IP_ADDRESS_PICKER: {
			// TODO: implement
			
			/*
			
			*/
			
		} break;
		
		case PERSE_WIDGET_IMAGE: {
			// TODO: implement
			
			/*
			
			*/
			
		} break;
		case PERSE_WIDGET_CANVAS: {
			// TODO: implement
			
			/*
			
			*/
			
		} break;
		
		case PERSE_WIDGET_PROGRESS_BAR: {
			perse_property_t* p = NULL;
			int range = 0;
			int progress = 0;
			if (p = prop(PERSE_NAME_RANGE, widget)) {
				if (p->type != PERSE_TYPE_INTEGER) {
					log("ERROR WIN32:: PROGRESS_BAR property RANGE not integer\n");
				} else {
					range = p->integer;
					p->changed = 0;
				}
			}
			if (p = prop(PERSE_NAME_PROGRESS, widget)) {
				if (p->type != PERSE_TYPE_INTEGER) {
					log("ERROR WIN32:: PROGRESS_BAR property PROGRESS not integer\n");
				} else {
					progress = p->integer;
					p->changed = 0;
				}
			}
			
			int position_x = widget->actual_pos.x;
			int position_y = widget->actual_pos.y;
			perse_widget_t* w = parent_offset(widget, &position_x, &position_y);
			
			HWND hwnd = CreateWindowEx(
				0,
				PROGRESS_CLASS,
				NULL,
				WS_CHILD | WS_VISIBLE | PBS_SMOOTH,
				position_x, position_y,
				widget->current_size.w, widget->current_size.h,
				w->system,
				(HMENU)(long long)AllocateIndex(widget),
				(HINSTANCE)GetWindowLongPtr(w->system, GWLP_HINSTANCE), 
				NULL
			);
			
			if (hwnd == NULL) {
				log("ERROR WIN32:: PROGRESS_BAR CreateWindow failed\n");
				return;
			}

			log("setting poggers %i to %i!!\n", range, progress);
			SendMessage(hwnd, PBM_SETRANGE32, 0, range);
			SendMessage(hwnd, PBM_SETPOS, progress, 0);

			widget->system = hwnd;
		} break;
		case PERSE_WIDGET_PROPERTY_LIST: {
			// TODO: implement
			
			/*
			
			*/
			
		} break;
		
		case PERSE_WIDGET_TREE_VIEW: {
			// TODO: implement
			
			/*
			
			*/
			
		} break;
		
		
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
				
		case PERSE_WIDGET_ITEM: {
			if (!widget->parent) log("ERROR WIN32:: ITEM has no parent when destroy\n");
			
			switch (widget->parent->type) {
			case PERSE_WIDGET_LIST_BOX: {
				void* listbox = widget->parent->system;
					
				int count = (int)SendMessage(listbox, LB_GETCOUNT, 0, 0);
				if (count == LB_ERR) log("ERROR WIN32:: LB_GETCOUNT return LB_ERR\n");
				
				int index = -1;
				for (int i = 0; i < count; i++) {
					LPARAM data = SendMessage(listbox, LB_GETITEMDATA, i, 0);
					if (data == (LPARAM)widget) {
						SendMessage(listbox, LB_DELETESTRING, i, 0);
						break;
					}
				}
				
				widget->system = NULL;
			} break;
			
			case PERSE_WIDGET_COMBO_BOX: {
				void* listbox = widget->parent->system;
					
				int count = (int)SendMessage(listbox, CB_GETCOUNT, 0, 0);
				if (count == CB_ERR) log("ERROR WIN32:: CB_GETCOUNT return CB_ERR\n");
				
				int index = -1;
				for (int i = 0; i < count; i++) {
					LPARAM data = SendMessage(listbox, CB_GETITEMDATA, i, 0);
					if (data == (LPARAM)widget) {
						SendMessage(listbox, CB_DELETESTRING, i, 0);
						break;
					}
				}
				
				widget->system = NULL;
			} break;
			default:
				log("ERROR WIN32:: item parent unsupported type '%i'\n",
					widget->parent->type);
			}
		} break;
		
		case PERSE_WIDGET_TAB_PANEL:
			// doesn't have a win32 control attached
			break;
			
		case PERSE_WIDGET_SCROLL_PANEL:
			FreeIndex(((scroll_panel_data_t*)widget->data)->index);
			free(widget->data);
			
			DestroyWindow(widget->system);
			
			widget->system = NULL;
			widget->data = NULL;
			
			break;
		
		case PERSE_WIDGET_WINDOW:
			if (!widget->system) log("ERROR WIN32:: widg t %i no system??\n", widget->type);
			if (!widget->data) log("ERROR WIN32:: widg t %i no data??\n", widget->type);
			
			DestroyWindow(widget->system);
			
			widget->system = NULL;
			widget->data = NULL;
			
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
		
		case PERSE_WIDGET_WINDOW:
			// TODO: implement
		case PERSE_WIDGET_MENU_BAR:
		case PERSE_WIDGET_STATUS_BAR:
		
		case PERSE_WIDGET_TAB_PANEL: switch (p->name) {
			case PERSE_NAME_TITLE: {
				
				
				const char* title = "perse tab";
				if (p->type != PERSE_TYPE_STRING) {
					log("ERROR WIN32:: TAB_PANEL property TEXT not string\n");
				} else {
					title = p->string;
					p->changed = 0;
				}
				
				// TODO: assert that parent is group && inited
				perse_widget_t* parent = widget->parent;
				
				TCITEM tie;
				tie.mask = TCIF_TEXT;
				tie.pszText = (char*)title;
				TabCtrl_SetItem(parent->system, index_in_parent(widget), &tie);
				
			} break;
		} break;
		
		
		case PERSE_WIDGET_ITEM: {
			if (!widget->parent) log("ERROR WIN32:: item has no parent\n");
			
			switch (widget->parent->type) {
			case PERSE_WIDGET_LIST_BOX: switch (p->name) {
				case PERSE_NAME_TITLE: {
					perse_property_t* p = NULL;
				
					const char* title = "list item";
					if (p = prop(PERSE_NAME_TITLE, widget)) {
						if (p->type != PERSE_TYPE_STRING) {
							log("ERROR WIN32:: ITEM property TITLE not string\n");
						} else {
							title = p->string;
							p->changed = 0;
						}
					}
					
					

					void* listbox = widget->parent->system;
					
					int count = (int)SendMessage(listbox, LB_GETCOUNT, 0, 0);
					if (count == LB_ERR) log("ERROR WIN32:: LB_GETCOUNT return LB_ERR\n");
					
					int index = -1;
					for (int i = 0; i < count; i++) {
						LPARAM data = SendMessage(listbox, LB_GETITEMDATA, i, 0);
						if (data == (LPARAM)widget) {
							index = i;
							break;
						}
					}
					
					if (index == -1) log("ERROR WIN32:: listbox item title update not found\n");
					
				
				
				
					char otitle[256];
					SendMessage(listbox, LB_GETTEXT, (WPARAM)index, (LPARAM)otitle);
				
					
					// win32 API doesn't allow changing the text of a listbox
					// item, so we have to re-create it
					LRESULT selected = SendMessage(listbox, LB_GETSEL, (WPARAM)index, 0);

					SendMessage(listbox, LB_DELETESTRING, (WPARAM)index, 0);
					index = SendMessage(listbox,
										LB_INSERTSTRING,
										(WPARAM)index,
										(LPARAM)title);
					SendMessage(listbox, LB_SETITEMDATA, index, (LPARAM)widget);
					
					if (selected > 0) {
						SendMessage(listbox, LB_SETSEL, TRUE, index);
					}
					
					// system needs to be set to non-null
					widget->system = (void*)(long long)index + 1;
				} break;
				
				default:
				
					break;
			}
			case PERSE_WIDGET_COMBO_BOX: switch (p->name) {
				case PERSE_NAME_TEXT: {
					perse_property_t* p = NULL;
				
					const char* text = "combo box item";
					if (p = prop(PERSE_NAME_TEXT, widget)) {
						if (p->type != PERSE_TYPE_STRING) {
							log("ERROR WIN32:: ITEM property TEXT not string\n");
						} else {
							text = p->string;
							p->changed = 0;
						}
					}
					
					void* combobox = widget->parent->system;
					
					int count = (int)SendMessage(combobox, CB_GETCOUNT, 0, 0);
					if (count == CB_ERR) log("ERROR WIN32:: CB_GETCOUNT return CB_ERR\n");
					
					int index = -1;
					for (int i = 0; i < count; i++) {
						LPARAM data = SendMessage(combobox, CB_GETITEMDATA, i, 0);
						if (data == (LPARAM)widget) {
							index = i;
							break;
						}
					}
					
					if (index == -1) log("ERROR WIN32:: COMBO_BOX item TEXT update not found\n");
					
				
				
				
					//char otitle[256];
					//SendMessage(combobox, CB_GETTEXT, (WPARAM)index, (LPARAM)otitle);
				
					
					// win32 API doesn't allow changing the text of a combobox
					// item, so we have to re-create it
					//LRESULT selected = SendMessage(combobox, CB_GETSEL, (WPARAM)index, 0);

					SendMessage(combobox, CB_DELETESTRING, (WPARAM)index, 0);
					index = SendMessage(combobox,
										CB_INSERTSTRING,
										(WPARAM)index,
										(LPARAM)text);
					SendMessage(combobox, CB_SETITEMDATA, index, (LPARAM)widget);
					
					//if (selected > 0) {
					//	SendMessage(combobox, CB_SETSEL, TRUE, index);
					//}
					
					// system needs to be set to non-null
					widget->system = (void*)(long long)index + 1;
				} break;
				
				default:
				
					break;
			}
			break;
			default:
				log("ERROR WIN32:: item parent unsupported type '%i'\n",
					widget->parent->type);
			}
		
		} break;
		
		case PERSE_WIDGET_PANEL: {
			log("ERROR WIN32:: PANEL cannot change properties after creation!\n");
		} break;
		case PERSE_WIDGET_GROUP_PANEL:
			if (p->name == PERSE_NAME_TEXT && p->type == PERSE_TYPE_STRING) {
				SetWindowText(widget->system,  p->string);
			}
			break;
		case PERSE_WIDGET_SCROLL_PANEL:
			break;
		
		case PERSE_WIDGET_ARROW_BUTTON:
			if (p->name == PERSE_NAME_DIRECTION_STYLE) {
				InvalidateRect(widget->system, NULL, TRUE);
			}
			break;
		case PERSE_WIDGET_TEXT_BUTTON:
			if (p->name == PERSE_NAME_TEXT && p->type == PERSE_TYPE_STRING) {
				SetWindowText(widget->system,  p->string);
			}
			break;
		case PERSE_WIDGET_IMAGE_BUTTON:
			break;
		case PERSE_WIDGET_CHECK_BOX:
			if (p->name == PERSE_NAME_TEXT && p->type == PERSE_TYPE_STRING) {
				SetWindowText(widget->system,  p->string);
			}
			if (p->name == PERSE_NAME_SELECTED && p->type == PERSE_TYPE_BOOLEAN) {
				if (p->boolean) {
					SendMessage(widget->system, BM_SETCHECK, BST_CHECKED, 0);
				} else {
					SendMessage(widget->system, BM_SETCHECK, BST_UNCHECKED, 0);
				}
			}
			break;
		case PERSE_WIDGET_RADIO_BUTTON:
			if (p->name == PERSE_NAME_TEXT && p->type == PERSE_TYPE_STRING) {
				SetWindowText(widget->system,  p->string);
			}
			if (p->name == PERSE_NAME_SELECTED && p->type == PERSE_TYPE_BOOLEAN) {
				if (p->boolean) {
					SendMessage(widget->system, BM_SETCHECK, BST_CHECKED, 0);
				} else {
					SendMessage(widget->system, BM_SETCHECK, BST_UNCHECKED, 0);
				}
			}
			break;			
		case PERSE_WIDGET_COMBO_BOX: {
			if (p->name == PERSE_NAME_ALLOW_EDIT) {
				log("ERROR WIN32:: cannot allow change of editable to combobox after init\n");
			}
			if (p->name == PERSE_NAME_TEXT && p->type == PERSE_TYPE_STRING) {
				if (!SendMessage(widget->system, CB_SELECTSTRING, (WPARAM)-1, (LPARAM)p->string)) {
					SetWindowText(widget->system, p->string);
				}
			}
		} break;
		
		case PERSE_WIDGET_TEXT_AREA:
		case PERSE_WIDGET_TEXT_BOX: {
			if (p->name == PERSE_NAME_TEXT && p->type == PERSE_TYPE_STRING) {
				char prev_text[256];
				GetWindowText(widget->system, prev_text, sizeof(prev_text));
				
				// prevents event being generated if new text is the same as old
				if (strcmp(prev_text, p->string) != 0) {
					SetWindowText(widget->system, p->string);
				}
			}
		} break;
		
		case PERSE_WIDGET_LABEL:
			if (p->name == PERSE_NAME_TEXT && p->type == PERSE_TYPE_STRING) {
				SetWindowText(widget->system,  p->string);
			}
			break;
		
		case PERSE_WIDGET_DATE_PICKER:
		case PERSE_WIDGET_IP_ADDRESS_PICKER:
		
		case PERSE_WIDGET_IMAGE:
		case PERSE_WIDGET_CANVAS:
		
		case PERSE_WIDGET_PROGRESS_BAR: {
			if (p->name == PERSE_NAME_RANGE && p->type == PERSE_TYPE_INTEGER) {
				SendMessage(widget->system, PBM_SETRANGE32, 0, p->integer);
			}
			if (p->name == PERSE_NAME_PROGRESS && p->type == PERSE_TYPE_INTEGER) {
				SendMessage(widget->system, PBM_SETPOS, p->integer, 0);
			}
		} break;
		case PERSE_WIDGET_PROPERTY_LIST:
		
		case PERSE_WIDGET_TREE_VIEW:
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
		
		// I think that for these things in here in the win32 we could just have
		// like a single thing? and that single thing would just change for all.
		
		// because in windows all windows are windows
		
		case PERSE_WIDGET_WINDOW:
			log("-- setting window sizepos\n");
			break;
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
		case PERSE_WIDGET_IMAGE_BUTTON:
		case PERSE_WIDGET_COMBO_BOX:
		
		case PERSE_WIDGET_DATE_PICKER:
		case PERSE_WIDGET_IP_ADDRESS_PICKER:
		
		case PERSE_WIDGET_IMAGE:
		case PERSE_WIDGET_CANVAS:
		
		case PERSE_WIDGET_PROGRESS_BAR:
		case PERSE_WIDGET_PROPERTY_LIST:
		
		case PERSE_WIDGET_TREE_VIEW:
	}
}

// evil hack..
// TODO: fix
#include "../../library/property.c"
