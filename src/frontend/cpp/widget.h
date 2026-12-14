#ifndef PERSE_CPP_WIDGET
#define PERSE_CPP_WIDGET

#include <string>
#include <vector>
#include <functional>

#include "property.h"

namespace perse {

bool Wait();

class Widget {
public:
	Widget(Property<int>&, Property<int>&, Property<int>&, Property<int>&,
		   Property<int>&, Property<int>&, Property<int>&, Property<int>&, void**);
	
	Widget& operator<<(std::initializer_list<Widget> children);
	Widget& operator<<(std::vector<Widget> children);
	Widget& operator<<(Widget child);
	
    Widget(Widget&& other) noexcept;
    Widget& operator=(Widget&& other) noexcept;
    Widget(const Widget& other) noexcept;
    Widget& operator=(const Widget& other) noexcept;
	
	static Widget Null();
protected:
	Widget();
	mutable void* ptr = nullptr;
	int render_index = 0;
	friend bool Wait();
};

inline std::vector<Widget> Inside(std::vector<Widget> children) {
    return children;
}

typedef std::function<void()> OnClickCallback;
typedef std::function<void()> OnSubmitCallback;
typedef std::function<void(int, int, int, int)> OnScrollCallback;
typedef std::function<void(bool)> OnChangeBoolCallback;
typedef std::function<void(int)> OnChangeIntCallback;
typedef std::function<void(std::string)> OnChangeStringCallback;

extern Widget Null;

enum Direction {
	LEFT,
	RIGHT,
	UP,
	DOWN
};

enum class Alignment {
	DEFAULT,
	LEFT,
	RIGHT,
	CENTER,
	TOP,
	MIDDLE,
	BOTTOM
};

struct ArrowButtonProps {
	Property<int> min_width;
	Property<int> min_height;
	
	Property<int> max_width;
	Property<int> max_height;
	
	Property<int> width;
	Property<int> height;
	
	Property<int> x;
	Property<int> y;
	
	Property<Direction> dir;
	Property<bool> enabled;
	
	Property<OnClickCallback> onclick;
};

struct ButtonProps {
	Property<int> min_width;
	Property<int> min_height;
	
	Property<int> max_width;
	Property<int> max_height;
	
	Property<int> width;
	Property<int> height;
	
	Property<int> x;
	Property<int> y;
	
	Property<std::string> text;
	Property<bool> enabled;
	Property<OnClickCallback> onclick;
};

#ifdef PERSE_EXPERIMENTAL_FEATURES
struct ImageButtonProps {
	Property<int> min_width;
	Property<int> min_height;
	
	Property<int> max_width;
	Property<int> max_height;
	
	Property<int> width;
	Property<int> height;
	
	Property<int> x;
	Property<int> y;
	
	Property<std::string> text;
	Property<bool> enabled;
	Property<std::string> image;
	Property<OnClickCallback> onclick;
};
#endif

struct TextFieldProps {
	Property<int> min_width;
	Property<int> min_height;
	
	Property<int> max_width;
	Property<int> max_height;
	
	Property<int> width;
	Property<int> height;
	
	Property<int> x;
	Property<int> y;
	
	Property<std::string> text;
	Property<std::string> hint;
	
	Property<bool> enabled;
	Property<bool> editable;
	
	Property<OnChangeStringCallback> onchange;
	Property<OnSubmitCallback> onsubmit;	
};

struct TextAreaProps {
	Property<int> min_width;
	Property<int> min_height;
	
	Property<int> max_width;
	Property<int> max_height;
	
	Property<int> width;
	Property<int> height;
	
	Property<int> x;
	Property<int> y;
	
	Property<std::string> text;
	Property<std::string> hint;
	
	Property<bool> enabled;
	Property<bool> editable;
	
	Property<OnChangeStringCallback> onchange;
	Property<OnSubmitCallback> onsubmit;
};

struct LabelProps {
	Property<int> min_width;
	Property<int> min_height;
	
	Property<int> max_width;
	Property<int> max_height;
	
	Property<int> width;
	Property<int> height;
	
	Property<int> x;
	Property<int> y;
	
	Property<Alignment> align;
	
	Property<std::string> text;
};

struct CheckBoxProps {
	Property<int> min_width;
	Property<int> min_height;
	
	Property<int> max_width;
	Property<int> max_height;
	
	Property<int> width;
	Property<int> height;
	
	Property<int> x;
	Property<int> y;
	
	Property<std::string> text;
	
	Property<bool> selected;
	Property<bool> enabled;
	
	Property<OnClickCallback> onclick;
};

struct RadioButtonProps {
	Property<int> min_width;
	Property<int> min_height;
	
	Property<int> max_width;
	Property<int> max_height;
	
	Property<int> width;
	Property<int> height;
	
	Property<int> x;
	Property<int> y;
	
	Property<std::string> text;
	
	Property<bool> selected;
	Property<bool> enabled;
	
