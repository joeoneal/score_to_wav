#include "difference_aux.h"

int difference(ApplicationData& app_data){
    double min = app_data.getDouble("Minuend? ");
    double sub = app_data.getDouble("Subrahend? ");

    if (min - sub == 0) {
        return 0;
    } else if (min - sub < 0){
        return 1;
    } else {
        return 2;
    }

}
