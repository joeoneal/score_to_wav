#include "score_editor_aux.h"
#include <sstream>
#include <fstream>
#include <memory>

void listScoreWaveformsUI(ApplicationData& app) {
    Waveforms& waveforms = app.getScore().getWaveforms();

    for(auto it = waveforms.begin(); it != waveforms.end(); it++) {
        std::string name = it->first;
        std::shared_ptr<Waveform> waveform = it->second;

        app.getOutputStream() << name << " : " << waveform->getName() << " " << waveform->getTypeName() << " " << waveform->getAmplitude() << std::endl;
    }
}

// Choice? score-add-waveform
// Waveform name: sin1
// Waveform type: sine
// Amplitude: 0.80

void addScoreWaveformUI(ApplicationData& app) {
    std::string name = app.getString("Waveform name: ");
    std::string type = app.getString("Waveform type: ");
    if (type != "sine" && type != "square") {
        app.getOutputStream() << "Unable to create a waveform of type '" << type << "'." << std::endl;
        return;
    }
    double amp = app.getDouble("Amplitude: ");

    std::shared_ptr<Waveform> waveform = WaveformFactory::create(type, name);

    if(!waveform) {
        app.getOutputStream() << "Error creating waveform" << std::endl;
    }

    waveform->setAmplitude(amp);

    app.getScore().getWaveforms().addWaveform(name, waveform);

    
}

void editScoreWaveformUI(ApplicationData& app) {
    std::string name = app.getString("Waveform name: ");

    Waveforms& waveforms = app.getScore().getWaveforms();
    std::shared_ptr<Waveform> singleWaveform = waveforms.getWaveform(name);

    if(!singleWaveform) {
        app.getOutputStream() << "Unable to find a waveform with name '" << name << "'." << std::endl;
        return;
    }

    double oldAmplitude = singleWaveform->getAmplitude();
    std::stringstream ss;

    ss << "Amplitude(" << oldAmplitude << "): ";
    double newAmplitude = app.getDouble(ss.str());
    ss.str("");
    singleWaveform->setAmplitude(newAmplitude);
}

int register_score_editor_commands(ApplicationData& app_data){
    register_menu_test_commands(app_data);    
    app_data.addAction(ActionFunctionData("score-add-waveform", addScoreWaveformUI, "Add waveform to the score.", 0));
    app_data.addAction(ActionFunctionData("score-edit-waveform", editScoreWaveformUI, "Edit waveform in the score.", 0));
    app_data.addAction(ActionFunctionData("score-list-waveforms", listScoreWaveformsUI, "List waveforms in the score.", 0));

    app_data.addAction(ActionFunctionData("score-read", readScoreUI, "Read score from file.", 0));
    app_data.addAction(ActionFunctionData("score-list-envelopes", listScoreEnvelopesUI, "List envelopes in the score.", 0));
    app_data.addAction(ActionFunctionData("score-add-envelope", addScoreEnvelopeUI, "Add envelope to the score.", 0));
    app_data.addAction(ActionFunctionData("score-edit-envelope", editScoreEnvelopeUI, "Edit envelope in the score.", 0));

    app_data.addAction(ActionFunctionData("score-write", writeScoreUI, "Write score to score file.", 0));
    app_data.addAction(ActionFunctionData("score-list-instruments", listScoreInstrumentsUI, "List instruments in the score.", 0));
    app_data.addAction(ActionFunctionData("score-add-instrument", addScoreInstrumentUI, "Add instrument to the score.", 0));
    app_data.addAction(ActionFunctionData("score-edit-instrument", editScoreInstrumentUI, "Edit instrument in the score.", 0));
    
    app_data.addAction(ActionFunctionData("score-set-time-signature", setScoreTimeSignatureUI, "Edit the time signature of a score.", 0));
    app_data.addAction(ActionFunctionData("score-set-tempo", setScoreTempoUI, "Edit the tempo of a score.", 0));
    
    app_data.addAction(ActionFunctionData("score-staff-set-instrument", setStaffInstrumentUI, "Change instrument assigned to a staff in the score.", 0));
    app_data.addAction(ActionFunctionData("score-list-staves", listScoreStavesUI, "List staves in the score.", 0));
    app_data.addAction(ActionFunctionData("score-add-staff", addStaffUI, "Add a staff to the score.", 0));
    app_data.addAction(ActionFunctionData("score-show-staff", showStaffUI, "Display staff details.", 0));
    app_data.addAction(ActionFunctionData("score-staff-add-note", addStaffNoteUI, "Add a note to a staff.", 0));
    app_data.addAction(ActionFunctionData("score-render", renderScoreUI, "Render score to wav file.", 0));

    app_data.addAction(ActionFunctionData("score-build-all-instruments", buildScoreAllPossibleInstrumentsUI, "Build an instrument for each waveform/envelope pair in the score.", 0));

    app_data.addAction(ActionFunctionData("score-staff-add-note-run", addStaffNoteRunUI, "Add a run of notes to a staff.", 0));
    
    return 0;
}

