#include "Note.h"
#include <vector>

static const std::vector<std::string> g_names_flat = {"C", "Db", "D", "Eb", "E", "F", "Gb", "G", "Ab", "A", "Bb", "B"};


Note::Note() : mName(""), mDuration(0.0) {} 

Note::Note(const std::string& full_note) : mName(""), mDuration(0.0) {
    set(full_note);
}

Note::Note::Note(const std::string& name, const double& duration) : mName(name), mDuration(duration) {}
    

Note::Note(const std::string& name, const std::string& duration_str) : mName(name), mDuration(0.0) {
    setDuration(duration_str);
}

const std::string& Note::getName() const {
    return mName;
}

const double& Note::getDuration() const {
    return mDuration;
}

double Note::getFrequency() const {
    return Frequency::getFrequency(mName);
}

void Note::setName(const std::string& name) {
    if(Frequency::getFrequency(name) != 0.0) {
        mName = name;
    }
}

void Note::setDuration(const double duration) {
    if (duration > 0.0) {
        mDuration = duration;
    }
}

void Note::setDuration(const std::string& duration_str) {
    if (duration_str.empty()) {
        return;
    }
    char base = duration_str[0];
    double baseDuration = 0.0;
    switch(base) {
        case 'w': baseDuration = WHOLE_NOTE; break;
        case 'h': baseDuration = HALF_NOTE; break;
        case 'q': baseDuration = QUARTER_NOTE; break;
        case 'e': baseDuration = EIGHTH_NOTE; break;
        case 's': baseDuration = SIXTEENTH_NOTE; break;
        default: return;
    }
    if (duration_str.size() == 1) {
        mDuration = baseDuration;
    } else if (duration_str.size() == 2) {
        if (duration_str[1] == '.') {
            mDuration = baseDuration * 1.5;
        } else if (duration_str[1] == 't') {
            mDuration = baseDuration / 3.0;
        }
    }
}

void Note::set(const std::string& full_note) {
    std::string name, duration;
    splitString(full_note, name, duration);
    setName(name);
    setDuration(duration);
}

void Note::splitString(const std::string& full_note, std::string& name, std::string& duration) {
    if (full_note.length() > 1 && (full_note[1] == '.' || full_note[1] == 't')) {
        duration = full_note.substr(0, 2);
        name = full_note.substr(2);  
    }
    else {
        duration = full_note.substr(0, 1);
        name = full_note.substr(1);  
    }
}

// final exam //
        
std::string Note::keyName() const {
    if (mName.empty()) {
        return "";
    }

    if (std::isdigit(mName.back())) {
        return mName.substr(0, mName.length() - 1);
    }

    return mName; 
}

int Note::octaveNumber() const {
    if (mName.empty()) return -1;
    char octaveChar = mName.back();
    if (std::isdigit(octaveChar)) {
        return octaveChar - '0';
    }
    return -1;
}

unsigned int Note::findKeyPositionFlat() const {
    std::string key = keyName();
    for (unsigned int i = 0; i < g_names_flat.size(); i++){
        if (g_names_flat[i] == key) {
            return i;
        }
    }
    return g_names_flat.size() + 1;
}

std::string Note::relativeNoteNameFlat(unsigned int semitones) const {
    std::string key = keyName();
    int octave = octaveNumber();
    unsigned int position = findKeyPositionFlat();

    unsigned int newPosition = position + semitones;
    unsigned int newIndex = newPosition % g_names_flat.size();
    unsigned int octave_shift = newPosition / g_names_flat.size();
    int newOctave = octave + octave_shift;

    std::string new_name = g_names_flat[newIndex] + std::to_string(newOctave);
    return new_name;
}

// final exam end //

std::ostream& operator<<(std::ostream& output_stream, const Note& note) {
    return output_stream << note.getDuration() << " " << note.getName() << "(" << note.getFrequency() << ")";
}

