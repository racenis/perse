#include "combobox.h"

#include "../utils.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commctrl.h>

void perse_ComboBoxCreate(perse_widget_t* widget) {
	int position_x = widget->actual_pos.x;
	int position_y = widget->actual_pos.y;
	perse_widget_t* w = parent_offset(widget, &position_x, &position_y);
	
	const char* text = "libperse combo box";
	perse_prop_str(text, TEXT, widget, COMBO_BOX)
	
	int editable = 0;
	perse_prop_bool(editable, ALLOW_EDIT, widget, COMBO_BOX)
	
	int enabled = 1;
	perse_prop_bool(enabled, ENABLED, widget, COMBO_BOX)
	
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
		perse_Log("ERROR WIN32:: COMBO_BOX CreateWindow failed\n");
		return;
	}
	
	if (editable) {
		SetWindowText(hwnd, text);
	}
	
	if (!enabled) {
		EnableWindow(hwnd, FALSE);
	}
	
	widget->system = hwnd;
	
	HFONT font = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
	SendMessage(hwnd, WM_SETFONT, (WPARAM)font, TRUE);
}

void perse_ComboBoxDestroy(perse_widget_t* widget) {
	perse_Log("ERROR WIN32:: perse_ComboBoxDestroy() not implemented!\n");
}

void perse_ComboBoxSetProperty(perse_widget_t* widget, perse_property_t* p) {
	if (p->name == PERSE_NAME_ALLOW_EDIT) {
		perse_Log("ERROR WIN32:: cannot allow change of editable to combobox after init\n");
	}
	if (p->name == PERSE_NAME_TEXT && p->type == PERSE_TYPE_STRING) {
		if (!SendMessage(widget->system, CB_SELECTSTRING, (WPARAM)-1, (LPARAM)p->string)) {
			SetWindowText(widget->system, p->string);
		}
	}
}

void perse_ComboBoxSetSizePos(perse_widget_t* widget) {
	perse_Log("ERROR WIN32:: perse_ComboBoxSetSizePos() not implemented!\n");
}

void perse_ComboBoxProcessCommand(perse_widget_t* widget, int wmEvent, long long wParam, long long lParam) {
	switch (wmEvent) {
		case CBN_SELCHANGE: {
			int index = SendMessage(widget->system, CB_GETCURSEL, 0, 0);
			
			perse_property_t* p = prop(PERSE_NAME_ON_CLICK, widget);
			if (p && p->type != PERSE_TYPE_CALLBACK) {
				perse_Log("ERROR WIN32:: perse_WindowProc combobox on click wrong type\n");
				break;
			} else if (p) {
				p->callback(widget, NULL);
			}
			
			if (index < 0) break;
			
			perse_widget_t* child = child_from_index(widget, index);
			
			p = prop(PERSE_NAME_ON_CLICK, child);
			if (p && p->type != PERSE_TYPE_CALLBACK) {
				perse_Log("ERROR WIN32:: perse_WindowProc combobox on click wrong type\n");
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
					perse_Log("ERROR WIN32:: perse_WindowProc COMBO_BOX ON_CHANGE wrong type\n");
				} else if (p) {
					p->callback(widget, text);
				}
				
				perse_DestroyProperty(text);
		} break;
	}
}

void perse_ComboBoxCreateItem(perse_widget_t* widget) {
	perse_property_t* p = NULL;

	const char* text = "combo box item";
	perse_prop_str(text, TEXT, widget, ITEM)

	const char* parent_text = NULL;
	perse_prop_str(parent_text, TEXT, widget->parent, ITEM)

	void* combobox = widget->parent->system;
	int index = index_in_parent(widget);

	int insert = SendMessage(combobox, CB_INSERTSTRING, (WPARAM)index, (LPARAM)text);
	SendMessage(combobox, CB_SETITEMDATA, insert, (LPARAM)widget);

	if (parent_text && strcmp(parent_text, text) == 0) {
		SendMessage(combobox, CB_SETCURSEL, index, 0);
	}

	// system needs to be set to non-null
	widget->system = (void*)(long long)index + 1;
}

void perse_ComboBoxDestroyItem(perse_widget_t* widget) {
	void* listbox = widget->parent->system;
		
	int count = (int)SendMessage(listbox, CB_GETCOUNT, 0, 0);
	if (count == CB_ERR) perse_Log("ERROR WIN32:: CB_GETCOUNT return CB_ERR\n");
	
	int index = -1;
	for (int i = 0; i < count; i++) {
		LPARAM data = SendMessage(listbox, CB_GETITEMDATA, i, 0);
		if (data == (LPARAM)widget) {
			SendMessage(listbox, CB_DELETESTRING, i, 0);
			break;
		}
	}
	
	widget->system = NULL;
}

void perse_ComboBoxSetPropertyItem(perse_widget_t* widget, perse_property_t* p) {
	switch (p->name) {
		case PERSE_NAME_TEXT: {
			const char* text = "combo box item";
			perse_prop_str(text, TEXT, widget, ITEM)
			
			void* combobox = widget->parent->system;
			
			int count = (int)SendMessage(combobox, CB_GETCOUNT, 0, 0);
			if (count == CB_ERR) perse_Log("ERROR WIN32:: CB_GETCOUNT return CB_ERR\n");
			
			int index = -1;
			for (int i = 0; i < count; i++) {
				LPARAM data = SendMessage(combobox, CB_GETITEMDATA, i, 0);
				if (data == (LPARAM)widget) {
					index = i;
					break;
				}
			}
			
			if (index == -1) perse_Log("ERROR WIN32:: COMBO_BOX item TEXT update not found\n");
			
			// win32 API doesn't allow changing the text of a combobox
			// item, so we have to re-create it
			SendMessage(combobox, CB_DELETESTRING, (WPARAM)index, 0);
			index = SendMessage(combobox,
								CB_INSERTSTRING,
								(WPARAM)index,
								(LPARAM)text);
			SendMessage(combobox, CB_SETITEMDATA, index, (LPARAM)widget);
			
			// system needs to be set to non-null
			widget->system = (void*)(long long)index + 1;
		} break;
		case PERSE_NAME_ENABLED: {
			if (p->type != PERSE_TYPE_BOOLEAN) {
				perse_Log("ERROR WIN32:: COMBO_BOX property ENABLED not boolean\n");
			} else {
				EnableWindow(widget->system,  p->boolean);
			}
		} break;
		default:
			break;
	}
}