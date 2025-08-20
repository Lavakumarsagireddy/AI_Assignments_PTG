#pragma once

#include <string>
#include <vector>
#include <iosfwd>
#include "Machine.h"

class FactoryMonitor {
public:
	explicit FactoryMonitor(double alertThreshold = 50.0);

	void loadFromCsv(const std::string &filePath);
	void evaluateAndReport(std::ostream &out) const;

	const std::vector<Machine> &getMachines() const;

private:
	double alertThreshold;
	std::vector<Machine> machines;
};


