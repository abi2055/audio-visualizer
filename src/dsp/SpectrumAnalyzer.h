#pragma once
#include <vector>

class SpectrumAnalyzer {
public:
    SpectrumAnalyzer(int N, double fs, int numBars, double fMin, double fMax, double floorDb);
    // N = samples per buffer (1024)
    // fs = sample rate (48000)
    // numBars = how many bars/bins to draw


    const std::vector<double>& process(const std::vector<double>& samples, double dt);
    // purpose of this function is to process one frame of the pipeline and hand back the bar heights
    // window -> DFT -> bands -> height -> smoothing

    // these are just getters
    int numBars() const {
        return numBars_;
    }

    // the const basically means no writes to the instance of spectrum analyzer
    // its a read only function
    double barLowHz(int bar) const;
    double barHighHz(int bar) const;


private:
    int N_;
    double fs_;
    int numBars_;
    double fMin_;
    double fMax_;
    double floorDb_;

    std::vector<double> hann_;
    double hannSum_;
    std::vector<int> startBin_, endBin_;
    std::vector<double> in_;
    std::vector<double> smoothed_;
};