#include <ql/settings.hpp>
#include <iostream>

using namespace QuantLib;

int main() {
    Settings::instance().evaluationDate() = Date(2, March, 2026);
    std::cout << "Evaluation date: " << Settings::instance().evaluationDate() << std::endl;
}
