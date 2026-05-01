#include "ScoreReader.h"


ScoreReader::ScoreReader() {}

ScoreReader::~ScoreReader() {}


void ScoreReader::readScore(std::istream& input_stream, MusicalScore& score) const {
    std::string word;
    double beatsPerBar;
    double beatValue;
    double bpm;
    input_stream >> word;

    if(word != "SCORE") {
        // std::cout << "first word of file not score\n";
        return;
    }
    
    while(word != "SCORE-END" && !input_stream.eof()) {
        input_stream >> word;
        if(word == "WAVEFORM") {
            readWaveform(input_stream, score);
        }
        if(word == "ENVELOPE") {
            readEnvelope(input_stream, score);
        }
        if(word == "INSTRUMENT") {
            readInstrument(input_stream, score);
        }
        if (word == "TIME-SIGNATURE") {
            input_stream >> beatsPerBar;
            input_stream >> beatValue;
            score.getTimeSignature().setBeatsPerBar(beatsPerBar);
            score.getTimeSignature().setBeatValue(beatValue);
        }
        if (word == "TEMPO") {
            input_stream >> bpm;
            score.setTempo(bpm);
        }
        if (word == "STAFF") {
            MusicalStaff staff;
            readStaff(input_stream, score, staff);
            score.getStaves().addStaff(staff.getName(), staff);
        }
    }

    if(word != "SCORE-END" && input_stream.eof()) {
        // std::cout << "SCORE-END not detected\n";
        return;
    }

    return;
}

std::shared_ptr<Waveform> ScoreReader::readWaveform(std::istream& input_stream, MusicalScore& score) const {
    std::string word;
    std::string name, type;
    double amplitude = -1.0;

    input_stream >> name;
    input_stream >> type;
    if (input_stream.fail()) {
        return nullptr;
    }

    std::shared_ptr<Waveform> existingWaveform = score.getWaveforms().getWaveform(name);
    if (existingWaveform != nullptr) {
        while (word != "WAVEFORM-END" && !input_stream.eof()) {
            input_stream >> word;
        }
        return existingWaveform;
    }

    while (word != "WAVEFORM-END" && !input_stream.eof()) {
        input_stream >> word;
        if(word == "AMPLITUDE") {
            input_stream >> amplitude;
            if (input_stream.fail()) {
                return nullptr;
            }
        } else if(word == "WAVEFORM-END") {
            break;
        } else {
            return nullptr;
        }
    }

    if (word != "WAVEFORM-END") {
        return nullptr;
    }

    std::shared_ptr<Waveform> waveform = WaveformFactory::create(type, name);
    if (!waveform) {
        return nullptr;
    }
    waveform -> setAmplitude(amplitude);
    score.getWaveforms().addWaveform(name, waveform);
    return waveform;
}

