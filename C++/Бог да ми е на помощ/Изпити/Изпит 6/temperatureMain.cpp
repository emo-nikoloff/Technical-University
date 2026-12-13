#include <iostream>

using namespace std;

class Fahrenheit
{
protected:
    double temperature;

public:
    Fahrenheit(double temperature)
        : temperature(temperature)
    {
    }

    double getFahrenheit() const
    {
        return temperature;
    }

    virtual double convert() const = 0;

    virtual ~Fahrenheit() = default;
};

class Celsius : public Fahrenheit
{
public:
    Celsius(double temperature)
        : Fahrenheit(temperature)
    {
    }

    double convert() const override
    {
        return 5.0 / 9.0 * (temperature - 32);
    }
};

int main()
{
    Celsius temperature(100);
    Fahrenheit &fahrenheit = temperature;

    cout << "Fahrenheit: " << fahrenheit.getFahrenheit() << " F" << '\n';
    cout << "Celsius: " << fahrenheit.convert() << " C" << '\n';
}
