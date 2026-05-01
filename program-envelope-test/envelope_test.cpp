#include "ApplicationData.h"
#include "envelope_test_aux.h"

int main() {
    ApplicationData appData(std::cin, std::cout);
    return envelope_test(appData);
}