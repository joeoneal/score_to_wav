#ifndef _APPLICATIONDATA_H_
#define _APPLICATIONDATA_H_

#include <iostream>
#include <string>
#include <map>

#include "AudioTrack.h"
#include "WAVFile.h"
#include "MenuData.h"
#include "ActionFunctionData.h"

#include "Waveforms.h"
#include "Envelopes.h"
#include "Instrumentarium.h"

#include "MusicalScore.h"

class ActionFunctionData;

class ApplicationData {

public:
  ApplicationData(std::istream& input_stream, std::ostream& output_stream);

  int getInteger(const std::string& prompt);
  double getDouble(const std::string& prompt);
  std::string getString(const std::string& prompt);
  void promptUser(const std::string& prompt);

  std::istream& getInputStream();
  std::ostream& getOutputStream();

  AudioTrack& getAudioTrack();
  const AudioTrack& getAudioTrack() const;

  // Audio Track Creator 2 below
  double getDoubleRegister(const unsigned int position) const;
  void setDoubleRegister(const unsigned int position, const double value);

  // WAVFile Creator methods below
  WAVFile& getWAVFile();
  const WAVFile& getWAVFile() const;
  std::vector<AudioTrack>& getChannels();
  const std::vector<AudioTrack>& getChannels() const;

  // menu system methods
  void addAction(const ActionFunctionData& action);
  void setDone(bool done);
  void printActionHelp();
  void clearToEOL();
  void takeAction(const std::string& choice);
  void mainLoop();

  //////////
  Waveforms& getWaveforms();
  const Waveforms& getWaveforms() const;
  Envelopes& getEnvelopes();
  const Envelopes& getEnvelopes() const;
  Instrumentarium& getInstrumentarium();
  const Instrumentarium& getInstrumentarium() const;
  //////////

  const MusicalScore& getScore() const;
  MusicalScore& getScore();


protected:
  std::istream& mInputStream;
  std::ostream& mOutputStream;
  AudioTrack mAudioTrack;

  // Audio Track Creator 2 below
  std::vector<double> doubleRegisters;

  // WAVFile Creator members below
  WAVFile wavFile;
  std::vector<AudioTrack> channels;

  // menu data members
  bool mApplicationDone;
  MenuData mMenuData;

private:
  Waveforms waveformCollection;
  Envelopes envelopeCollection;
  Instrumentarium insrumentCollection;

  MusicalScore mScore;

};

#endif /* _APPLICATIONDATA_H_ */
