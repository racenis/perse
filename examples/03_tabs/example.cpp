#include "../../src/frontend/cpp/perse.h"
#include "../../src/frontend/cpp/hooks.h"

/*

	LIBPERSE EXAMPLE #03 -- Tabs
	
	This example contains a window with 3 tabs.
	
	None of the controls actually have any logic and are intended for viewing
	only.
	
*/

using namespace perse;

Widget Root() {
	SetContext("Root");
	
	return Window({
		.width = 320,
		.height = 240,
		.x = -1,
		.y = -1,
		.text = "My program"
	}) << Inside({
		TabGroup({}) << Inside({
			TabPanel({.text = "Question"}) << Inside({
				VerticalLayout({}) << Inside({
					AbsoluteLayout({}),
					Label({
						.width = 128,
						.height = 24,
						.text = "Do you ever?"
					}),
					Button({
						.width = 128,
						.height = 24,
						.text = "Nope!"
					}),
					AbsoluteLayout({})
				})
			}),
			TabPanel({.text = "Recipe?"}) << Inside({
				VerticalLayout({
					.width = 320,
					.height = 220,
					.y = 80
				}) << Inside({
					AbsoluteLayout({}),
					ListBox({
						.width = 128,
						.height = 96
					}) << Inside({
						Item({.text = "800g dough"}),
						Item({.text = "200g pizza sauce"}),
						Item({.text = "250g cheese"}),
						Item({.text = "1 dead rat, minced"})
					}),
					Label({
						.width = 128,
						.height = 24,
						.text = "Could this be a recipe?"
					}),
					AbsoluteLayout({})
				})
			}),
			TabPanel({.text = "Info"}) << Inside({
				AbsoluteLayout({}) << Inside({
					Label({
						.width = 100,
						.height = 100,
						.x = 100,
						.y = 100,
						.text = "Example #3 (C) 2025"
					}),
					Label({
						.width = 100,
						.height = 100,
						.x = 100,
						.y = 124,
						.text = "Available under MIT license"
					})
				})
			})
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