int score_editor(ApplicationData& app_data) {
    register_score_editor_commands(app_data);
    app_data.mainLoop();
    return 0;
}

void readScoreUI(ApplicationData& app) {
    std::string score = app.getString("Filename: ");
    std::ifstream in(score);
    if (!in) {
        std::cerr << "Could not open file : " << score << std::endl;
    }
    ScoreReader reader;
    reader.readScore(in, app.getScore());
}

void listScoreEnvelopesUI(ApplicationData& app) {
    Envelopes& envelopes = app.getScore().getEnvelopes();

    for(auto it = envelopes.begin(); it != envelopes.end(); it++) {
        std::string name = it->first;
        std::shared_ptr<Envelope> envelope = it->second;

        app.getOutputStream() << name << " : " << envelope->getName() << " " << envelope->getTypeName() << " " << envelope->getMaximumAmplitude() << std::endl;
    }
}

void addScoreEnvelopeUI(ApplicationData& app) {
    std::string name = app.getString("Envelope name: ");
    std::string type = app.getString("Envelope type: ");
    if (type != "ADSR" && type != "AD") {
        app.getOutputStream() << "Unable to create an envelope of type '" << type << "'." << std::endl;
        return;
    }

    std::shared_ptr<Envelope> envelope = EnvelopeFactory::create(type, name);
    if(!envelope) {
        app.getOutputStream() << "Error creating envelope" << std::endl;
    }


    double amp = app.getDouble("Maximum amplitude: ");
    double attack = app.getDouble("Attack seconds: ");
    envelope->setMaximumAmplitude(amp);

    if (type == "ADSR") {
        double decay = app.getDouble("Decay seconds: ");
        double sustain = app.getDouble("Sustain amplitude: ");
        double release = app.getDouble("Release seconds: ");
        std::shared_ptr<ADSREnvelope> env = std::dynamic_pointer_cast<ADSREnvelope>(envelope);
        env->setAttackSeconds(attack);
        env->setDecaySeconds(decay);
        env->setSustainAmplitude(sustain);
        env->setReleaseSeconds(release);
    } else if (type == "AD") {
        std::shared_ptr<ADSREnvelope> env = std::dynamic_pointer_cast<ADSREnvelope>(envelope);
        env->setAttackSeconds(attack);
    }
    
    app.getScore().getEnvelopes().addEnvelope(name, envelope);
    

}

void editScoreEnvelopeUI(ApplicationData& app) {
    std::string name = app.getString("Envelope name: ");
    Envelopes& envelopes = app.getScore().getEnvelopes(); 
    std::shared_ptr<Envelope> singleEnvelope = envelopes.getEnvelope(name);

    if(!singleEnvelope) {
        app.getOutputStream() << "Unable to find an envelope with name '" << name << "'." << std::endl;
        return;    
    }

    std::stringstream ss;

    double oldMaxAmp = singleEnvelope->getMaximumAmplitude();
    ss << "Maximum amplitude(" << oldMaxAmp << "): ";
    double newamp = app.getDouble(ss.str());
    ss.str("");
    singleEnvelope->setMaximumAmplitude(newamp);

    std::string type = singleEnvelope->getTypeName();

    if (type == "ADSR") {
        std::shared_ptr<ADSREnvelope> env = std::dynamic_pointer_cast<ADSREnvelope>(singleEnvelope);
        double oldAttack = env->getAttackSeconds();
        double oldDecay = env->getDecaySeconds();
        double oldSustain = env->getSustainAmplitude();
        double oldRelease = env->getReleaseSeconds();

        ss << "Attack seconds(" << oldAttack << "): ";
        double newAttack = app.getDouble(ss.str());
        ss.str("");
        env->setAttackSeconds(newAttack);

        ss << "Decay seconds(" << oldDecay << "): ";
        double newDecay = app.getDouble(ss.str());
        ss.str("");
        env->setDecaySeconds(newDecay);

        ss << "Sustain amplitude(" << oldSustain << "): ";
        double newSustain = app.getDouble(ss.str());
        ss.str("");
        env->setSustainAmplitude(newSustain);

        ss << "Release seconds(" << oldRelease << "): ";
        double newRelease = app.getDouble(ss.str());
        ss.str("");
        env->setReleaseSeconds(newRelease);

    } else if (type == "AD") {
        std::shared_ptr<ADSREnvelope> env = std::dynamic_pointer_cast<ADSREnvelope>(singleEnvelope);
        double oldAttack =  env->getAttackSeconds();

        ss << "Attack seconds(" << oldAttack << "): ";
        double newAttack = app.getDouble(ss.str());
        ss.str("");
        env->setAttackSeconds(newAttack);
    }  

}

