#include "instrument_designer_aux.h"
#include "WaveformFactory.h"
#include "EnvelopeFactory.h"
#include <iomanip>
#include <sstream>
#include "instrument_test_aux.h"
#include "menu_test_aux.cpp"
#include "ActionFunctionData.h"



void listWaveformsUI(ApplicationData& app_data) {
    for(const auto&entry : app_data.getWaveforms()) {
        app_data.getOutputStream() << entry.first << " : " << entry.second->getName() << " " << entry.second->getTypeName() << " " << entry.second->getAmplitude() << std::endl;
    }
}

void addWaveformUI(ApplicationData& app_data) {
    std::string name= app_data.getString("Waveform name: ");
    std::string type = app_data.getString("Waveform type: ");
    WaveformFactory waveFac;
    std::shared_ptr<Waveform> waveform = waveFac.create(type, name);
    if (!waveform) {
        app_data.getOutputStream() << "Unable to create a waveform of type '" << type <<"'.\n";

    } else {
        app_data.getWaveforms().addWaveform(name, waveform);
        double amp = app_data.getDouble("Amplitude: ");
        waveform->setAmplitude(amp);
    }
}

void editWaveformUI(ApplicationData& app_data) {
    std::string name= app_data.getString("Waveform name: ");
    std::shared_ptr<Waveform> waveform = app_data.getWaveforms().getWaveform(name);
    if (!waveform) {
        app_data.getOutputStream() << "Unable to find a waveform with name '" << name << "'.\n";
    } else {
        double currentAmp = waveform->getAmplitude();
        std::stringstream ss;
        ss << "Amplitude(" << currentAmp << "): ";
        double amp = app_data.getDouble(ss.str());
        waveform->setAmplitude(amp);
        ss.str("");
    }

}


void listEnvelopesUI(ApplicationData& app_data) {
    for(const auto&entry : app_data.getEnvelopes()) {
        app_data.getOutputStream() << entry.first << " : " << entry.second->getName() << " " << entry.second->getTypeName() << " " << entry.second->getMaximumAmplitude() << std::endl;
    }
}

void addEnvelopeUI(ApplicationData& app_data) {
    std::string name = app_data.getString("Envelope name: ");
    std::string type = app_data.getString("Envelope type: ");
    EnvelopeFactory envFac;
    std::shared_ptr<Envelope> envelope = envFac.create(type, name);
    app_data.getEnvelopes().addEnvelope(name, envelope);
    if (!envelope) {
        app_data.getOutputStream() << "Unable to create an envelope of type '" << type << "'.\n";
    } else {
        double maxAmp = app_data.getDouble("Maximum amplitude: ");
        double attackSeconds = app_data.getDouble("Attack seconds: ");
        envelope->setMaximumAmplitude(maxAmp);

        if (type == "ADSR") {
            std::shared_ptr<ADSREnvelope> adsr = std::dynamic_pointer_cast<ADSREnvelope>(envelope);
            double decaySeconds = app_data.getDouble("Decay seconds: ");
            double sustainAmplitude = app_data.getDouble("Sustain amplitude: ");
            double releaseSeconds = app_data.getDouble("Release seconds: ");
            adsr->setAttackSeconds(attackSeconds);
            adsr->setDecaySeconds(decaySeconds);
            adsr->setSustainAmplitude(sustainAmplitude);
            adsr->setReleaseSeconds(releaseSeconds);

        }

        if (type == "AD") {
            std::shared_ptr<ADEnvelope> ad = std::dynamic_pointer_cast<ADEnvelope>(envelope);
            ad->setAttackSeconds(attackSeconds);

        }

        if (type == "ADR") {
            std::shared_ptr<ADREnvelope> adr = std::dynamic_pointer_cast<ADREnvelope>(envelope);
            double sustainAmplitude = app_data.getDouble("Sustain amplitude: ");
            double releaseSeconds = app_data.getDouble("Release seconds: ");
            adr->setAttackSeconds(attackSeconds);
            adr->setSustainAmplitude(sustainAmplitude);
            adr->setReleaseSeconds(releaseSeconds);
        }
    }
}

