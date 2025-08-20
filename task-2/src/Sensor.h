#pragma once

#include <string>
#include <stdexcept>

class Sensor {
public:
	enum class Type {
		Temperature,
		Pressure,
		Vibration
	};

	Sensor(const std::string &name,
		double value,
		double minAllowed,
		double maxAllowed,
		double weight);

	const std::string &getName() const;
	double getValue() const;
	double getWeight() const;
	double getMinAllowed() const;
	double getMaxAllowed() const;

	static Sensor createTemperature(double value);
	static Sensor createPressure(double value);
	static Sensor createVibration(double value);

private:
	std::string name;
	double value;
	double minAllowed;
	double maxAllowed;
	double weight; // contribution coefficient to health deduction
};