void writeScoreUI(ApplicationData& app) {
    std::string file = app.getString("Filename: ");
    std::ofstream out(file);
    if (!out) {
        std::cerr << "Could not open file : " << file << std::endl;
    }
    ScoreWriter writer;
    writer.writeScore(out, app.getScore());
}

void listScoreInstrumentsUI(ApplicationData& app) {
    Instrumentarium& instruments = app.getScore().getInstrumentarium();

    for(auto it = instruments.begin(); it != instruments.end(); it++) {
        std::string name = it->first;
        std::shared_ptr<Instrument> inst = it->second;
        app.getOutputStream() << name << " : " << inst->getName() << " : " << inst->getWaveform()->getName() << " " << inst->getEnvelope()->getName() << std::endl;
    }
}

void addScoreInstrumentUI(ApplicationData& app) {
    std::string instrumentName = app.getString("Instrument name: ");
    std::shared_ptr<Instrument> singleInstrument = app.getScore().getInstrumentarium().getInstrument(instrumentName);
    if(singleInstrument) {
        app.getOutputStream() << "Instrument " << instrumentName << " already exists." << std::endl;
        return;
    }

    std::string waveformName = app.getString("Waveform name: ");
    std::shared_ptr<Waveform> waveform = app.getScore().getWaveforms().getWaveform(waveformName);
    if(!waveform) {
        app.getOutputStream() << "Unable to find a waveform with name: " << waveformName << "." << std::endl;
        return;
    }

    std::string envelopeName = app.getString("Envelope name: ");
    std::shared_ptr<Envelope> envelope = app.getScore().getEnvelopes().getEnvelope(envelopeName);
    if(!envelope) {
        app.getOutputStream() << "Unable to find an envelope with name: " << envelopeName << "." << std::endl;
        return;
    }

    std::shared_ptr<Instrument> instrument = std::make_shared<Instrument>(instrumentName, waveform, envelope);
    app.getScore().getInstrumentarium().addInstrument(instrumentName, instrument);
}

void editScoreInstrumentUI(ApplicationData& app) {
    std::string name = app.getString("Instrument name: ");
    Instrumentarium& instruments = app.getScore().getInstrumentarium();
    std::shared_ptr<Instrument> singleInstrument = instruments.getInstrument(name);

    if(!singleInstrument) {
        app.getOutputStream() << "Unable to find an instrument with name " << name << "." << std::endl;
        return;
    }

    std::string wave = app.getString("Waveform name: ");
    std::shared_ptr<Waveform> waveform = app.getScore().getWaveforms().getWaveform(wave);

    if(!waveform) {
        app.getOutputStream() << "Unable to find a waveform with name " << wave << "." << std::endl;
        return;
    }

    std::string env = app.getString("Envelope name: ");
    std::shared_ptr<Envelope> envelope = app.getScore().getEnvelopes().getEnvelope(env);

     if(!envelope) {
        app.getOutputStream() << "Unable to find an envelope with name " << env << "." << std::endl;
        return;
    }

    singleInstrument->setWaveform(waveform);
    singleInstrument->setEnvelope(envelope);
}

void setScoreTimeSignatureUI(ApplicationData& app) {
    int bpb = app.getInteger("Beats per bar: ");
    int bv = app.getInteger("Beat value: ");
    app.getScore().getTimeSignature().setBeatsPerBar(bpb);
    app.getScore().getTimeSignature().setBeatValue(bv);

}

void setScoreTempoUI(ApplicationData& app) {
    double tempo = app.getDouble("Beats per minute: ");
    app.getScore().setTempo(tempo);
}

void setStaffInstrumentUI(ApplicationData& app) {
    std::string staff = app.getString("Staff name: ");
    std::string ins = app.getString("Instrument name: ");
    std::shared_ptr<Instrument> instrument = app.getScore().getInstrumentarium().getInstrument(ins);
    app.getScore().getStaff(staff).setInstrument(instrument);
}

void listScoreStavesUI(ApplicationData& app) {
    MusicalStaves& staves = app.getScore().getStaves();

    for (auto it = staves.begin(); it != staves.end(); it ++) {
        std::string name = it->first;
        MusicalStaff& staff = it->second;
        std::string ins = staff.getInstrument()->getName();
        app.getOutputStream() << name << " " << ins << std::endl;
    }
}

void addStaffUI(ApplicationData& app) {
    std::string staff = app.getString("Staff name: ");

    std::string ins = app.getString("Instrument name: ");
    std::shared_ptr<Instrument> instrument = app.getScore().getInstrumentarium().getInstrument(ins);
    if(!instrument) {
        app.getOutputStream() << "Unable to find an instrument with name: " << ins << "." << std::endl;
        return;
    }

    MusicalStaff newStaff(staff, instrument);
    app.getScore().addStaff(newStaff);

}

