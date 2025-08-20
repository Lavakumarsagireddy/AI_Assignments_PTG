#include "Sensor.h"

Sensor::Sensor(const std::string &name,
	double value,
	double minAllowed,
	double maxAllowed,
	double weight)
	: name(name), value(value), minAllowed(minAllowed), maxAllowed(maxAllowed), weight(weight) {
	if (minAllowed > maxAllowed) {
		throw std::invalid_argument("minAllowed cannot be greater than maxAllowed");
	}
}

const std::string &Sensor::getName() const { return name; }
double Sensor::getValue() const { return value; }
double Sensor::getWeight() const { return weight; }
double Sensor::getMinAllowed() const { return minAllowed; }
double Sensor::getMaxAllowed() const { return maxAllowed; }

Sensor Sensor::createTemperature(double value) {
	return Sensor("temperature", value, 0.0, 300.0, 0.5);
}

Sensor Sensor::createPressure(double value) {
	return Sensor("pressure", value, 0.0, 1000.0, 0.1);
}

Sensor Sensor::createVibration(double value) {
	return Sensor("vibration", value, 0.0, 10.0, 20.0);
}


