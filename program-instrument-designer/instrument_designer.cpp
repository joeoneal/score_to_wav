#include "ApplicationData.h"
#include "instrument_designer_aux.h"

int main() {
    ApplicationData appData(std::cin, std::cout);
    return instrument_designer(appData);
}