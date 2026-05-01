#include "ApplicationData.h"
#include "menu_test_aux.h"

int main () {
    ApplicationData appData(std::cin, std::cout);
    return menu_test(appData);
}