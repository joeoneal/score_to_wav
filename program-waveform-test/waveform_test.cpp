#include "ApplicationData.h"
#include "waveform_test_aux.h"

int main() {
    ApplicationData appData(std::cin, std::cout);
    return waveform_test(appData);
}