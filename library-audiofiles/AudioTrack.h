#ifndef _AUDIOTRACK_H_
#define _AUDIOTRACK_H_

#include <vector>
#include <limits>

class AudioTrack {
    
private:
    int samplesPerSecond;
    double seconds;
    std::vector<double> values;

public:
    AudioTrack();

    int getSamplesPerSecond() const;
    double getSeconds() const;
    unsigned int getSize() const;

    void setSamplesPerSecond(const int samples_per_second);
    void setSeconds(const double seconds);
    void setSize(const int samples_per_second, const double seconds);

    bool indexValid(const unsigned int index) const;
    double getValue(const unsigned int index) const;
    void setValue(const unsigned int index, const double value);

    // Assginment 15
    AudioTrack operator*(const AudioTrack& rhs) const;

    void addAt(const AudioTrack& other_track, double offset_seconds);

protected:
    void resizeValues();
};

#endif 
