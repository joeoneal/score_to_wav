#include "product_aux.h"

int product(ApplicationData& app_data) {
    
    double factor1 = app_data.getDouble("Factor 1? ");
    double factor2 = app_data.getDouble("Factor 2? ");

    int exit = 0;

    if (factor1 * factor2 == 0) {
        exit = 0;
    } else if (factor1 * factor2 < 0){
        exit = 1;
    } else {
        exit = 2;
    }
    
    double prod = factor1 * factor2;
    app_data.getOutputStream() << "Product: " << prod << std::endl;
    app_data.getOutputStream() << "$ echo $?" << std::endl;
    app_data.getOutputStream() << exit << std::endl;


    return exit;
}


