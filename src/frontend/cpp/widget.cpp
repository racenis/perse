
#include <map>

#include "widget.h"

#include "perse.h"

extern "C" {
#include "../../library/widget.h"
#include "../../library/perse.h"
}

namespace perse {

Widget::Widget(Property<int>& min_w, Property<int>& min_h,
	           Property<int>& max_w, Property<int>& max_h,
		       Property<int>& w, Property<int>& h,
		       Property<int>& x, Property<int>& y, void** ptr) {
	perse_widget* widget = perse_AllocateWidget();
	
	if (min_w.set()) widget->constraint_size.min.w = min_w;
	if (min_h.set()) widget->constraint_size.min.h = min_h;
	if (max_w.set()) widget->constraint_size.max.w = max_w;
	if (max_h.set()) widget->constraint_size.max.h = max_h;
	
	if (w.set()) {
		widget->constraint_size.min.w = w;
		widget->constraint_size.max.w = w;
	}
	
	if (h.set()) {
		widget->constraint_size.min.h = h;
		widget->constraint_size.max.h = h;
	}
	
	if (x.set()) widget->position.x = x;
	if (y.set()) widget->position.y = y;
	
	this->ptr = widget;
	*ptr = widget;
	
	this->render_index = GetRenderCacheIndex();
}

Widget::Widget() {
	ptr = nullptr;
}

Widget Widget::Null() {
	return Widget();
}

Widget Null = Widget::Null();

Widget& Widget::operator<<(std::initializer_list<Widget> children){
	for (const auto& widget : children) {
		if (widget.render_index != GetRenderCacheIndex()) {
			perse_Log("CPP:: using stale cache index %i, currently at %i\n", 
					  widget.render_index,
					  GetRenderCacheIndex());
			continue;
		}
		
		if (!widget.ptr) {
			perse_Log("CPP:: attempted use of invalid widget (accidental reuse?)\n");
			continue;
		}
		
		if (!perse_CanAddChild((perse_widget*)this->ptr, (perse_widget*)widget.ptr)) {
			perse_Log("CPP:: cannot add widget of %i type to widget of %i type!\n",
					  ((perse_widget*)widget.ptr)->type,
					  ((perse_widget*)this->ptr)->type);
			continue;
		}
		
		perse_AddChild((perse_widget*)this->ptr, (perse_widget*)widget.ptr);
	}
	
	return *this;
}

Widget& Widget::operator<<(std::vector<Widget> children) {
	for (auto widget = children.rbegin(); widget != children.rend(); ++widget) {
		if (widget->render_index != GetRenderCacheIndex()) {
			perse_Log("CPP:: using stale cache index %i, currently at %i\n", 
					  widget->render_index,
					  GetRenderCacheIndex());
			continue;
		}
		
		if (!widget->ptr) {
			perse_Log("CPP:: attempted use of invalid widget (accidental reuse?)\n");
			continue;
		}
		
		if (!perse_CanAddChild((perse_widget*)this->ptr, (perse_widget*)widget->ptr)) {
			perse_Log("CPP:: cannot add widget of %i type to widget of %i type!\n",
					  ((perse_widget*)widget->ptr)->type,
					  ((perse_widget*)this->ptr)->type);
			continue;
		}
		
		perse_SetParent((perse_widget*)widget->ptr, (perse_widget*)this->ptr);
	}
	
	return *this;
}

Widget& Widget::operator<<(Widget child) {
	if (child.render_index != GetRenderCacheIndex()) {
		perse_Log("CPP:: using stale cache index %i, currently at %i\n", 
				  child.render_index,
				  GetRenderCacheIndex());
		return *this;
	}
	
	if (!child.ptr) {
		perse_Log("CPP:: attempted use of invalid widget (accidental reuse?)\n");
		return *this;
	}
	
	if (!perse_CanAddChild((perse_widget*)this->ptr, (perse_widget*)child.ptr)) {
		perse_Log("CPP:: cannot add widget of %i type to widget of %i type!\n",
				  ((perse_widget*)child.ptr)->type,
				  ((perse_widget*)this->ptr)->type);
		return *this;
	}
	
	perse_AddChild((perse_widget*)this->ptr, (perse_widget*)child.ptr);
	
	return *this;
}

Widget::Widget(Widget&& other) noexcept {
	this->ptr = other.ptr;
	this->render_index = other.render_index;
	other.ptr = nullptr;
}

Widget& Widget::operator=(Widget&& other) noexcept {
	if (this == &other) return *this;
	
	this->ptr = other.ptr;
	this->render_index = other.render_index;
	other.ptr = nullptr;

	return *this;
}

Widget::Widget(const Widget& other) noexcept {
	this->ptr = other.ptr;
	this->render_index = other.render_index;
	other.ptr = nullptr;
}

Widget& Widget::operator=(const Widget& other) noexcept {
	if (this == &other) return *this;
	
	this->ptr = other.ptr;
	this->render_index = other.render_index;
	other.ptr = nullptr;

	return *this;
}

#define INIT_WIDGET(WIDGTYPE) \
	perse_widget* widget; \
	Widget widget_class(props.min_width, props.min_height, \
	                    props.max_width, props.max_height, \
	                    props.width, props.height, props.x, props.y, (void**)&widget); \
	widget->type = WIDGTYPE;

static void add_prop(perse_widget* widget, perse_name_t name,
                     Property<int> value) {
	if (!value.set()) return;
	perse_property_t* p = perse_CreatePropertyInteger(value);
	p->name = name;
	perse_AddProperty(widget, p);
}

static void add_prop(perse_widget* widget, perse_name_t name,
                     Property<bool> value) {
	if (!value.set()) return;
	perse_property_t* p = perse_CreatePropertyBoolean(value);
	p->name = name;
	perse_AddProperty(widget, p);
}

static void add_prop(perse_widget* widget, perse_name_t name,
                     Property<std::string> value) {
	if (!value.set()) return;
	perse_property_t* p = perse_CreatePropertyString(value.get().c_str());
	p->name = name;
	perse_AddProperty(widget, p);
}

/*
	TODO: use type safe union (std::variant) to roll all add_prop() into one
	also change all the UserInfo callbacks into that type safe union type
*/

struct UserInfo {
	OnScrollCallback onscroll;
	OnClickCallback onclick;
	OnClickCallback onsubmit;
	
