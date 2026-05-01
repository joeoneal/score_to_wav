#include "ApplicationData.h"
#include "score_editor_aux.h"

int main() {
    ApplicationData appData(std::cin, std::cout);
    return score_editor(appData);
}