#ifndef _NOTE_H
#define _NOTE_H

#include <string>
#include "Frequency.h"
#include <iostream>

constexpr double SIXTEENTH_NOTE = 0.125/2.0;
constexpr double EIGHTH_NOTE = 0.125;
constexpr double QUARTER_NOTE = 0.25;
constexpr double HALF_NOTE = 0.50;
constexpr double WHOLE_NOTE = 1.00;

class Note {
    protected:
        std::string mName;
        double mDuration;

        void splitString(const std::string& full_note, std::string& name, std::string& duration);

    public:
        Note();
        Note(const std::string& full_note);
        Note(const std::string& name, const double& duration);
        Note(const std::string& name, const std::string& duration_str);
        const std::string& getName() const;
        const double& getDuration() const;
        double getFrequency() const;
        void setName(const std::string& name);
        void setDuration(const double duration);
        void setDuration(const std::string& duration_str);
        void set(const std::string& full_note);

        // final exam //

        std::string keyName() const;
        int octaveNumber() const;
        unsigned int findKeyPositionFlat() const;
        std::string relativeNoteNameFlat(unsigned int semitones) const;
};

std::ostream& operator<<(std::ostream& output_stream, const Note& note);


#endif /*_NOTE_H*/