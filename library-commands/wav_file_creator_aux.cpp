#include "wav_file_creator_aux.h"
#include "audio_track_creator_aux.h"

void configure_audio_track_and_wav_file(ApplicationData& app_data){
    int samplesPerSecond = app_data.getInteger("Samples/Second: ");
    double seconds = app_data.getDouble("Seconds: ");
    int bitsPerSample = app_data.getInteger("Bits/Sample[8,16,24,32]: ");

    app_data.getAudioTrack().setSamplesPerSecond(samplesPerSecond);
    app_data.getAudioTrack().setSeconds(seconds);
    app_data.getWAVFile().setSamplesPerSecond(samplesPerSecond);
    app_data.getWAVFile().setBitsPerSample(bitsPerSample);


}


void fill_channels(ApplicationData& app_data){
    app_data.getChannels().resize(2);

    app_data.getOutputStream() << "Left Channel" << std::endl;
    fill_audio_track(app_data);
    app_data.getChannels()[0] = app_data.getAudioTrack();

    app_data.getOutputStream() << "Right Channel" << std::endl;
    fill_audio_track(app_data);
    app_data.getChannels()[1] = app_data.getAudioTrack();

    }

void save_wav_file(ApplicationData& app_data){
    std::string filename = app_data.getString("WAV filename: ");
    app_data.getWAVFile().writeFile(filename, app_data.getChannels());
}

int wav_file_creator(ApplicationData& app_data){
    std::vector<AudioTrack> audioTracks;

    configure_audio_track_and_wav_file(app_data);
    if (app_data.getAudioTrack().getSize() > 0){
        fill_channels(app_data);
        save_wav_file(app_data);
    } else {
        app_data.getOutputStream() << "Positive values expected for samples per second and seconds.\n";

    }

    return app_data.getAudioTrack().getSize();
}


void configure_audio_track(ApplicationData& app_data){
    int samplesPerSecond = app_data.getInteger("Samples/Second: ");
    double seconds = app_data.getDouble("Seconds: ");

    app_data.getAudioTrack().setSamplesPerSecond(samplesPerSecond);
    app_data.getAudioTrack().setSeconds(seconds);

}
