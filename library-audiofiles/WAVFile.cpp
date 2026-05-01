#include "WAVFile.h"

WAVFile::WAVFile(int samples_per_second, int bits_per_sample):samplesPerSecond(0), bitsPerSample(0) {
    setSamplesPerSecond(samples_per_second);
    setBitsPerSample(bits_per_sample);
}

int WAVFile::getSamplesPerSecond() const{
    return samplesPerSecond;
}

int WAVFile::getBitsPerSample() const{
    return bitsPerSample;
}

void WAVFile::setSamplesPerSecond(const int samples_per_second){
    if (samples_per_second >= 1) {
        samplesPerSecond = samples_per_second;
    }
}

void WAVFile::setBitsPerSample(const int bits_per_sample){
    if (bits_per_sample % 8 == 0 && bits_per_sample > 0 && bits_per_sample <= 32) {
        bitsPerSample = bits_per_sample;
    }
}

// WAVFile 2 methods

void WAVFile::writeFile(const std::string& filename, const std::vector<AudioTrack>& tracks){
    std::ofstream output_stream;
    open(filename, output_stream);
    writeFile(output_stream, tracks);
    close(output_stream);
}

void WAVFile::writeFile(std::ostream& output_stream, const std::vector<AudioTrack>& tracks){
    dataSubchunkPosition = 0;
    writeRIFFHeader(output_stream);
    writeFMTSubchunk(output_stream);
    writeDataSubchunkHeader(output_stream);
    writeTracks(output_stream, tracks);
    writeSizes(output_stream);
}

void WAVFile::open(const std::string& filename, std::ofstream& output_stream){
    output_stream.open(filename, std::ios::binary);
}

void WAVFile::writeRIFFHeader(std::ostream& output_stream){
    output_stream.write("RIFF", 4);
    int chunk_size = 0;
    output_stream.write(reinterpret_cast<char*>(&chunk_size), 4);
    output_stream.write("WAVE", 4);
}

void WAVFile::writeFMTSubchunk(std::ostream& output_stream){
    output_stream.write("fmt ", 4);
    int subchunkSize = 16;
    int audioFormat = 1;
    int numChannels = 2;
    int sampleRate = samplesPerSecond;
    int byteRate = sampleRate * numChannels * (bitsPerSample/8);
    int blockAlign = numChannels * (bitsPerSample/8);

    output_stream.write(reinterpret_cast<char*>(&subchunkSize), 4);
    output_stream.write(reinterpret_cast<char*>(&audioFormat), 2);
    output_stream.write(reinterpret_cast<char*>(&numChannels), 2);
    output_stream.write(reinterpret_cast<char*>(&sampleRate), 4);
    output_stream.write(reinterpret_cast<char*>(&byteRate), 4);
    output_stream.write(reinterpret_cast<char*>(&blockAlign), 2);
    output_stream.write(reinterpret_cast<char*>(&bitsPerSample), 2);

}

void WAVFile::writeDataSubchunkHeader(std::ostream& output_stream){
    output_stream.write("data", 4);
    int subchunkSize = 0;
    dataSubchunkPosition = output_stream.tellp();
    output_stream.write(reinterpret_cast<char*>(&subchunkSize), 4);
}

void WAVFile::writeOneTrackData(std::ostream& output_stream, const double track_data, int maximum_amplitude, int bytes_per_sample){
    int value = static_cast<int>(track_data * maximum_amplitude);
    little_endian_io::write_word(output_stream, value, bytes_per_sample);
}

void WAVFile::writeTracks(std::ostream& output_stream, const std::vector<AudioTrack>& tracks){
    if (tracks.size() != 2 || tracks[0].getSize() != tracks[1].getSize()) return;
    int bytesPerSample = bitsPerSample / 8;
    int maxAmplitude = (1 << (bitsPerSample - 1)) - 1;

    int trackSize = tracks[0].getSize();

    for (int i = 0; i < trackSize; i++){
        writeOneTrackData(output_stream, tracks[0].getValue(i), maxAmplitude, bytesPerSample);
        writeOneTrackData(output_stream, tracks[1].getValue(i), maxAmplitude, bytesPerSample);
    }
}

void WAVFile::writeSizes(std::ostream& output_stream){
    int currentStreamPosition = output_stream.tellp();
    // assuming that the current stream position is at the end of the file according to the instructions
    int fileSize = currentStreamPosition - 8;
    int subchunkSize = currentStreamPosition - dataSubchunkPosition - 4;

    output_stream.seekp(4);
    little_endian_io::write_4_bytes(output_stream, fileSize);
    output_stream.seekp(dataSubchunkPosition);
    little_endian_io::write_4_bytes(output_stream, subchunkSize);
}

void WAVFile::close(std::ofstream& output_stream){
    if (output_stream.is_open()) {
        output_stream.close();
    }
}
