#include "textarea.h"

#include "../utils.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commctrl.h>

static LRESULT CALLBACK textbox_subclass_handler(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam, UINT_PTR uIdSubclass, DWORD_PTR dwRefData) {
    perse_widget_t* widget = LookupWidget(GetDlgCtrlID(hwnd));
	
	switch (msg) {
        case WM_KEYDOWN:
            if (wParam == VK_RETURN) {
				perse_property_t* p = prop(PERSE_NAME_ON_SUBMIT, widget);
				if (p && p->type != PERSE_TYPE_CALLBACK) {
					perse_Log("ERROR WIN32:: textbox_subclass_handler textbox on submit wrong type\n");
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

void perse_TextAreaCreate(perse_widget_t* widget) {
	const char* text = "libperse textarea";
	perse_prop_str(text, TEXT, widget, TEXT_AREA)
	
	int enabled = 1;
	perse_prop_bool(enabled, ENABLED, widget, TEXT_AREA)
	
	int allow_edit = 1;
	perse_prop_bool(allow_edit, ALLOW_EDIT, widget, TEXT_AREA)
	
	int position_x = widget->actual_pos.x;
	int position_y = widget->actual_pos.y;
	perse_widget_t* w = parent_offset(widget, &position_x, &position_y);
	
	int field_flags = 0;
	
	if (widget->type == PERSE_WIDGET_TEXT_BOX) {
		field_flags = ES_AUTOHSCROLL;
	} else {
		field_flags = ES_MULTILINE | ES_AUTOVSCROLL | WS_VSCROLL | ES_WANTRETURN;
	}
	
	if (!enabled) {
		field_flags |= WS_DISABLED;
	}
	
	if (!allow_edit) {
		field_flags |= ES_READONLY;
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
		perse_Log("ERROR WIN32:: TEXT_AREA CreateWindow failed\n");
		return;
	}

	if (widget->type == PERSE_WIDGET_TEXT_BOX) {
		SetWindowSubclass(hwnd, textbox_subclass_handler, 0, 0);
	}
	
	HFONT font = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
	SendMessage(hwnd, WM_SETFONT, (WPARAM)font, TRUE);
	
	widget->system = hwnd;
}

void perse_TextAreaDestroy(perse_widget_t* widget) {
	perse_Log("ERROR WIN32:: perse_TextAreaDestroy() not implemented!\n");
}

void perse_TextAreaSetProperty(perse_widget_t* widget, perse_property_t* p) {
	if (p->name == PERSE_NAME_TEXT && p->type == PERSE_TYPE_STRING) {
		char prev_text[256];
		GetWindowText(widget->system, prev_text, sizeof(prev_text));
		
		// prevents event being generated if new text is the same as old
		if (strcmp(prev_text, p->string) != 0) {
			SetWindowText(widget->system, p->string);
		}
	}
	if (p->name == PERSE_NAME_ENABLED && p->type == PERSE_TYPE_BOOLEAN) {
		EnableWindow(widget->system,  p->boolean);
	}
	if (p->name == PERSE_NAME_ALLOW_EDIT && p->type == PERSE_TYPE_BOOLEAN) {
		SendMessage(widget->system, EM_SETREADONLY, !p->boolean, 0);
	}
}

void perse_TextAreaSetSizePos(perse_widget_t* widget) {
	perse_Log("ERROR WIN32:: perse_TextAreaSetSizePos() not implemented!\n");
}

void perse_TextAreaProcessCommand(perse_widget_t* widget, int wmEvent, long long wParam, long long lParam) {
	switch (wmEvent) {
		case EN_CHANGE: {
			char text_string[256];
			GetWindowText(widget->system, text_string, sizeof(text_string));
			perse_property_t* text = perse_CreatePropertyString(text_string);

			perse_property_t* p = prop(PERSE_NAME_ON_CHANGE, widget);
			if (p && p->type != PERSE_TYPE_CALLBACK) {
				perse_Log("ERROR WIN32:: perse_WindowProc textbox on change wrong type\n");
			} else if (p) {
				p->callback(widget, text);
			}
			
			perse_DestroyProperty(text);
			
		} break;
	}
}