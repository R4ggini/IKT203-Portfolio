// Option 2 (Advanced): Console Music Player.

#include "app.h"

#include <iostream>

#include "Classes/Interface.h"
#include "Classes/TGraphLoader.h"

int RunApp(int argc, char* argv[]) {
	TGraph* graph = TGraphLoader::Load(GraphEsportGlobalFilePath);

	if (graph->GetVertexCount() == 0) {
		std::cout << "Could not load any hubs from the data file." << std::endl;
		delete graph;
		return 1;
	}

	Interface ui(graph);
	ui.Run();

	delete graph;
	return 0;
}