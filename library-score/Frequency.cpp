#include "Frequency.h"
#include <cmath>


double Frequency::trt = pow(2.0, (1.0 / 12.0));

std::map<std::string, double> Frequency::smFrequencies = generateFrequencies();

double Frequency::getFrequency(const std::string& note) {
    for(auto it = smFrequencies.begin(); it != smFrequencies.end(); it++){
        if (it->first == note) {
            return it->second;
        }
    }
    return 0.0;
}

double Frequency::computeFactor(const unsigned int& octaves, const unsigned int& keys) {
    return pow(2.0, static_cast<double>(octaves)) * pow(trt, static_cast<double>(keys));
}

double Frequency::moveLeft(const double& frequency, const unsigned int& octaves, const unsigned int& keys) {
    return frequency / computeFactor(octaves, keys);
}

double Frequency::moveRight(const double& frequency, const unsigned int& octaves, const unsigned int& keys) {
    return frequency *  computeFactor(octaves, keys);
}

std::map<std::string, double> Frequency::generateFrequencies() {
    std::map<std::string, double> freqMap;

    double c0 = moveLeft(440.0, 4, 9); 

    for (unsigned int octave = 0; octave <= 9; ++octave) {
        for (unsigned int key = 0; key < 12; ++key) {
            double freq = moveRight(c0, octave, key);
            std::string baseName;
            std::string altName;

            switch (key) {
                case 0: baseName = "C"; break;
                case 1: baseName = "C#"; altName = "Db"; break;
                case 2: baseName = "D"; break;
                case 3: baseName = "D#"; altName = "Eb"; break;
                case 4: baseName = "E"; break;
                case 5: baseName = "F"; break;
                case 6: baseName = "F#"; altName = "Gb"; break;
                case 7: baseName = "G"; break;
                case 8: baseName = "G#"; altName = "Ab"; break;
                case 9: baseName = "A"; break;
                case 10: baseName = "A#"; altName = "Bb"; break;
                case 11: baseName = "B"; break;
            }

            freqMap[baseName + std::to_string(octave)] = freq;
            if (!altName.empty()) {
                freqMap[altName + std::to_string(octave)] = freq;
            }
        }
    }

    return freqMap;
}

