#include "dsp/SpectrumAnalyzer.h"
#include "dsp/DspMath.h"

#include <algorithm>   
#include <cmath>

// constructor is ran once when an object of type spectrum analyzer is created
SpectrumAnalyzer::SpectrumAnalyzer(int N, double fs, int numBars, double fMin, double fMax, double floorDb): 
    N_(N), 
    fs_(fs),
    numBars_(numBars),
    fMin_(fMin), 
    fMax_(fMax),
    floorDb_(floorDb),
    hann_(dsp::makeHann(N)),
    hannSum_(dsp::sum(hann_)),
    startBin_(numBars),
    endBin_(numBars),
    in_(N),
    smoothed_(numBars, 0.0)
{
    const int maxBin = N / 2;

    // generating the band table, which bins would fall inside each bar
    for (int i = 0; i < numBars; i++) {
        int lo = static_cast<int>(std::ceil(barLowHz(i) * N / fs));
        int hi = static_cast<int>(std::ceil(barHighHz(i) * N / fs)) - 1;

        // clamping within the valid range
        lo = std::min(std::max(lo, 1), maxBin);
        hi = std::min(hi, maxBin);
        if (hi < lo) {
            hi = lo;
        }
        startBin_[i] = lo;
        endBin_[i] = hi;
    }
}

// lower edge of the bar
double SpectrumAnalyzer::barLowHz(int bar) const {
    return fMin_ * std::pow(fMax_ / fMin_, static_cast<double>(bar) / numBars_);
}

// upper edge of the bar, which is the next bar's lower edge
double SpectrumAnalyzer::barHighHz(int bar) const {
    return fMin_ * std::pow(fMax_ / fMin_, static_cast<double>(bar + 1) / numBars_);
}