std::shared_ptr<Envelope> ScoreReader::readEnvelope(std::istream& is, MusicalScore& score) const {
    std::string word;
    std::string name, type;
    is >> name;
    is >> type;
    if (is.fail()) {
        return nullptr;
    }

    double maxAmplitude = -1.0;
    double attackSec = -1.0;
    double decaySec = -1.0;
    double sustainAmp = -1.0;
    double releaseSec = -1.0;

    std::shared_ptr<Envelope> exists = score.getEnvelopes().getEnvelope(name);
    if (exists != nullptr) {
        while(word != "ENVELOPE-END" && !is.eof()) {
            is >> word;
        }
        return exists;
    }

    while(word != "ENVELOPE-END" && !is.eof()) {
        is >> word; // here

        if (word == "ENVELOPE-END") {
            break;
        }

        if (type == "ADSR") {
            if (word == "MAXIMUM-AMPLITUDE") {
                is >> maxAmplitude;
                if (is.fail()) {
                    return nullptr;  
                }
            } else if (word == "ATTACK-SECONDS") {
                is >> attackSec;
                if (is.fail()) {
                    return nullptr; 
                }
            } else if (word == "DECAY-SECONDS") {
                is >> decaySec;
                if (is.fail()) {
                    return nullptr; 
                }
            } else if (word == "SUSTAIN-AMPLITUDE") {
                is >> sustainAmp;
                if (is.fail()) {
                    return nullptr; 
                }
            } else if (word == "RELEASE-SECONDS") {
                is >> releaseSec;
                if (is.fail()) {
                    return nullptr; 
                }
            } else {
                return nullptr;
            }
        } else if (type == "AD") {
            if (word == "MAXIMUM-AMPLITUDE") {
                is >> maxAmplitude;
                if (is.fail()) {
                    return nullptr;
                }
            } else if (word == "ATTACK-SECONDS") {
                is >> attackSec;
                if (is.fail()) {
                    return nullptr;
                }
            } else {
                return nullptr;
            }
        } else {
            return nullptr;
        }
    }

    if (word != "ENVELOPE-END") {
        return nullptr;
    }

    std::shared_ptr<Envelope> env = EnvelopeFactory::create(type, name);
    if (!env) {
        return nullptr;
    }

    env -> setTypeName(type);
    if (maxAmplitude >= 0.0) env -> setMaximumAmplitude(maxAmplitude);

    if (type == "ADSR") {
        auto adsr = std::dynamic_pointer_cast<ADSREnvelope>(env);
        if (attackSec >= 0.0) adsr->setAttackSeconds(attackSec);
        if (decaySec >= 0.0) adsr->setDecaySeconds(decaySec);
        if (sustainAmp >= 0.0) adsr->setSustainAmplitude(sustainAmp);
        if (releaseSec >= 0.0) adsr->setReleaseSeconds(releaseSec);
    } else if (type == "AD") {
        auto ad = std::dynamic_pointer_cast<ADEnvelope>(env);
        if (attackSec >= 0.0) ad->setAttackSeconds(attackSec);
        if (decaySec >= 0.0) ad->setDecaySeconds(decaySec);
        
    }

score.getEnvelopes().addEnvelope(name, env);
return env;

}

std::shared_ptr<Instrument> ScoreReader::readInstrument(std::istream& is, MusicalScore& score) const {
    std::string word;
    std::string name;
    is >> name;
    is >> word;

    // std::cout << "word is: " << word << std::endl;
    // std::cout << "name is: " << name << std:: endl;

    if (is.fail()) {
        return nullptr;
    }

    std::shared_ptr<Instrument> exists = score.getInstrumentarium().getInstrument(name);
    if (exists != nullptr) {
        while(word != "INSTRUMENT-END" && !is.eof()){
            is >> word;
        }
        return exists;
    }

    std::shared_ptr<Waveform> waveform = nullptr;
    std::shared_ptr<Envelope> envelope = nullptr;

    while (word != "INSTRUMENT-END" && !is.eof()) {
        if (word == "WAVEFORM") {
             waveform = readWaveform(is, score);
        } else if (word == "ENVELOPE") {
             envelope = readEnvelope(is, score);
        } else {
            return nullptr;
        }
        is >> word;
    }

    if (word != "INSTRUMENT-END") {
        return nullptr;
    }

    std::shared_ptr<Instrument> instrument = std::make_shared<Instrument>(name, waveform, envelope);
    score.getInstrumentarium().addInstrument(name, instrument);
    return instrument;

}

void ScoreReader::readStaff(std::istream& is, MusicalScore& score, MusicalStaff& staff) const {
    std::string staffName;
    std::string instrumentName;
    std::string word;

    // std::cout << "staff is: " << staffName << std::endl;
    // std::cout << "instrument is: " << instrumentName << std:: endl;

    is >> staffName;
    is >> instrumentName;

    if (is.fail()) {
        return;
    }

    std::shared_ptr<Instrument> instrument = score.getInstrumentarium().getInstrument(instrumentName);
    
    if(!instrument) {
        return;
    }

    staff.setInstrument(instrument);
    staff.setName(staffName);

    while (word != "STAFF-END" && !is.eof()) {
        is >> word;
        double start;
        if (word != "STAFF-END") {
            start = std::stod(word);
        } else {
            return;
        }
        is >> word;
        Note note;
        note.set(word);

        StaffNote staffNote(note, start);
        staff.addNote(staffNote);
    }

    

    
}


