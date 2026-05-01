#include "WavWriter.h"

WavWriter::WavWriter() {}

WavWriter::~WavWriter() {}

void WavWriter::writeWavFromScore(const MusicalScore& score, const int samples_per_second, const int bits_per_sample, const std::string& wav_filename) const {
    
    std::vector<AudioTrack> tracks;
    score.renderWavChannels(samples_per_second, tracks);
    WAVFile temp(samples_per_second, bits_per_sample);

    for (AudioTrack& track : tracks) {
        temp.writeFile(wav_filename, tracks);
    }

}