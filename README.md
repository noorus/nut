# nut
nice utility things

for windows & linux  
(x86-64 expected)

### featuring
- **nut :: Filepath** - extended filesystem path
- **nut :: platform :: PerformanceTimer** - high resolution stopwatch
- **nut :: platform :: PerformanceClock** - high resolution loop delta timer
- **nut :: platform :: FileReader** - simple native file reader
- **nut :: platform :: FileWriter** - simple native file writer
- **nut :: platform :: RandomGenerator** - csprng
- **nut :: RandomSeedSequence** - stl seed sequence adapter for the csprng
- **nut :: platform :: Event** - synchronization signal w/ set, reset, wait, check
- **nut :: platform :: Thread** - thread with run & stop signals
- **nut :: platform :: RWLock** - reader-writer lock
- **nut :: ScopedRWLock** - scoped helper for RWLock
- **nut :: boswap32 & boswap64** - intrinsic byte order swaps (msvc, clang, gcc)
