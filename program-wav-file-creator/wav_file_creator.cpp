#include "ApplicationData.h"
#include "wav_file_creator_aux.h"

int main(){
    ApplicationData appData(std::cin, std::cout);
    return wav_file_creator(appData);
}