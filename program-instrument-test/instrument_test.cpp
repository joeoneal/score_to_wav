#include "ApplicationData.h"
#include "instrument_test_aux.h"

int main() {
    ApplicationData appData(std::cin, std::cout);
    return instrument_test(appData);
}