//  #include <iostream>
#include "ApplicationData.h"
#include "audio_track_creator_aux.h"


int main(){
    ApplicationData appData(std::cin, std::cout);
    return audio_track_creator(appData);
}