#include "ApplicationData.h"
#include "AudioTrack.h"
#include <string>
#include <iostream>
#include <cmath>

ApplicationData::ApplicationData(std::istream& input_stream, std::ostream& output_stream) 
  : mInputStream(input_stream), mOutputStream(output_stream), mAudioTrack(), doubleRegisters(5, 0.0), wavFile(1,8), channels(0), mApplicationDone(false){}

int ApplicationData::getInteger(const std::string& prompt) {
  int value;
  promptUser(prompt);
  mInputStream >> value;
  return value;
}

double ApplicationData::getDouble(const std::string& prompt) {
  double value;
  promptUser(prompt);
  mInputStream >> value;
  return value;
}

std::string ApplicationData::getString(const std::string& prompt) {
  std::string value;
  promptUser(prompt);
  mInputStream >> value;
  return value;
}

void ApplicationData::promptUser(const std::string& prompt) {
  mOutputStream << prompt;
}

std::istream& ApplicationData::getInputStream() {
  return mInputStream;
}
std::ostream& ApplicationData::getOutputStream() {
  return mOutputStream;
}

AudioTrack& ApplicationData::getAudioTrack() {
  return this->mAudioTrack;
}

const AudioTrack& ApplicationData::getAudioTrack() const {
  return this->mAudioTrack;
}

// Audio Track Creator 2 funcs
double ApplicationData::getDoubleRegister(const unsigned int position) const {
  if (position < doubleRegisters.size()) {
    return doubleRegisters[position];
  } else {
    return -INFINITY;
  }
}

void ApplicationData::setDoubleRegister(const unsigned int position, const double value) {
  if (position < doubleRegisters.size()) {
    doubleRegisters[position] = value;
  }
}


// WAVVY CREATOR METHODS
WAVFile& ApplicationData::getWAVFile(){
  return this->wavFile;
}

const WAVFile& ApplicationData::getWAVFile() const{
  return this->wavFile;
}

std::vector<AudioTrack>& ApplicationData::getChannels(){
  return this->channels;
}

const std::vector<AudioTrack>& ApplicationData::getChannels() const{
  return this->channels;
}

// menu system methods
void ApplicationData::addAction(const ActionFunctionData& action) {
  mMenuData.addAction(action);
}

void ApplicationData::setDone(bool done) {
  mApplicationDone = done;
}


void ApplicationData::printActionHelp(){
  mMenuData.printActionHelp(mOutputStream);
}

void ApplicationData::clearToEOL(){
  char c;
  while (mInputStream.get(c) && c != '\n') {}
}

void ApplicationData::takeAction(const std::string& choice) {
  if (mMenuData.actionExists(choice)) {
    const ActionFunctionData& action = mMenuData.getAction(choice);
    action.getFunction()(*this);
  } else {
    mOutputStream << "Unknown action '" << choice << "'. Use 'help' for a list of valid actions" << std::endl;
    clearToEOL();
  }
}

void ApplicationData::mainLoop() {
  while (mInputStream.good() && mApplicationDone == false) {
    std::string choice = getString("Choice? ");
    takeAction(choice);
  }
}

// instrument designer methods
Waveforms& ApplicationData::getWaveforms() {
  return this->waveformCollection;
}
const Waveforms& ApplicationData::getWaveforms() const {
  return this->waveformCollection;
}

Envelopes& ApplicationData::getEnvelopes() { 
  return this->envelopeCollection;
}

const Envelopes& ApplicationData::getEnvelopes() const {
  return this->envelopeCollection;
}

Instrumentarium& ApplicationData::getInstrumentarium() {
  return this->insrumentCollection;
}

const Instrumentarium& ApplicationData::getInstrumentarium() const {
return this->insrumentCollection;
}

const MusicalScore& ApplicationData::getScore() const{
  return mScore;
}

MusicalScore& ApplicationData::getScore() {
  return mScore;
}
