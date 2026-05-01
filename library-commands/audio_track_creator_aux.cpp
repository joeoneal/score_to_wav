#include "audio_track_creator_aux.h"
#include <iostream>
#include <limits>
#include <cmath>

void rampup_fill_audio_track(ApplicationData& app_data){
    int size = app_data.getAudioTrack().getSize();

    for (int i = 0; i < size; i++) {
        double amplitude = static_cast<double>(i) / (size - 1);
        app_data.getAudioTrack().setValue(i, amplitude);
    }
}

void rampdown_fill_audio_track(ApplicationData& app_data) {
    int size = app_data.getAudioTrack().getSize();

    for (int i = 0; i < size; i++) {
        double amplitude = 1.0 - static_cast<double>(i) / (size - 1);
        app_data.getAudioTrack().setValue(i, amplitude);
    }

}

void display_audio_track(ApplicationData& app_data){
    int size = app_data.getAudioTrack().getSize();

    app_data.getOutputStream() << "\n" << "sample_number,amplitude\n";\

    for (int i = 0; i < size; i++) {
        double value = app_data.getAudioTrack().getValue(i);
        app_data.getOutputStream() << i << "," << value << "\n";
    }


}

void fill_audio_track(ApplicationData& app_data) {
    std:: string inp = app_data.getString("Fill style: ");
    if (inp == "rampup") {
        rampup_fill_audio_track(app_data);
    } else if (inp == "rampdown") {
        rampdown_fill_audio_track(app_data);
    } else if (inp == "sine") {
        double frequency = app_data.getDouble("Frequency: ");
        app_data.setDoubleRegister(0, frequency);
        sine_fill_audio_track(app_data);
    } else if (inp == "sawtooth") {
        double frequency = app_data.getDouble("Frequency: ");
        app_data.setDoubleRegister(0, frequency);
        sawtooth_fill_audio_track(app_data);
    } else if (inp == "tangent") {
        double frequency = app_data.getDouble("Frequency: ");
        app_data.setDoubleRegister(0, frequency);
        tangent_fill_audio_track(app_data);
    } else {
        app_data.getOutputStream() << "Fill style '" << inp << "' is not allowed.\n";
    }
}

int audio_track_creator(ApplicationData& app_data){
    int samplesPerSecond = app_data.getInteger("Samples/Second: ");
    double seconds = app_data.getDouble("Seconds: ");

    if (samplesPerSecond > 0 && seconds > 0) {
        app_data.getAudioTrack().setSamplesPerSecond(samplesPerSecond);
        app_data.getAudioTrack().setSeconds(seconds);

        fill_audio_track(app_data);
        display_audio_track(app_data);


    } else {
        app_data.getOutputStream() << "Positive values expected for samples per second and seconds.\n";
    }
        return app_data.getAudioTrack().getSize();
}

//Audio Track Creator 2 func

void sine_fill_audio_track(ApplicationData& app_data){
    double frequency = app_data.getDoubleRegister(0);
    int size = app_data.getAudioTrack().getSize();
    int samples_per_second = app_data.getAudioTrack().getSamplesPerSecond();

    for (int i = 0; i < size; i++){
        double angle = (6.28 * i * frequency) / samples_per_second;
        double amplitude = std::sin(angle);
        app_data.getAudioTrack().setValue(i, amplitude);
    }

}

void sawtooth_fill_audio_track(ApplicationData& app_data){
    double frequency = app_data.getDoubleRegister(0);
    int size = app_data.getAudioTrack().getSize();
    int samples_per_second = app_data.getAudioTrack().getSamplesPerSecond();
    int cycle_size = samples_per_second / frequency;

    for (int i = 0; i < size; i++){
        int j = i % cycle_size;
        double amplitude = -1.0 + (2.0 * j) / (cycle_size - 1);
        app_data.getAudioTrack().setValue(i, amplitude);
    }

}

void tangent_fill_audio_track(ApplicationData& app_data) {
    
    double frequency = app_data.getDoubleRegister(0);
    int size = app_data.getAudioTrack().getSize();
    int samples_per_second = app_data.getAudioTrack().getSamplesPerSecond();

    
    for (int i = 0; i < size; i++){
        double angle = (6.28 * i * frequency) / samples_per_second;
        double amplitude = std::tan(angle);
        if (amplitude > 1) {
            amplitude = 1;
        } else if (amplitude < -1) {
            amplitude = -1;
        }
        app_data.getAudioTrack().setValue(i, amplitude);
    }
}
