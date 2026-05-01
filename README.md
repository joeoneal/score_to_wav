# Score to WAV Renderer

Score to WAV Renderer is a C++ command-line project for creating simple musical scores and rendering them as WAV audio files. It includes an interactive score editor plus reusable libraries for waveforms, envelopes, instruments, score data, score file I/O, audio tracks, and WAV writing.

The main workflow is `program-score-editor`, which can define sine or square waveforms, AD/ADSR envelopes, instruments, staves, notes, tempo, and time signatures, then render the score to a WAV file. The project also includes smaller command-line utilities for experimenting with audio tracks, waveforms, envelopes, instruments, and direct WAV creation.

## Build

```sh
make
```

This builds the libraries into `lib/`, installs headers into `include/`, and compiles each program directory.

## Clean

```sh
make clean
```

This removes generated object files, dependency files, program binaries, static libraries, and installed headers.
