#pragma once
#include <vector>

class SpectrumAnalyzer {
public:
    SpectrumAnalyzer(int N, double fs, int numBars);
    // N = samples per buffer (1024)
    // fs = sample rate (48000)
    // numBars = how many bars/bins to draw
    const std::vector<double>& process(const std::vector<double>& samples, double dt);
    // purpose of this function is to process one frame of the pipeline and hand back the bar heights

private:
    int N_;
    double fs_;
    std::vector<double> hann_;
    double hannSum_;
    std::vector<int> startBin_, endBin_;
    std::vector<double> in_;
    std::vector<double> smoothed_;
};