#include "SquareWaveform.h"

SquareWaveform::SquareWaveform(const std::string& name) : Waveform(name, "square") {}
SquareWaveform::~SquareWaveform(){}
double SquareWaveform::generateOneSample(const double frequency, const int sample_number, const double samples_per_second) const{
    double cycle = computeSampleCyclePosition(frequency, sample_number, samples_per_second);
    double amplitude = getAmplitude();
    if (cycle < 0.50) {
        return amplitude;
    } else {
        return - amplitude;
    }
}