void editEnvelopeUI(ApplicationData& app_data) {
    std::string name = app_data.getString("Envelope name: ");
    std::shared_ptr<Envelope> envelope = app_data.getEnvelopes().getEnvelope(name);
    if (!envelope) {
        app_data.getOutputStream() << "Unable to find an envelope with name '" << name << "'.\n";

    } else {
        std::string type = envelope->getTypeName();
        if (type == "ADSR") {
            std::shared_ptr<ADSREnvelope> adsr = std::dynamic_pointer_cast<ADSREnvelope>(envelope);
            double ampNow = adsr->getMaximumAmplitude();
            double attackNow = adsr->getAttackSeconds();
            double decayNow = adsr->getDecaySeconds();
            double sustainNow = adsr->getSustainAmplitude();
            double releaseNow = adsr->getReleaseSeconds();
            std::stringstream stringy;

            stringy << "Maximum amplitude(" << ampNow << "): ";
            double amp = app_data.getDouble(stringy.str());
            stringy.str("");

            stringy << "Attack seconds(" << attackNow << "): ";
            double attack = app_data.getDouble(stringy.str());
            stringy.str("");

            stringy << "Decay seconds(" << decayNow << "): ";
            double decay = app_data.getDouble(stringy.str());
            stringy.str("");

            stringy << "Sustain amplitude(" << sustainNow << "): ";
            double sustain = app_data.getDouble(stringy.str());
            stringy.str("");

            stringy << "Release seconds(" << releaseNow << "): ";
            double release = app_data.getDouble(stringy.str());
            stringy.str("");

            adsr->setMaximumAmplitude(amp);
            adsr->setAttackSeconds(attack);
            adsr->setDecaySeconds(decay);
            adsr->setSustainAmplitude(sustain);
            adsr->setReleaseSeconds(release);
        } else if (type == "AD") {
            std::shared_ptr<ADEnvelope> ad = std::dynamic_pointer_cast<ADEnvelope>(envelope);
            double ampNow = ad->getMaximumAmplitude();
            double attackNow = ad->getAttackSeconds();

            std::stringstream stringy;

            stringy << "Maximum amplitude(" << ampNow << "): ";
            double amp = app_data.getDouble(stringy.str());
            stringy.str("");

            stringy << "Attack seconds(" << attackNow << "): ";
            double attack = app_data.getDouble(stringy.str());
            stringy.str("");

            ad->setMaximumAmplitude(amp);
            ad->setAttackSeconds(attack);
        } else if (type == "ADR") {
            std::shared_ptr<ADREnvelope> adr = std::dynamic_pointer_cast<ADREnvelope>(envelope);
            double ampNow = adr->getMaximumAmplitude();
            double attackNow = adr->getAttackSeconds();
            double sustainNow = adr->getSustainAmplitude();
            double releaseNow = adr->getReleaseSeconds();

            std::stringstream stringy;

            stringy << "Maximum amplitude(" << ampNow << "): ";
            double amp = app_data.getDouble(stringy.str());
            stringy.str("");

            stringy << "Attack seconds(" << attackNow << "): ";
            double attack = app_data.getDouble(stringy.str());
            stringy.str("");

            stringy << "Sustain amplitude(" << sustainNow << "): ";
            double sustain = app_data.getDouble(stringy.str());
            stringy.str("");

            stringy << "Release seconds(" << releaseNow << "): ";
            double release = app_data.getDouble(stringy.str());
            stringy.str("");

            adr->setMaximumAmplitude(amp);
            adr->setAttackSeconds(attack);
            adr->setSustainAmplitude(sustain);
            adr->setReleaseSeconds(release);
        }
    }
}

void listInstrumentsUI(ApplicationData& app_data) {
    for(const auto&entry : app_data.getInstrumentarium()) {
        app_data.getOutputStream() << entry.first << " : " << entry.second->getWaveform()->getName() << " " << entry.second->getEnvelope()->getName() << std::endl;
    }
}

