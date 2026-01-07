#include "app.h"
#include "signals.h"

int main() {
	App app{"Audio Test", 1280, 740};
	app.start();
	app.run();
}
