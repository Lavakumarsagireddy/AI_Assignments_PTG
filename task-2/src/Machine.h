#pragma once

#include <string>
#include <stdexcept>
#include "Sensor.h"

class Machine {
public:
	Machine(int machineId,
		const Sensor &temperature,
		const Sensor &pressure,
		const Sensor &vibration,
		double alertThreshold = 50.0);

	int getId() const;
	double computeHealth() const;
	bool isAlert() const;

private:
	int id;
	Sensor temperature;
	Sensor pressure;
	Sensor vibration;
	double alertThreshold;
};


