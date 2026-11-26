#include "sources.h"
#include "ui.h"

#ifdef _WIN32
#include <windows.h>
#endif

std::vector<std::string> Row(const std::string &call, const VoltageSource &source)
{
    return {source.GetName(), call, Num(source.GetVoltage()) + " V", Num(source.GetCurrent()) + " A"};
}

void ShowByReference(const VoltageSource &source, std::vector<std::vector<std::string>> &rows)
{
    rows.push_back(Row("ref.GetCurrent()", source));
}

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    SaveOutputTo("output.txt");

    std::ifstream fin("input.txt");
    if (!fin) {
        Warn("Cannot open input.txt");
        return 1;
    }

    std::string key;
    double sourceU, circuitU, circuitR, batteryU, batteryR, batteryC, newU;
    fin >> key >> sourceU;
    fin >> key >> circuitU >> circuitR;
    fin >> key >> batteryU >> batteryR >> batteryC;
    fin >> key >> newU;

    VoltageSource *sources[3];
    sources[0] = new VoltageSource(sourceU);
    sources[1] = new Circuit(circuitU, circuitR);
    sources[2] = new Battery(batteryU, batteryR, batteryC);

    const std::vector<std::string> head = {"Object", "Call", "Voltage", "Current"};

    PrintBox("<------- DYNAMIC POLYMORPHISM: GetCurrent() (VARIANT 10) ------->");

    PrintBox("Testing call through pointer VoltageSource *");
    std::vector<std::vector<std::string>> rows;
    for (VoltageSource *source : sources)
        rows.push_back(Row("ptr->GetCurrent()", *source));
    PrintTable(head, rows);

    PrintBox("Testing call through reference const VoltageSource &");
    rows.clear();
    for (VoltageSource *source : sources)
        ShowByReference(*source, rows);
    PrintTable(head, rows);

    PrintBox("Changing voltage to " + Num(newU, 0) + " V with base class method SetVoltage()");
    rows.clear();
    for (VoltageSource *source : sources) {
        source->SetVoltage(newU);
        rows.push_back(Row("ptr->GetCurrent()", *source));
    }
    PrintTable(head, rows);

    PrintBox("Formulas of GetCurrent()");
    std::cout << "Voltage source : I = 0 (no load)\n";
    std::cout << "Circuit        : I = U / R (R - load resistance)\n";
    std::cout << "Battery        : I = U / r (short circuit, r - internal resistance)\n";

    for (VoltageSource *source : sources)
        delete source;

    Done("Results saved to output.txt");
    return 0;
}
