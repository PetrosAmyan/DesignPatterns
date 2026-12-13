#include <iostream>
#include <memory>
#include <string>

class Coffee {

		public:
    virtual ~Coffee() = default;

    virtual std::string description() const = 0;

    virtual double cost() const = 0;

};


class SimpleCoffee : public Coffee {

		public:
    std::string description() const override { return "Coffee"; }

    double cost() const override { return 400.0; }

};


// Every decorator is also a Coffee, so it can wrap another decorator too.
class CoffeeDecorator : public Coffee {

		public:
    explicit CoffeeDecorator(std::unique_ptr<Coffee> inner)
        : inner_(std::move(inner)) {}

		protected:
    std::unique_ptr<Coffee> inner_;

};

// Each one asks the wrapped coffee first, then adds its own part.
class MilkDecorator : public CoffeeDecorator {

		public:
    using CoffeeDecorator::CoffeeDecorator;

    std::string description() const override { return inner_->description() + " + milk"; }

    double cost() const override { return inner_->cost() + 150.0; }

};


class SugarDecorator : public CoffeeDecorator {
		public:
    using CoffeeDecorator::CoffeeDecorator;

    std::string description() const override { return inner_->description() + " + sugar"; }

    double cost() const override { return inner_->cost() + 50.0; }

};


int main() {

    std::unique_ptr<Coffee> order = std::make_unique<SimpleCoffee>();

    order = std::make_unique<MilkDecorator>(std::move(order));

    order = std::make_unique<SugarDecorator>(std::move(order));

    std::cout << order->description() << " = " << order->cost() << " AM DRAM\n";

}