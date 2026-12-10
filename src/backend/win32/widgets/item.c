#include "item.h"

#include "../utils.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commctrl.h>

void perse_ItemCreate(perse_widget_t* widget) {
	if (!widget->parent) perse_Log("ERROR WIN32:: ITEM has no parent\n");

	perse_widget_t* parent = ancestor_of_type(widget, PERSE_WIDGET_MENU_BAR);
	if (parent) {
		const char* title = "list item";
		perse_prop_str(title, TITLE, widget, ITEM)
		
		if (widget->parent->type == PERSE_WIDGET_MENU_BAR) {
			widget->system = CreateMenu();
			AppendMenu(widget->parent->system, MF_POPUP, (UINT_PTR)widget->system, title);
		} else {
			widget->system = (void*)(long long)1; // just any non-zero value
			AppendMenu(widget->parent->system, MF_STRING, AllocateIndex(widget), title);
		}

		perse_widget_t* w = window(widget);
		DrawMenuBar(w->system);
		
		return;
	}


	switch (widget->parent->type) {
	case PERSE_WIDGET_LIST_BOX: {
		perse_property_t* p = NULL;
		
		const char* title = "list item";
		perse_prop_str(title, TITLE, widget, ITEM)
		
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
			perse_prop_str(title, TITLE, status, ITEM)
			
			SendMessage(widget->parent->system, SB_SETTEXT, i, (LPARAM)title);
		}

		// system needs to be set to non-null
		widget->system = (void*)(long long)1;
	} break;
	default:
		perse_Log("ERROR WIN32:: ITEM parent unsupported type '%i'\n",
			widget->parent->type);
	}
}

void perse_ItemDestroy(perse_widget_t* widget) {
	if (!widget->parent) perse_Log("ERROR WIN32:: ITEM has no parent when destroy\n");
	
	switch (widget->parent->type) {
	case PERSE_WIDGET_LIST_BOX: {
		void* listbox = widget->parent->system;
			
		int count = (int)SendMessage(listbox, LB_GETCOUNT, 0, 0);
		if (count == LB_ERR) perse_Log("ERROR WIN32:: LB_GETCOUNT return LB_ERR\n");
		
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
	} break;
	default:
		perse_Log("ERROR WIN32:: item parent unsupported type '%i'\n",
			widget->parent->type);
	}
}

void perse_ItemSetProperty(perse_widget_t* widget, perse_property_t* p) {
	if (!widget->parent) perse_Log("ERROR WIN32:: item has no parent\n");
			
	switch (widget->parent->type) {
	case PERSE_WIDGET_LIST_BOX: switch (p->name) {
		case PERSE_NAME_TITLE: {
			const char* title = "list item";
			perse_prop_str(title, TITLE, widget, ITEM)
			
			void* listbox = widget->parent->system;
			
			int count = (int)SendMessage(listbox, LB_GETCOUNT, 0, 0);
			if (count == LB_ERR) perse_Log("ERROR WIN32:: LB_GETCOUNT return LB_ERR\n");
			
			int index = -1;
			for (int i = 0; i < count; i++) {
				LPARAM data = SendMessage(listbox, LB_GETITEMDATA, i, 0);
				if (data == (LPARAM)widget) {
					index = i;
					break;
				}
			}
			
			if (index == -1) perse_Log("ERROR WIN32:: listbox item title update not found\n");
			
		
		
		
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
		
		default:
		
			break;
	}
	break;
	default:
		perse_Log("ERROR WIN32:: item parent unsupported type '%i'\n",
			widget->parent->type);
	}


}

void perse_ItemSetSizePos(perse_widget_t* widget) {
	
}

void perse_ItemProcessCommand(perse_widget_t* widget, int wmEvent, long long wParam, long long lParam) {
	
}