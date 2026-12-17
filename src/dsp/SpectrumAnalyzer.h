#pragma once
#include <vector>

class SpectrumAnalyzer {
public:
    SpectrumAnalyzer(int N, double fs, int numBars);
    const std::vector<double>& process(const std::vector<double>& samples, double dt);

private:
    int N_;
    double fs_;
    std::vector<double> hann_;
    double hannSum_;
    std::vector<int> startBin_, endBin_;
    std::vector<double> in_;
    std::vector<double> smoothed_;
};