	Property<OnClickCallback> onclick;
};

struct ComboBoxProps {
	Property<int> min_width;
	Property<int> min_height;
	
	Property<int> max_width;
	Property<int> max_height;
	
	Property<int> width;
	Property<int> height;
	
	Property<int> x;
	Property<int> y;
	
	Property<std::string> text;
	
	Property<bool> editable;
	Property<bool> enabled;
	
	Property<OnChangeStringCallback> onchange;
	Property<OnSubmitCallback> onsubmit;
};

struct ListBoxProps {
	Property<int> min_width;
	Property<int> min_height;
	
	Property<int> max_width;
	Property<int> max_height;
	
	Property<int> width;
	Property<int> height;
	
	Property<int> x;
	Property<int> y;
	
	Property<bool> enabled;
};

struct TabGroupProps {
	Property<int> min_width;
	Property<int> min_height;
	
	Property<int> max_width;
	Property<int> max_height;
	
	Property<int> width;
	Property<int> height;
	
	Property<int> x;
	Property<int> y;
};


struct TabPanelProps {
	Property<std::string> text;
	
	Property<OnClickCallback> onclick;
};

enum class PanelStyle {
	NONE,
	ETCHED,
	SUNKEN
};

struct PanelProps {
	Property<int> min_width;
	Property<int> min_height;
	
	Property<int> max_width;
	Property<int> max_height;
	
	Property<int> width;
	Property<int> height;
	
	Property<int> x;
	Property<int> y;
	
	Property<PanelStyle> style;
};

struct GroupPanelProps {
	Property<int> min_width;
	Property<int> min_height;
	
	Property<int> max_width;
	Property<int> max_height;
	
	Property<int> width;
	Property<int> height;
	
	Property<int> x;
	Property<int> y;
	
	Property<std::string> text;
};

struct ScrollPanelProps {
	Property<int> min_width;
	Property<int> min_height;
	
	Property<int> max_width;
	Property<int> max_height;
	
	Property<int> width;
	Property<int> height;
	
	Property<int> x;
	Property<int> y;
	
	Property<OnScrollCallback> onscroll;
};


struct ItemProps {
	Property<std::string> text;
	
	Property<int> width;
	
	Property<OnClickCallback> onclick;
};


struct AbsoluteLayoutProps {
	Property<int> min_width;
	Property<int> min_height;
	
	Property<int> max_width;
	Property<int> max_height;
	
	Property<int> width;
	Property<int> height;
	
	Property<int> x;
	Property<int> y;
	
	Property<Alignment> align;
};


struct ProgressBarProps {
	Property<int> min_width;
	Property<int> min_height;
	
	Property<int> max_width;
	Property<int> max_height;
	
	Property<int> width;
	Property<int> height;
	
	Property<int> x;
	Property<int> y;
	
	Property<int> range;
	Property<int> progress;
};

#ifdef PERSE_EXPERIMENTAL_FEATURES
struct PropertyListProps {
	Property<int> min_width;
	Property<int> min_height;
	
	Property<int> max_width;
	Property<int> max_height;
	
	Property<int> width;
	Property<int> height;
	
	Property<int> x;
	Property<int> y;
};

struct TreeViewProps {
	Property<int> min_width;
	Property<int> min_height;
	
	Property<int> max_width;
	Property<int> max_height;
	
	Property<int> width;
	Property<int> height;
	
	Property<int> x;
	Property<int> y;
};
#endif

struct WindowProps {
	Property<int> width;
	Property<int> height;
	
	Property<int> x;
	Property<int> y;
	
	Property<std::string> text;
};

Widget ArrowButton(ArrowButtonProps);
Widget Button(ButtonProps);
#ifdef PERSE_EXPERIMENTAL_FEATURES
Widget ImageButton(ImageButtonProps);
#endif
Widget TextField(TextFieldProps);
Widget TextArea(TextAreaProps);
Widget Label(LabelProps);
Widget CheckBox(CheckBoxProps);
Widget RadioButton(RadioButtonProps);
Widget ComboBox(ComboBoxProps);
Widget ListBox(ListBoxProps);

Widget TabGroup(TabGroupProps);
Widget TabPanel(TabPanelProps);

Widget Panel(PanelProps);
Widget GroupPanel(GroupPanelProps);
Widget ScrollPanel(ScrollPanelProps);

Widget Item(ItemProps);

Widget MenuBar(ItemProps);
Widget StatusBar(ItemProps);

Widget AbsoluteLayout(AbsoluteLayoutProps);
Widget HorizontalLayout(AbsoluteLayoutProps);
Widget VerticalLayout(AbsoluteLayoutProps);

Widget ProgressBar(ProgressBarProps);

#ifdef PERSE_EXPERIMENTAL_FEATURES
Widget PropertyList(PropertyListProps);
Widget TreeView(TreeViewProps);
#endif

Widget Window(WindowProps);

}

#endif // PERSE_CPP_WIDGET