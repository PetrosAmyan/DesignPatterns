#include <iostream>
#include <memory>

class TemperatureSensor {

public:

    virtual ~TemperatureSensor() = default;
    virtual double getCelsius() const = 0;
};

// Pretend this comes from some old library we can't modify.
class OldFahrenheitSensor {

public:

    double readFahrenheit() const { return 98.6; }

};

// Looks like a normal TemperatureSensor from the outside
// but just asks the old sensor and converts the value.
class FahrenheitAdapter : public TemperatureSensor {

public:

    explicit FahrenheitAdapter(std::shared_ptr<OldFahrenheitSensor> sensor)

        : sensor_(std::move(sensor)) {}

    double getCelsius() const override {

        return (sensor_->readFahrenheit() - 32.0) * 5.0 / 9.0;
    }

private:

    std::shared_ptr<OldFahrenheitSensor> sensor_;

};


void printTemperature(const TemperatureSensor& sensor) {

    std::cout << "Temperature: " << sensor.getCelsius() << " C\n";

}



int main() {

    auto oldSensor = std::make_shared<OldFahrenheitSensor>();

    FahrenheitAdapter adapter(oldSensor);

    printTemperature(adapter); // should print 37

}

