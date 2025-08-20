#include "Machine.h"

namespace {
	void ensureWithinRange(const Sensor &sensor) {
		double v = sensor.getValue();
		if (v < sensor.getMinAllowed() || v > sensor.getMaxAllowed()) {
			throw std::out_of_range(sensor.getName() + " value out of allowed range");
		}
	}
}

Machine::Machine(int machineId,
	const Sensor &temperature,
	const Sensor &pressure,
	const Sensor &vibration,
	double alertThreshold)
	: id(machineId), temperature(temperature), pressure(pressure), vibration(vibration), alertThreshold(alertThreshold) {
	if (alertThreshold < 0.0 || alertThreshold > 100.0) {
		throw std::invalid_argument("alertThreshold must be between 0 and 100");
	}
	ensureWithinRange(this->temperature);
	ensureWithinRange(this->pressure);
	ensureWithinRange(this->vibration);
}

int Machine::getId() const { return id; }

double Machine::computeHealth() const {
	// Health starts at 100 and deducts weighted sensor contributions
	double deduction =
		this->temperature.getValue() * this->temperature.getWeight() +
		this->pressure.getValue() * this->pressure.getWeight() +
		this->vibration.getValue() * this->vibration.getWeight();
	double health = 100.0 - deduction;
	if (health < 0.0) health = 0.0;
	if (health > 100.0) health = 100.0;
	return health;
}

bool Machine::isAlert() const {
	return computeHealth() < alertThreshold;
}