void showStaffUI(ApplicationData& app) {
    std::string s = app.getString("Staff name: ");

    MusicalStaves& staves = app.getScore().getStaves(); 

    for(const auto& pair : staves) {
       const std::string& staffName = pair.first;
       
        if (staffName == s) {
            MusicalStaff found = app.getScore().getStaff(s);
            std::string ins = found.getInstrument()->getName();
            app.getOutputStream() << s << " " << ins << std::endl;
            std::vector<StaffNote> notes = found.getNotes();

            for (StaffNote& note : notes) {
                app.getOutputStream() << note.getStart() << " " << note.getNote().getDuration() << " " << note.getNote().getName() << std::endl;
            }
            app.getOutputStream() << std::endl;
            return;
        }
    }
    app.getOutputStream() << "No staff with name: " << s << std::endl;
}

void addStaffNoteUI(ApplicationData& app) {
     std::string s = app.getString("Staff name: ");

    MusicalStaves& staves = app.getScore().getStaves(); 

    for(const auto& pair : staves) {
       const std::string& staffName = pair.first;
       
        if (staffName == s) {
            MusicalStaff& found = app.getScore().getStaff(s);
            double start = app.getDouble("Start: ");
            std::string duration = app.getString("Duration: ");
            std::string note = app.getString("Note: ");

            StaffNote newNote;
            newNote.setStart(start);
            
            newNote.getNote().setDuration(duration);
            newNote.getNote().setName(note);

            found.addNote(newNote);
            return;
            }
    }
    app.getOutputStream() << "No staff with name: " << s << std::endl;
}

void renderScoreUI(ApplicationData& app) {
    std::string filename = app.getString("Filename: ");

    std::ofstream out(filename);
    if (!out) {
        std::cerr << "Could not open file :" << filename << std::endl;
    }

    int sps = app.getInteger("Samples per second: ");
    int bps = app.getInteger("Bits per sample: ");

    WavWriter writer;
    writer.writeWavFromScore(app.getScore(), sps, bps, filename);

}

void buildScoreInstrumentFromWaveformAndEnvelopePair(ApplicationData& app, std::shared_ptr<Waveform> w, std::shared_ptr<Envelope> e) {
    std::string waveName = w->getName();
    std::string envName = e->getName();
    std::string insName = waveName + "/" + envName;

    std::shared_ptr<Instrument> ins = std::make_shared<Instrument>(insName, w, e);
    // std::shared_ptr<Instrument> instrument = std::make_shared<Instrument>(instrumentName, waveform, envelope);

    app.getScore().getInstrumentarium().addInstrument(insName, ins);

}

void buildScoreAllPossibleInstrumentsUI(ApplicationData& app) {
    Waveforms& waveforms = app.getScore().getWaveforms();
    Envelopes& envelopes = app.getScore().getEnvelopes();
    for (const auto& wavepair : waveforms) {
        std::shared_ptr<Waveform> waveform = wavepair.second;
        for (const auto& envpair : envelopes){
            std::shared_ptr<Envelope> envelope = envpair.second;
            buildScoreInstrumentFromWaveformAndEnvelopePair(app, waveform, envelope);
        }
    }
}

void addStaffNoteRunUI(ApplicationData& app) {
    std::string s = app.getString("Staff name: ");
    MusicalStaves& staves = app.getScore().getStaves(); 

    for(const auto& pair : staves) {
       const std::string& staffName = pair.first;
        if (staffName == s) {
            MusicalStaff& found = app.getScore().getStaff(s);
            double start = app.getDouble("Start: ");
            std::string duration = app.getString("Duration: ");
            std::string note = app.getString("First note: ");

            StaffNote note1;
            note1.setStart(start);
            note1.getNote().setDuration(duration);
            note1.getNote().setName(note);
            found.addNote(note1);

            double durationDouble = note1.getNote().getDuration();
            
            StaffNote note2;
            note2.setStart(start + durationDouble);
            note2.getNote().setDuration(duration);
            std::string note2name = note1.getNote().relativeNoteNameFlat(4);
            // std::cout << "Note 2 name is: " << note2name << std::endl;
            note2.getNote().setName(note2name);
            found.addNote(note2);

            StaffNote note3;
            note3.setStart(start + durationDouble + durationDouble);
            note3.getNote().setDuration(duration);
            std::string note3name = note1.getNote().relativeNoteNameFlat(7);
            // std::cout << "Note 3 name is: " << note3name << std::endl;
            note3.getNote().setName(note3name);
            found.addNote(note3);


            return;
        }
    }
    app.getOutputStream() << "No staff with name: " << s << std::endl;
}
