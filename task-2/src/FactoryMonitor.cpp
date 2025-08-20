#include "FactoryMonitor.h"

#include <fstream>
#include <sstream>
#include <cctype>
#include <algorithm>
#include <stdexcept>

namespace {
	static inline std::string trimCopy(const std::string &s) {
		size_t start = 0;
		while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start]))) ++start;
		size_t end = s.size();
		while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1]))) --end;
		return s.substr(start, end - start);
	}

	static inline std::vector<std::string> splitCsvLine(const std::string &line) {
		std::vector<std::string> fields;
		std::string current;
		bool inQuotes = false;
		for (size_t i = 0; i < line.size(); ++i) {
			char c = line[i];
			if (c == '"') {
				inQuotes = !inQuotes;
			} else if (c == ',' && !inQuotes) {
				fields.push_back(trimCopy(current));
				current.clear();
			} else {
				current.push_back(c);
			}
		}
		fields.push_back(trimCopy(current));
		return fields;
	}

	static inline bool looksLikeHeader(const std::vector<std::string> &fields) {
		for (const auto &f : fields) {
			for (char c : f) {
				if (std::isalpha(static_cast<unsigned char>(c))) return true;
			}
		}
		return false;
	}
}

FactoryMonitor::FactoryMonitor(double alertThreshold)
	: alertThreshold(alertThreshold) {
	if (alertThreshold < 0.0 || alertThreshold > 100.0) {
		throw std::invalid_argument("alertThreshold must be between 0 and 100");
	}
}

void FactoryMonitor::loadFromCsv(const std::string &filePath) {
	machines.clear();

	std::ifstream in(filePath);
	if (!in.is_open()) {
		throw std::runtime_error("Failed to open file: " + filePath);
	}

	std::string line;
	bool seenNonEmptyLine = false;
	bool headerSkipped = false;
	int lineNumber = 0;
	while (std::getline(in, line)) {
		++lineNumber;
		std::string trimmed = trimCopy(line);
		if (trimmed.empty()) continue;
		seenNonEmptyLine = true;

		auto fields = splitCsvLine(trimmed);
		if (fields.size() != 4) {
			throw std::runtime_error("Line " + std::to_string(lineNumber) + ": expected 4 fields (id, temperature, pressure, vibration)");
		}

		if (!headerSkipped && looksLikeHeader(fields)) {
			headerSkipped = true;
			continue;
		}

		try {
			int id = std::stoi(fields[0]);
			double temperatureVal = std::stod(fields[1]);
			double pressureVal = std::stod(fields[2]);
			double vibrationVal = std::stod(fields[3]);

			Sensor t = Sensor::createTemperature(temperatureVal);
			Sensor p = Sensor::createPressure(pressureVal);
			Sensor v = Sensor::createVibration(vibrationVal);

			machines.emplace_back(id, t, p, v, alertThreshold);
		} catch (const std::exception &e) {
			throw std::runtime_error("Line " + std::to_string(lineNumber) + ": " + e.what());
		}
	}

	if (!seenNonEmptyLine) {
		throw std::runtime_error("Input file is empty: " + filePath);
	}
}

void FactoryMonitor::evaluateAndReport(std::ostream &out) const {
	for (const auto &m : machines) {
		double health = m.computeHealth();
		out << "Machine " << m.getId() << " health: " << health << '\n';
		if (m.isAlert()) {
			out << "ALERT" << '\n';
		}
	}
}

const std::vector<Machine> &FactoryMonitor::getMachines() const {
	return machines;
}


