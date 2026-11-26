#ifndef SOURCES_H
#define SOURCES_H

class VoltageSource
{
public:
    VoltageSource(double u = 0);
    virtual ~VoltageSource() = default;

    bool SetVoltage(double u);
    virtual double GetCurrent() const;
    virtual const char *GetName() const { return "Voltage source"; }
    double GetVoltage() const { return voltage; }

protected:
    double voltage;
};

class Circuit : public VoltageSource
{
public:
    Circuit(double u, double r);

    bool SetLoadResistance(double r);
    double GetLoadResistance() const { return loadResistance; }
    double GetCurrent() const override;
    const char *GetName() const override { return "Circuit"; }
    double GetPower() const;

private:
    double loadResistance;
};

class Battery : public VoltageSource
{
public:
    Battery(double u, double r, double c);

    double GetInternalResistance() const { return internalResistance; }
    double GetCapacity() const { return capacity; }
    double GetWorkTime(double loadCurrent) const;
    double GetShortCircuitCurrent() const;
    double GetCurrent() const override;
    const char *GetName() const override { return "Battery"; }

private:
    double internalResistance;
    double capacity;
};

#endif