	OnChangeStringCallback onchange_str;
};

static UserInfo* get_userinfo(perse_widget* widget) {
	UserInfo* info;
	if (widget->user) {
		info = (UserInfo*)widget->user;
	} else {
		info = new UserInfo;
		widget->user = info;
		widget->destroy = [](void* user){
			delete (UserInfo*)user;
		};
	}
	
	return info;
}

static void add_prop(perse_widget* widget, perse_name_t name,
                     Property<OnClickCallback> value) {
	if (!value.set()) return;
	
	UserInfo* info = get_userinfo(widget);
	
	perse_property_t* p;
	switch (name) {
		case PERSE_NAME_ON_CLICK:
			info->onclick = value;
			p = perse_CreatePropertyCallback([](perse_widget_t* w, perse_property_t*){
				((UserInfo*)w->user)->onclick();
			});
		break;
		case PERSE_NAME_ON_SUBMIT:
			info->onsubmit = value;
			p = perse_CreatePropertyCallback([](perse_widget_t* w, perse_property_t*){
				((UserInfo*)w->user)->onsubmit();
			});
		break;
		default:
			perse_Log("CPP:: unknwn CALLBACK enum for OnClickCallback: %i\n", name);
			abort();
	}
	
	p->name = name;
	perse_AddProperty(widget, p);
}

static void add_prop(perse_widget* widget, perse_name_t name,
                     Property<OnScrollCallback> value) {
	if (!value.set()) return;
	
	UserInfo* info = get_userinfo(widget);
	
	perse_property_t* p;
	switch (name) {
		case PERSE_NAME_ON_SCROLL:
			info->onscroll = value;
			p = perse_CreatePropertyCallback([](perse_widget_t* w, perse_property_t* v){
				if (!v || !v->next || !v->next->next || !v->next->next->next) {
					if (v->type != PERSE_TYPE_STRING) {
						perse_Log("CPP:: scroll callback not enough properties for"
						"add_prop(..., Property<OnScrollCallback>) function");
						abort();
					}					
				}
				
				perse_property_t* scroll_x = v;
				perse_property_t* scroll_y = v->next;
				perse_property_t* delta_x = v->next->next;
				perse_property_t* delta_y = v->next->next->next;
				
				if (scroll_x->type != PERSE_TYPE_INTEGER ||
					scroll_y->type != PERSE_TYPE_INTEGER ||
					delta_x->type != PERSE_TYPE_INTEGER ||
					delta_y->type != PERSE_TYPE_INTEGER
				) {
					perse_Log("CPP:: property change callback got non-ineger for"
					"add_prop(..., Property<OnScrollCallback>) function");
					abort();
				}
				
				
				((UserInfo*)w->user)->onscroll(scroll_x->integer,
											   scroll_y->integer,
											   delta_x->integer,
											   delta_y->integer);
			});
		break;
		default:
			perse_Log("CPP:: unknwn CALLBACK enum for OnScrollCallback: %i\n", name);
			abort();
	}
	
	p->name = name;
	perse_AddProperty(widget, p);
}

static void add_prop(perse_widget* widget, perse_name_t name,
                     Property<OnChangeStringCallback> value) {
	if (!value.set()) return;
	
	UserInfo* info = get_userinfo(widget);
	
	perse_property_t* p;
	switch (name) {
		case PERSE_NAME_ON_CHANGE:
			info->onchange_str = value;
			p = perse_CreatePropertyCallback([](perse_widget_t* w, perse_property_t* v){
				if (v->type != PERSE_TYPE_STRING) {
					perse_Log("CPP:: property change callback got non-string for"
					"add_prop(..., Property<OnChangeStringCallback>) function");
					abort();
				}
				((UserInfo*)w->user)->onchange_str(v->string);
			});
		break;
		default:
			perse_Log("CPP:: unknwn CALLBACK enum for OnChangeStringCallback: %i\n", name);
			abort();
	}
	
	p->name = name;
	perse_AddProperty(widget, p);
}


Widget ArrowButton(ArrowButtonProps props) {
	INIT_WIDGET(PERSE_WIDGET_ARROW_BUTTON)
	
	if (props.dir.set()) {
		int value = 0;
		switch (props.dir) {
			case Direction::UP:		value = PERSE_ENUM_STYLE_UP;	break;
			case Direction::DOWN:	value = PERSE_ENUM_STYLE_DOWN;	break;
			case Direction::LEFT:	value = PERSE_ENUM_STYLE_LEFT;	break;
			case Direction::RIGHT:	value = PERSE_ENUM_STYLE_RIGHT;	break;
		}
		
		perse_property_t* p = perse_CreatePropertyInteger(value);
		p->name = PERSE_NAME_DIRECTION_STYLE;
		perse_AddProperty(widget, p);
	}
	
	add_prop(widget, PERSE_NAME_ENABLED, props.enabled);
	add_prop(widget, PERSE_NAME_ON_CLICK, props.onclick);
	
	return widget_class;
}

Widget Button(ButtonProps props) {
	INIT_WIDGET(PERSE_WIDGET_TEXT_BUTTON)
	
	add_prop(widget, PERSE_NAME_TEXT, props.text);
	add_prop(widget, PERSE_NAME_ENABLED, props.enabled);
	add_prop(widget, PERSE_NAME_ON_CLICK, props.onclick);
	
	return widget_class;
}

#ifdef PERSE_EXPERIMENTAL_FEATURES
Widget ImageButton(ImageButtonProps props) {
	INIT_WIDGET(PERSE_WIDGET_IMAGE_BUTTON)
	
	return widget_class;
}
#endif

Widget TextField(TextFieldProps props) {
	INIT_WIDGET(PERSE_WIDGET_TEXT_BOX)
	
	add_prop(widget, PERSE_NAME_TEXT, props.text);
	add_prop(widget, PERSE_NAME_ENABLED, props.enabled);
	add_prop(widget, PERSE_NAME_ALLOW_EDIT, props.editable);
	add_prop(widget, PERSE_NAME_ON_CHANGE, props.onchange);
	add_prop(widget, PERSE_NAME_ON_SUBMIT, props.onsubmit);
	
	return widget_class;
}

Widget TextArea(TextAreaProps props) {
	INIT_WIDGET(PERSE_WIDGET_TEXT_AREA)
	
	add_prop(widget, PERSE_NAME_TEXT, props.text);
	add_prop(widget, PERSE_NAME_ENABLED, props.enabled);
	add_prop(widget, PERSE_NAME_ALLOW_EDIT, props.editable);
	add_prop(widget, PERSE_NAME_ON_CHANGE, props.onchange);
	add_prop(widget, PERSE_NAME_ON_SUBMIT, props.onsubmit);
	
	return widget_class;
}

Widget Label(LabelProps props) {
	INIT_WIDGET(PERSE_WIDGET_LABEL)
	add_prop(widget, PERSE_NAME_TEXT, props.text);
	
	if (props.align.set()) switch (props.align) {
		case Alignment::DEFAULT:
		case Alignment::LEFT:
			widget->alignment = PERSE_ALIGN_LEFT; break;
		case Alignment::CENTER:
			widget->alignment = PERSE_ALIGN_CENTER; break;
		case Alignment::RIGHT:
			widget->alignment = PERSE_ALIGN_RIGHT; break;
		default: perse_Log("CPP:: label only supports Alignment::DEFAULT/LEFT/CENTER/RIGHT\n");
	}
	
	return widget_class;
}

Widget CheckBox(CheckBoxProps props) {
	INIT_WIDGET(PERSE_WIDGET_CHECK_BOX)
	
	add_prop(widget, PERSE_NAME_TEXT, props.text);
	add_prop(widget, PERSE_NAME_SELECTED, props.selected);
	add_prop(widget, PERSE_NAME_ENABLED, props.enabled);
	add_prop(widget, PERSE_NAME_ON_CLICK, props.onclick);
	
	return widget_class;
}

Widget RadioButton(RadioButtonProps props) {
	INIT_WIDGET(PERSE_WIDGET_RADIO_BUTTON)
	
	add_prop(widget, PERSE_NAME_TEXT, props.text);
	add_prop(widget, PERSE_NAME_ENABLED, props.enabled);
	add_prop(widget, PERSE_NAME_SELECTED, props.selected);
	add_prop(widget, PERSE_NAME_ON_CLICK, props.onclick);
	
	return widget_class;
}

Widget ComboBox(ComboBoxProps props) {
	INIT_WIDGET(PERSE_WIDGET_COMBO_BOX)
	
	add_prop(widget, PERSE_NAME_TEXT, props.text);
	add_prop(widget, PERSE_NAME_ALLOW_EDIT, props.editable);
	add_prop(widget, PERSE_NAME_ENABLED, props.enabled);
	add_prop(widget, PERSE_NAME_ON_CHANGE, props.onchange);
	add_prop(widget, PERSE_NAME_ON_SUBMIT, props.onsubmit);
	
	return widget_class;
}

Widget ListBox(ListBoxProps props) {
	INIT_WIDGET(PERSE_WIDGET_LIST_BOX)
	
	return widget_class;
}

Widget TabGroup(TabGroupProps props) {
	INIT_WIDGET(PERSE_WIDGET_TAB_GROUP)
	
	return widget_class;
}

Widget TabPanel(TabPanelProps props) {
	perse_widget* widget;
	Property<int> unset;
	Widget widget_class(unset, unset, unset, unset,
	                    unset, unset, unset, unset,
	                    (void**)&widget);
	widget->type = PERSE_WIDGET_TAB_PANEL;
	
	// tab panels have no dimensions, since their dimensions are set by the
	// parent tab group
	
	add_prop(widget, PERSE_NAME_TEXT, props.text);
	add_prop(widget, PERSE_NAME_ON_CLICK, props.onclick);
	
	return widget_class;
}

Widget Panel(PanelProps props) {
	INIT_WIDGET(PERSE_WIDGET_PANEL)
	
	if (props.style.set()) {
		int value = 0;
		switch (props.style) {
			case PanelStyle::NONE:		value = PERSE_ENUM_STYLE_NONE;    break;
			case PanelStyle::ETCHED:	value = PERSE_ENUM_STYLE_ETCHED;  break;
			case PanelStyle::SUNKEN:	value = PERSE_ENUM_STYLE_SUNKEN;  break;
		}
		
		perse_property_t* p = perse_CreatePropertyInteger(value);
		p->name = PERSE_NAME_BORDER_STYLE;
		perse_AddProperty(widget, p);
	}
	
	return widget_class;
}

Widget GroupPanel(GroupPanelProps props) {
	INIT_WIDGET(PERSE_WIDGET_GROUP_PANEL)
	
	add_prop(widget, PERSE_NAME_TEXT, props.text);
	
	return widget_class;
}

Widget ScrollPanel(ScrollPanelProps props) {
	INIT_WIDGET(PERSE_WIDGET_SCROLL_PANEL)
	
	add_prop(widget, PERSE_NAME_ON_SCROLL, props.onscroll);
	
	return widget_class;
}

Widget Item(ItemProps props) {
	Property<int> d;
	
	perse_widget* widget;
	
	// didn't really think this one through..
	Widget widget_class(d, d, d, d, props.width, d, d, d, (void**)&widget);
	widget->type = PERSE_WIDGET_ITEM;
	
	add_prop(widget, PERSE_NAME_TEXT, props.text);
	add_prop(widget, PERSE_NAME_ON_CLICK, props.onclick);
	
	// we'll also add icons, etc. later
	
	// also some kind of data pointer??
	
	return widget_class;
}

Widget MenuBar(ItemProps) {
	Property<int> d;
	
	perse_widget* widget;
	
	Widget widget_class(d, d, d, d, d, d, d, d, (void**)&widget);
	widget->type = PERSE_WIDGET_MENU_BAR;
	
	return widget_class;
}

Widget StatusBar(ItemProps) {
	Property<int> d;
	
	perse_widget* widget;
	
	Widget widget_class(d, d, d, d, d, d, d, d, (void**)&widget);
	widget->type = PERSE_WIDGET_STATUS_BAR;
	
	return widget_class;
}


Widget AbsoluteLayout(AbsoluteLayoutProps props) {
	INIT_WIDGET(PERSE_WIDGET_ABSOLUTE_LAYOUT)
	return widget_class;
}

Widget HorizontalLayout(AbsoluteLayoutProps props) {
	INIT_WIDGET(PERSE_WIDGET_HORIZONTAL_LAYOUT)
	
	if (props.align.set()) switch (props.align) {
		case Alignment::DEFAULT:
		case Alignment::TOP:
			widget->alignment = PERSE_ALIGN_TOP; break;
		case Alignment::MIDDLE:
			widget->alignment = PERSE_ALIGN_MIDDLE; break;
		case Alignment::BOTTOM:
			widget->alignment = PERSE_ALIGN_BOTTOM; break;
		default: perse_Log("CPP:: HorizontalLayout only supports Alignment::DEFAULT/TOP/MIDDLE/BOTTOM\n");
	}
	
	return widget_class;
}
Widget VerticalLayout(AbsoluteLayoutProps props) {
	INIT_WIDGET(PERSE_WIDGET_VERTICAL_LAYOUT)
	
	if (props.align.set()) switch (props.align) {
		case Alignment::DEFAULT:
		case Alignment::LEFT:
			widget->alignment = PERSE_ALIGN_LEFT; break;
		case Alignment::CENTER:
			widget->alignment = PERSE_ALIGN_CENTER; break;
		case Alignment::RIGHT:
			widget->alignment = PERSE_ALIGN_RIGHT; break;
		default: perse_Log("CPP:: VerticalLayout only supports Alignment::DEFAULT/LEFT/CENTER/RIGHT\n");
	}
	
	return widget_class;
}

Widget ProgressBar(ProgressBarProps props) {
	INIT_WIDGET(PERSE_WIDGET_PROGRESS_BAR)
	
	add_prop(widget, PERSE_NAME_RANGE, props.range);
	add_prop(widget, PERSE_NAME_PROGRESS, props.progress);
	
	return widget_class;
}

#ifdef PERSE_EXPERIMENTAL_FEATURES
Widget PropertyList(PropertyListProps props) {
	INIT_WIDGET(PERSE_WIDGET_PROPERTY_LIST)
	
	return widget_class;
}

Widget TreeView(TreeViewProps props) {
	INIT_WIDGET(PERSE_WIDGET_TREE_VIEW)
	
	return widget_class;
}
#endif

void temp_resize_callback(perse_widget*, perse_property*);

Widget Window(WindowProps props) {
	perse_widget* widget;
	Widget widget_class(props.width, props.height, props.width, props.height,
	                    props.width, props.height, props.x, props.y,
	                    (void**)&widget);
	widget->type = PERSE_WIDGET_WINDOW;
	
	add_prop(widget, PERSE_NAME_TEXT, props.text);
	
	// for now we'll try this approach 
	perse_property_t* p = perse_CreatePropertyCallback(temp_resize_callback);
	p->name = PERSE_NAME_ON_RESIZE;
	perse_AddProperty(widget, p);
	
	return widget_class;
}

}