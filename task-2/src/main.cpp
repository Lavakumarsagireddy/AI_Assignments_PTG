#include <iostream>
#include <string>
#include "FactoryMonitor.h"

int main(int argc, char **argv) {
	try {
		std::string inputPath = argc > 1 ? argv[1] : "machines.csv";
		FactoryMonitor monitor(50.0);
		monitor.loadFromCsv(inputPath);
		monitor.evaluateAndReport(std::cout);
		return 0;
	} catch (const std::exception &e) {
		std::cerr << "Error: " << e.what() << std::endl;
		return 1;
	}
}


