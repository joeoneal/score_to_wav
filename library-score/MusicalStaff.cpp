#include "MusicalStaff.h"

MusicalStaff::MusicalStaff() : mName(""), mInstrument(nullptr), mNotes() {}

MusicalStaff::MusicalStaff(std::shared_ptr<Instrument> instrument) : mName(""), mInstrument( instrument), mNotes() {}

MusicalStaff::MusicalStaff(const std::string& name, std::shared_ptr<Instrument> instrument) : mName(name), mInstrument(instrument), mNotes() {}

MusicalStaff::MusicalStaff(const MusicalStaff& src) : mName(src.mName), mInstrument(src.mInstrument), mNotes(src.mNotes) {}

MusicalStaff::~MusicalStaff() {}

std::string MusicalStaff::toString() const {
    std::string instrument;
    instrument = mInstrument->getName();
    return mName + " " + instrument;
}

const std::string& MusicalStaff::getName() const {
    return mName;
}

void MusicalStaff::setName(const std::string& name) {
    mName = name;
}

std::shared_ptr<Instrument> MusicalStaff::getInstrument() {
    return mInstrument;
}

std::shared_ptr<const Instrument> MusicalStaff::getInstrument() const {
    return mInstrument;
}

void MusicalStaff::setInstrument(std::shared_ptr<Instrument> instrument) {
    mInstrument = instrument;
}

void MusicalStaff::addNote(const StaffNote& note) {
    mNotes.push_back(note);
}

const std::vector<StaffNote>& MusicalStaff::getNotes() const {
    return mNotes;
}

double MusicalStaff::getDurationInWholeNotes() const {
    double realFinish = 0.0;
    
    for (const StaffNote& note : mNotes) {
        double start = note.getStart();
        double duration = note.getNote().getDuration();
        double finish = start + duration;
    

        if (finish > realFinish) {
            realFinish = finish;
        }
    }
    return realFinish;
}

void MusicalStaff::render(const TimeSignature& time_signature, const double tempo, const int samples_per_second, AudioTrack& track) const {
    // std::cout << "Tempo: " << tempo << std::endl;
    if (tempo <= 0) {
        return;
    }
    double secPerWhole = (60.0 / tempo) * time_signature.getBeatValue();
    double length = getDurationInWholeNotes();
    double totalSeconds = length * secPerWhole;

    // std::cout << "<<IN RENDER>>  before track.setSize" << std::endl;
    // std::cout << "Seconds: " << totalSeconds << std::endl;
    // std::cout << "Sps: " << samples_per_second << std::endl;

    track.setSize(samples_per_second, totalSeconds);

    // std::cout << "<<IN RENDER>>  after track.setSize" << std::endl; 

    for (const StaffNote& note : mNotes) {
        // std::cout << "<<IN RENDER>>  in for loop" << std::endl; 

        AudioTrack temp;
        double frequency = note.getNote().getFrequency();
        double seconds = note.getNote().getDuration() * secPerWhole;
        double offset = note.getStart() * secPerWhole;

        // std::cout << "Generating sample: freq=" << frequency
        //   << " seconds=" << seconds
        //   << " samples_per_second=" << samples_per_second
        //   << " offset=" << offset << std::endl;

        mInstrument->generateSamples(frequency, seconds, samples_per_second, temp);
        track.addAt(temp, offset);

    }
}

std::ostream& operator<<(std::ostream& output_stream, const MusicalStaff& staff) {
    return output_stream << staff.toString();
}
