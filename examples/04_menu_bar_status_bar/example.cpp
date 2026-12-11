#include "../../src/frontend/cpp/perse.h"
#include "../../src/frontend/cpp/hooks.h"

/*

	LIBPERSE EXAMPLE #04 -- Menu Bar and Status Bar
	
	This example demonstrates the use of the menu bar and the status bar
	widgets.
	
*/

using namespace perse;

Widget Root() {
	SetContext("Root");
	
	return Window({
		.width = 320,
		.height = 240,
		.x = -1,
		.y = -1,
		.text = "Menu Bar and Status Bar Example"
	}) << Inside({
		MenuBar({}) << Inside({
			Item({.text = "File"}) << Inside({
				Item({.text = "New"}),
				Item({.text = "Open"}),
			}),
			Item({.text = "Menu"})  << Inside({
				Item({.text = "Rat Pizza\t8.95 euro"}),
				Item({.text = "Gutter Oil Fries\t2.20 euro"}),
				Item({.text = "Moldy Burger\t4.30 euro"}),
				Item({.text = "Soapwater\t1.00 euro"}),
			}),
			Item({.text = "Help"})
		}),
		StatusBar({}) << Inside({
			Item({.text = "Status", .width = 50}),
			Item({.text = "ENCHUNGIFIED", .width = 120}),
			Item({.text = "10 days remaining..."})
		}),
		VerticalLayout({}) << Inside({
			AbsoluteLayout({}),
			TextField({
				.width = 128,
				.height = 24,
				.text = "Sample input"
			}),
			AbsoluteLayout({.height=8}),
			Button({
				.width = 128,
				.height = 24,
				.text = "Do nothing with it"
			}),
			AbsoluteLayout({})
		})
	});
}

int main(int argc, const char** argv) {
	Init();

	SetRoot(Root);

	while (Wait()) {
		
	}
	
	return 0;
}
