#include "ScoreWriter.h"

ScoreWriter::ScoreWriter() {};

ScoreWriter::~ScoreWriter() {};

void ScoreWriter::writeScore(std::ostream& output_stream, const MusicalScore& score) const {
    
    const Waveforms& waveforms = score.getWaveforms();
    const Envelopes& envelopes = score.getEnvelopes();
    const Instrumentarium& instruments = score.getInstrumentarium();
    
    output_stream << "SCORE" << std::endl;
    output_stream << "  TIME-SIGNATURE " << score.getTimeSignature().getBeatsPerBar() << " " << score.getTimeSignature().getBeatValue() << std::endl;
    output_stream << "  TEMPO " << score.getTempo() << std::endl;
    output_stream << std::endl;

    for(auto it = waveforms.begin(); it != waveforms.end(); it++) {
        std::shared_ptr<Waveform> wave = it->second;
        writeWaveform(output_stream, score, *wave);
    }
    for(auto it = envelopes.begin(); it != envelopes.end(); it++) {
        std::shared_ptr<Envelope> env = it->second;
        writeEnvelope(output_stream, score, *env);
    }
    for(auto it = instruments.begin(); it != instruments.end(); it++) {
        std::shared_ptr<Instrument> inst = it->second;
        writeInstrument (output_stream, score, *inst);
    }

    MusicalStaves staves;
    staves = score.getStaves();
    for (auto it = staves.begin(); it != staves.end(); it++) {
        MusicalStaff staff = it->second;
        writeStaff(output_stream, score, staff);
    }

    output_stream << "SCORE-END" << std::endl;
}

void ScoreWriter::writeInstrument(std::ostream& output_stream, const MusicalScore& score, const Instrument& instrument) const {
    output_stream << "  INSTRUMENT " << instrument.getName() << std::endl;
    std::shared_ptr<Waveform> waveform = instrument.getWaveform();
    std::shared_ptr<Envelope> envelope = instrument.getEnvelope();
    writeWaveform(output_stream, score, *waveform);
    writeEnvelope(output_stream, score, *envelope);
    output_stream << "  INSTRUMENT-END\n" << std::endl;
}

void ScoreWriter::writeWaveform(std::ostream& output_stream, const MusicalScore& score, const Waveform& waveform) const {
    output_stream << "    WAVEFORM " << waveform.getName() << " "<< waveform.getTypeName() << std::endl;
    if (waveform.getAmplitude() != 0.0) {
        output_stream << "      AMPLITUDE " << waveform.getAmplitude() << std::endl;
    }
    output_stream << "    WAVEFORM-END\n" << std::endl;

}

void ScoreWriter::writeEnvelope(std::ostream& output_stream, const MusicalScore& score, const Envelope& envelope) const {
    output_stream << "    ENVELOPE " << envelope.getName() << " " << envelope.getTypeName() << std::endl;
    std::string type = envelope.getTypeName();
    if (type == "ADSR") {
        const ADSREnvelope* env = dynamic_cast<const ADSREnvelope*>(&envelope);
                output_stream << "      MAXIMUM-AMPLITUDE " << env->getMaximumAmplitude() << std::endl;
                output_stream << "      ATTACK-SECONDS " << env->getAttackSeconds() << std::endl;
                output_stream << "      DECAY-SECONDS " << env->getDecaySeconds() << std::endl;
                output_stream << "      SUSTAIN-AMPLITUDE " << env->getSustainAmplitude() << std::endl;
                output_stream << "      RELEASE-SECONDS " << env->getReleaseSeconds() << std::endl;
    } else if (type == "AD") {
        const ADEnvelope* env = dynamic_cast<const ADEnvelope*>(&envelope);
                output_stream << "      MAXIMUM-AMPLITUDE " << env->getMaximumAmplitude() << std::endl;
                output_stream << "      ATTACK-SECONDS " << env->getAttackSeconds() << std::endl;
    }
    output_stream << "    ENVELOPE-END\n" << std::endl;
}

void ScoreWriter::writeStaff(std::ostream& os, const MusicalScore& score, const MusicalStaff& staff) const {
    os << "  STAFF " << staff.getName() << " " << staff.getInstrument()->getName() << std::endl;
    const std::vector<StaffNote> notes = staff.getNotes();
    
    for (const StaffNote& note : notes) {
        writeStaffNote(os, score, note);
    }
    os << "  STAFF-END\n" << std::endl;
}

void ScoreWriter::writeStaffNote(std::ostream& os, const MusicalScore& score, const StaffNote& staff_note) const {
    double start = staff_note.getStart();
    std::stringstream ss;
    os << "    " << start << " " << formatNote(staff_note.getNote()) << std::endl;
}

std::string ScoreWriter::getDurationLetter(const double duration) const {
    std::string letter;
    if (duration == 1.0/16.0) {
        letter = "s";
    } else if (duration == 1.0/8.0) {
        letter = "e";
    } else if (duration == 1.0/4.0) {
        letter = "q";
    } else if (duration == 1.0/2.0) {
        letter = "h";
    } else if (duration == 1.0/1.0) {
        letter = "w";
    }
    return letter;
}

std::string ScoreWriter::formatNote(const Note& note) const {
    std::string x;
    x = getDurationLetter(note.getDuration()) + note.getName();
    return x;
}