void addInstrumentUI(ApplicationData& app_data) {
    std::string name = app_data.getString("Instrument name: ");
    std::string wName = app_data.getString("Waveform name: ");
    std::string eName = app_data.getString("Envelope name: ");
    std::shared_ptr<Waveform> waveform = app_data.getWaveforms().getWaveform(wName);
    std::shared_ptr<Envelope> envelope = app_data.getEnvelopes().getEnvelope(eName);


    if (!waveform) {
        app_data.getOutputStream() << wName << " does not name a waveform in this application.\n";
    } else if (!envelope) {
        app_data.getOutputStream() << eName << " does not name an envelope in this application.\n";
    } else {
        std::shared_ptr<Instrument> instrument = std::make_shared<Instrument>(name, waveform, envelope);
        app_data.getInstrumentarium().addInstrument(name, instrument);
    }
}

void editInstrumentUI(ApplicationData& app_data) {
    std::string iName = app_data.getString("Instrument name: ");
    std::string wName = app_data.getString("Waveform name: ");
    std::string eName = app_data.getString("Envelope name: ");
    std::shared_ptr<Waveform> waveform = app_data.getWaveforms().getWaveform(wName);
    std::shared_ptr<Envelope> envelope = app_data.getEnvelopes().getEnvelope(eName);
    std::shared_ptr<Instrument> instrument = app_data.getInstrumentarium().getInstrument(iName);

    if (!waveform) {
        app_data.getOutputStream() << wName << " does not name a waveform in this application.\n";
 
    } else if (!envelope) {
        app_data.getOutputStream() << eName << " does not name an envelope in this application.\n";
    } else if (!instrument) {
        app_data.getOutputStream() << iName << " does not name an instrument in this application.\n";
    } else {
        instrument->setWaveform(waveform);
        instrument->setEnvelope(envelope);
    }
}

void put_frequency_in_register(ApplicationData& app_data) {
    double frequency = app_data.getDouble("Frequency: ");
    app_data.setDoubleRegister(0, frequency);
}

void recordInstrumentNoteUI(ApplicationData& app_data) {
    std::string iName = app_data.getString("Instrument name: ");
    std::shared_ptr<Instrument> instrument = app_data.getInstrumentarium().getInstrument(iName);
    
    put_frequency_in_register(app_data);
    fill_audio_track_from_instrument(app_data, instrument);
    app_data.getChannels().resize(2); 
    for (int i = 0; i < 2; i++){
        app_data.getChannels()[i] = app_data.getAudioTrack();
    }
    save_wav_file(app_data);

}

int register_instrument_designer_commands(ApplicationData& app_data) {
    register_menu_test_commands(app_data);
    app_data.addAction(ActionFunctionData("list-waveforms", listWaveformsUI, "List waveforms in the inventory."));
    app_data.addAction(ActionFunctionData("add-waveform", addWaveformUI, "Add waveform to the inventory."));
    app_data.addAction(ActionFunctionData("edit-waveform", editWaveformUI, "Edit waveform in the inventory."));
    app_data.addAction(ActionFunctionData("list-envelopes", listEnvelopesUI, "List envelopes in the inventory."));
    app_data.addAction(ActionFunctionData("add-envelope", addEnvelopeUI, "Add envelope to the inventory."));
    app_data.addAction(ActionFunctionData("edit-envelope", editEnvelopeUI, "Edit envelope in the inventory."));
    app_data.addAction(ActionFunctionData("list-instruments", listInstrumentsUI, "List instruments in the inventory."));
    app_data.addAction(ActionFunctionData("add-instrument", addInstrumentUI, "Add instrument to the inventory."));
    app_data.addAction(ActionFunctionData("edit-instrument", editInstrumentUI, "Edit instrument in the inventory."));
    app_data.addAction(ActionFunctionData("record-instrument-note", recordInstrumentNoteUI, "Record a note for an instrument to a WAV file."));
    app_data.addAction(ActionFunctionData("configure-audio-track-and-wav-file", configure_audio_track_and_wav_file, "Configure meta data for the audio track and WAV file."));
    
    return 0;
}

int instrument_designer(ApplicationData& app_data) {
    register_instrument_designer_commands(app_data);
    app_data.mainLoop();
    return 0;
}